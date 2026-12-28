cmake_minimum_required(VERSION 3.20)
project(bulkslash VERSION 1.0.1 LANGUAGES C)
if(ANDROID)
    enable_language(CXX)
endif()

# The game's C is made from ../match by tools/translate.py into gen/, before the build:
#   python port/tools/translate.py

set(CMAKE_C_STANDARD 11)
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "" FORCE)
endif()
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

if(NOT MSVC)            # no folders of the one who builds it in the program
    add_compile_options(-ffile-prefix-map=${CMAKE_CURRENT_SOURCE_DIR}/..=.)
    if(FETCHCONTENT_SOURCE_DIR_SDL3)
        add_compile_options(-ffile-prefix-map=${FETCHCONTENT_SOURCE_DIR_SDL3}=SDL)
    endif()
endif()

find_package(SDL3 CONFIG QUIET)
if(NOT SDL3_FOUND)
    include(FetchContent)
    set(SDL_SHARED OFF)
    set(SDL_STATIC ON)
    FetchContent_Declare(SDL3 URL https://github.com/libsdl-org/SDL/releases/download/release-3.2.20/SDL3-3.2.20.tar.gz
        PATCH_COMMAND ${CMAKE_COMMAND} -P ${CMAKE_CURRENT_SOURCE_DIR}/sdl_patch.cmake)
    FetchContent_MakeAvailable(SDL3)
endif()

file(GLOB GAME CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/gen/*.c)
if(NOT GAME)
    message(FATAL_ERROR "port/gen is empty: run  python port/tools/translate.py  first")
endif()
file(GLOB OURS CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/src/*.c)

option(PILOT "Plays stages by itself, for tests: first run  python port/tests/pilot_addresses.py" OFF)
if(PILOT)
    list(APPEND OURS ${CMAKE_CURRENT_SOURCE_DIR}/tests/pilot.c)
    add_compile_definitions(PILOT)
endif()
if(ANDROID)
    # SDL's activity loads libmain.so. port/tools/package.py android gets SDL and libadrenotools, and starts Gradle
    file(GLOB PHONE CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/src/android/*.c)
    add_library(bulkslash SHARED ${OURS} ${GAME} ${PHONE})
    set_target_properties(bulkslash PROPERTIES OUTPUT_NAME main)
    add_subdirectory(${ADRENOTOOLS} ${CMAKE_BINARY_DIR}/adrenotools EXCLUDE_FROM_ALL)
    target_link_libraries(bulkslash PRIVATE adrenotools dl)
    # as on a PC: char has a sign, and what is multiplied and added is rounded twice
    target_compile_options(bulkslash PRIVATE -fsigned-char -ffp-contract=off)
    target_link_options(bulkslash PRIVATE -Wl,--strip-debug)        # the names of the routines stay, for reports of crashes
else()
    add_executable(bulkslash ${OURS} ${GAME})
endif()
if(CMAKE_SYSTEM_NAME STREQUAL "Linux" AND NOT ANDROID AND CMAKE_SYSTEM_PROCESSOR MATCHES "^(aarch64|arm64|x86_64|AMD64)$")
    if(CMAKE_SYSTEM_PROCESSOR MATCHES "^(aarch64|arm64)$")
        set(NO_BRANCH_PROTECTION -mbranch-protection=none)
    endif()
    # Save states (src/state.c) hold the game's C stack: what it points to has to be at the same place each time, and nothing
    # in it may differ from one start to the next
    target_compile_options(bulkslash PRIVATE -fno-pie -fno-stack-protector ${NO_BRANCH_PROTECTION})
    target_link_options(bulkslash PRIVATE -no-pie)
endif()
target_include_directories(bulkslash PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
if(TARGET SDL3::SDL3-static)
    target_link_libraries(bulkslash PRIVATE SDL3::SDL3-static)
else()
    target_link_libraries(bulkslash PRIVATE SDL3::SDL3)
endif()
if(WIN32)
    enable_language(RC)
    target_sources(bulkslash PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/bulkslash.rc)      # the icon: tools/icon.py
    # no console window; the game's routines call each other deeper than Windows' 1 MB of stack may allow
    set_target_properties(bulkslash PROPERTIES WIN32_EXECUTABLE ON)
    if(MSVC)
        target_link_options(bulkslash PRIVATE /STACK:8388608)
    else()
        target_link_options(bulkslash PRIVATE -static -Wl,--stack,8388608)
        set_target_properties(bulkslash PROPERTIES LINK_FLAGS_RELEASE -s)
    endif()
endif()
target_compile_definitions(bulkslash PRIVATE BULKSLASH_VERSION="${PROJECT_VERSION}")
if(UNIX)
    target_link_libraries(bulkslash PRIVATE m)
    if(NOT APPLE AND NOT ANDROID)       # SDL loads what there is of X11, Wayland, PulseAudio and so on by itself: none of them must be there
        target_link_options(bulkslash PRIVATE -Wl,--as-needed)
    endif()
endif()
if(MSVC)
    target_compile_definitions(bulkslash PRIVATE _CRT_SECURE_NO_WARNINGS)
    set_source_files_properties(${GAME} PROPERTIES COMPILE_OPTIONS "/w")
else()
    set_source_files_properties(${OURS} PROPERTIES COMPILE_OPTIONS "-Wall;-Wextra")
    # the game's code casts between kinds of functions and overflows as the Saturn did
    set_source_files_properties(${GAME} PROPERTIES COMPILE_OPTIONS "-w;-fwrapv;-fno-strict-aliasing")
endif()
