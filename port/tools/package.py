"""Makes what players download: build/release/BulkSlash-vN-windows-x64.zip and BulkSlash-vN-linux-x86_64.tar.gz

    python3 port/tools/package.py [windows] [linux]

Runs on Linux, after port/tools/translate.py. Windows: with MinGW (apt install gcc-mingw-w64-x86-64-posix). Linux and the
Steam Deck: in Docker, in the Steam Runtime 3 of Valve, so that it starts on systems from 2020 on. Checks that
neither program needs a library that a player may not have. The version is the one in port/CMakeLists.txt.
"""
import hashlib
import os
import re
import shutil
import subprocess
import sys
import tarfile
import urllib.request
import zipfile

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
OUT = os.path.join(ROOT, "build", "release")
SDL = "SDL3-3.2.20"
SDL_URL = f"https://github.com/libsdl-org/SDL/releases/download/release-3.2.20/{SDL}.tar.gz"
SDL_SHA = "467600ae090dd28616fa37369faf4e3143198ff1da37729b552137e47f751a67"
IMAGE = "registry.gitlab.steamos.cloud/steamrt/sniper/sdk"
GLIBC = (2, 31)

# part of every Windows, and of every Linux with glibc
WINDOWS_HAS = {"advapi32", "gdi32", "imm32", "kernel32", "msvcrt", "ole32", "oleaut32", "setupapi", "shell32", "user32",
               "version", "winmm"}
LINUX_HAS = {"libc.so.6", "libm.so.6", "libdl.so.2", "libpthread.so.0", "librt.so.1", "ld-linux-x86-64.so.2"}


def run(*command):
    done = subprocess.run(command, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)
    if done.returncode:
        sys.exit(f"{done.stdout[-3000:]}\nerror: {command[0]} failed")
    return done.stdout


def sdl():
    folder = os.path.join(OUT, SDL)
    if not os.path.isdir(folder):
        print("SDL")
        data = urllib.request.urlopen(SDL_URL).read()
        if hashlib.sha256(data).hexdigest() != SDL_SHA:
            sys.exit("error: this is not the SDL that was expected")
        with open(folder + ".tar.gz", "wb") as f:
            f.write(data)
        with tarfile.open(folder + ".tar.gz") as t:
            t.extractall(OUT)
    run("cmake", "-DSDL_FOLDER=" + folder, "-P", os.path.join(ROOT, "port", "sdl_patch.cmake"))
    return folder


def build(to, source, sdl_source, *more):
    return (["cmake", "-S", source + "/port", "-B", to, "-G", "Ninja", "-DCMAKE_BUILD_TYPE=Release",
             "-DCMAKE_DISABLE_FIND_PACKAGE_SDL3=ON", "-DFETCHCONTENT_SOURCE_DIR_SDL3=" + sdl_source, *more],
            ["cmake", "--build", to, "--target", "bulkslash"])


def windows():
    to = os.path.join(OUT, "windows")
    for command in build(to, ROOT, sdl(), "-DCMAKE_TOOLCHAIN_FILE=" + os.path.join(ROOT, "port", "mingw.cmake")):
        run(*command)
    program = os.path.join(to, "bulkslash.exe")
    needs = set(re.findall(r"DLL Name: (\S+)\.dll", run("x86_64-w64-mingw32-objdump", "-p", program), re.I))
    extra = {n for n in needs if n.lower() not in WINDOWS_HAS}
    if extra:
        sys.exit(f"error: bulkslash.exe needs {extra}")
    return program


def linux():
    to = os.path.join(OUT, "linux")
    os.makedirs(to, exist_ok=True)
    sdl()
    commands = build("/out/linux", "/src", "/out/" + SDL) + (["strip", "-o", "/out/linux/release", "/out/linux/bulkslash"],)
    # only the folder for releases can be written, and nothing comes from the network
    run("docker", "run", "--rm", "--network", "none", "-u", f"{os.getuid()}:{os.getgid()}", "-e", "HOME=/tmp",
        "-v", ROOT + ":/src:ro", "-v", OUT + ":/out", IMAGE, "bash", "-ec", "\n".join(" ".join(c) for c in commands))
    program = os.path.join(to, "release")
    needs = set(re.findall(r"NEEDED.*\[(.+)\]", run("readelf", "-d", program)))
    if needs - LINUX_HAS:
        sys.exit(f"error: bulkslash needs {needs - LINUX_HAS}")
    newest = max(tuple(map(int, v)) for v in re.findall(r"GLIBC_(\d+)\.(\d+)", run("objdump", "-T", program)))
    if newest > GLIBC:
        sys.exit(f"error: bulkslash needs glibc {newest}")
    return program


def main():
    wanted = sys.argv[1:] or ["windows", "linux"]
    with open(os.path.join(ROOT, "port", "CMakeLists.txt")) as f:
        version = re.search(r"project\(bulkslash VERSION ([0-9.]+)", f.read()).group(1)
    os.makedirs(OUT, exist_ok=True)
    for system in wanted:
        print(system)
        program = {"windows": windows, "linux": linux}[system]()
        with open(os.path.join(ROOT, "port", "README.txt")) as f:
            readme = f.read()
        folder = os.path.join(OUT, system + "-files", "BulkSlash")
        shutil.rmtree(folder, ignore_errors=True)
        os.makedirs(folder)
        with open(os.path.join(folder, "README.txt"), "w", newline="\r\n" if system == "windows" else "\n") as f:
            f.write(readme)
        shutil.copy(os.path.join(ROOT, "COPYING"), os.path.join(folder, "LICENSE.txt"))
        shutil.copy(os.path.join(OUT, SDL, "LICENSE.txt"), os.path.join(folder, "SDL3-LICENSE.txt"))
        shutil.copy(program, os.path.join(folder, "bulkslash.exe" if system == "windows" else "bulkslash"))
        if system == "windows":
            made = os.path.join(OUT, f"BulkSlash-v{version}-windows-x64.zip")
            with zipfile.ZipFile(made, "w", zipfile.ZIP_DEFLATED) as z:
                for name in sorted(os.listdir(folder)):
                    z.write(os.path.join(folder, name), "BulkSlash/" + name)
        else:                                   # a .zip would lose that it is a program
            made = os.path.join(OUT, f"BulkSlash-v{version}-linux-x86_64.tar.gz")

            def nobody(info):
                info.uid = info.gid = 0
                info.uname = info.gname = ""
                info.mode = 0o755 if info.isdir() or info.name.endswith("/bulkslash") else 0o644
                return info
            with tarfile.open(made, "w:gz") as t:
                t.add(folder, "BulkSlash", filter=nobody)
        with open(made, "rb") as f:
            print(f"{hashlib.sha256(f.read()).hexdigest()}  {os.path.relpath(made, ROOT)}")


if __name__ == "__main__":
    main()
