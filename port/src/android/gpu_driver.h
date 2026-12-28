/* Custom Vulkan drivers on Android (Adreno: Mesa's Turnip and others), loaded with libadrenotools. Shared with other ports:
 * nothing here knows the game. The APK must ship libhook_impl.so and libmain_hook.so unpacked (useLegacyPackaging). */
#pragma once
#include <stdbool.h>
#include <stddef.h>

/* Opens driver_dir/lib_name (driver_dir ends in '/') as the Vulkan library. native_lib_dir: where the hooks are. tmp_dir:
 * a writable folder. Returns a dlopen handle with vkGetInstanceProcAddr, or NULL with the reason in err. */
void *gpu_driver_open(const char *driver_dir, const char *lib_name, const char *native_lib_dir,
                      const char *tmp_dir, char *err, size_t err_len);

/* Guards against a driver that crashes at every start: a file that exists while one is tried. Begin before opening it: false
 * means the last try failed, so use the system's driver. End once frames are shown. */
bool gpu_driver_guard_begin(const char *guard_path);
void gpu_driver_guard_end(const char *guard_path);
