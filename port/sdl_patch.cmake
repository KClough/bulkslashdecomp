# Changes SDL 3.2.20 (cmake -DSDL_FOLDER=... -P sdl_patch.cmake; twice does no harm): its Vulkan part doesn't move pictures and
# buffers together in the card's memory any more. It does that while another command buffer still uses the old ones, and
# then the picture could be black, such as with water in a small picture. SDL 3.4 does it in another way.
if(NOT SDL_FOLDER)
    set(SDL_FOLDER .)
endif()
set(FILE "${SDL_FOLDER}/src/gpu/vulkan/SDL_gpu_vulkan.c")
file(READ "${FILE}" TEXT)
set(OLD "renderer->allocationsToDefragCount == 0 &&\n            !renderer->defragInProgress) {")
set(NEW "false && // changed for Bulk Slash: nothing is moved\n            renderer->allocationsToDefragCount == 0 &&\n            !renderer->defragInProgress) {")
string(FIND "${TEXT}" "changed for Bulk Slash" DONE)
if(DONE EQUAL -1)
    string(FIND "${TEXT}" "${OLD}" AT)
    if(AT EQUAL -1)
        message(FATAL_ERROR "This is not the SDL that was expected")
    endif()
    string(REPLACE "${OLD}" "${NEW}" TEXT "${TEXT}")
    file(WRITE "${FILE}" "${TEXT}")
endif()
