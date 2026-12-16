cmake_minimum_required(VERSION 3.20)
project(fh2mouse VERSION 1.8.0 LANGUAGES C CXX RC)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# The platform: the submodule, or another checkout (-DFH2MOUSE_PLATFORM=..., e.g. one with Fast & Furious support, 2.10.0)
set(FH2MOUSE_PLATFORM ${CMAKE_SOURCE_DIR}/platform CACHE PATH "the FH2 Mod Platform source")
add_subdirectory(${FH2MOUSE_PLATFORM} platform)   # fh2mod_platform (d3dcompiler_47.dll / DWrite.dll) and fh2mod_api

add_library(fh2mouse SHARED src/fh2mouse.cpp src/keyicons.rc ${FH2MOUSE_PLATFORM}/third_party/minhook/src/hde/hde64.c)
# HDE (MinHook's, BSD 2-Clause): code_differs' instruction by instruction check in Fast & Furious
set_source_files_properties(${FH2MOUSE_PLATFORM}/third_party/minhook/src/hde/hde64.c PROPERTIES COMPILE_OPTIONS "$<$<NOT:$<BOOL:${MSVC}>>:-w>")
target_include_directories(fh2mouse PRIVATE ${FH2MOUSE_PLATFORM}/third_party/minhook/src)
# rc files don't track what they embed, so changing a key picture would not rebuild the DLL
file(GLOB KEY_ICONS CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/keyicons/*.png)
set_source_files_properties(src/keyicons.rc PROPERTIES OBJECT_DEPENDS "${KEY_ICONS}")
target_link_libraries(fh2mouse PRIVATE fh2mod_api user32 gdi32 ole32 windowscodecs uuid)
set_target_properties(fh2mouse PROPERTIES OUTPUT_NAME FH2Mouse PREFIX "")
target_compile_definitions(fh2mouse PRIVATE FH2MOUSE_VERSION="${PROJECT_VERSION}"
                           _WIN32_WINNT=0x0A00 WIN32_LEAN_AND_MEAN NOMINMAX UNICODE _UNICODE)
if(MSVC)
    target_compile_options(fh2mouse PRIVATE /W4 /utf-8)
else()
    # -fms-extensions: __try/__except around the calls into the game's UI code.
    target_compile_options(fh2mouse PRIVATE -Wall -Wextra -fms-extensions -O2)
    target_link_options(fh2mouse PRIVATE -static -s)
endif()
