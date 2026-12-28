"""Compiles port/shaders to SPIR-V, into port/src/shaders.h, which is committed: nobody else needs a shader compiler.
Needs glslangValidator (package glslang-tools)."""
import os
import subprocess
import tempfile

PORT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SHADERS = os.path.join(PORT, 'shaders')
# made again for phones, smaller: NAME_lean and so on
LEAN = {'quad.frag': ('lean', 'anew', 'dots', 'kept'), 'vdp2.frag': ('lean', 'bare', 'one', 'anew', 'sky', 'dots', 'kept', 'kept_bare', 'kept_one')}


def add(out, name, to, *options):
    with tempfile.TemporaryDirectory() as d:
        spv = os.path.join(d, 'out')
        subprocess.run(['glslangValidator', '-V', '--quiet', *options, '-o', spv, os.path.join(SHADERS, name)], check=True)
        with open(spv, 'rb') as f:
            data = f.read()
    words = [f'0x{int.from_bytes(data[i:i + 4], "little"):x}' for i in range(0, len(data), 4)]
    out.append(f'static const uint32_t {to}[] = {{')
    out += ['    ' + ', '.join(words[i:i + 10]) + ',' for i in range(0, len(words), 10)] + ['};', '']


def main():
    out = ['/* Made by port/tools/compile_shaders.py from port/shaders: change those, not this. */', '#include <stdint.h>', '']
    for name in sorted(os.listdir(SHADERS)):
        if not name.endswith(('.vert', '.frag')):
            continue
        add(out, name, name.replace('.', '_'))
        for kind in LEAN.get(name, ()):
            add(out, name, name.replace('.', f'_{kind}_'), *dict.fromkeys(('-DLEAN', *(f'-D{k}' for k in kind.upper().split('_')))))
    with open(os.path.join(PORT, 'src', 'shaders.h'), 'w', newline='\n') as f:
        f.write('\n'.join(out))


if __name__ == '__main__':
    main()
