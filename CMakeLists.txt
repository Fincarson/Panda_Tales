cmake_minimum_required(VERSION 3.20)

# =========================
# Project
# =========================
project(Panda_Tales LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Put the exe in the build folder root (nice for CLion/Ninja)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")

# =========================
# Sources (C)
# =========================
file(GLOB_RECURSE SRC_C CONFIGURE_DEPENDS
        "${PROJECT_SOURCE_DIR}/Src/*.c"
)
file(GLOB_RECURSE SRC_H CONFIGURE_DEPENDS
        "${PROJECT_SOURCE_DIR}/Src/*.h"
)

add_executable(Panda_Tales ${SRC_C} ${SRC_H})

target_include_directories(Panda_Tales PRIVATE
        "${PROJECT_SOURCE_DIR}/Src"
        "${PROJECT_SOURCE_DIR}"
)

# =========================
# CMake-only workaround for your duplicate symbols
# (This matches your current error log: ld.lld duplicate symbol ...)
# =========================
if (CMAKE_C_COMPILER_ID MATCHES "Clang|GNU")
    # Makes "multiple tentative globals" not explode at link time
    target_compile_options(Panda_Tales PRIVATE -fcommon)

    # Brute-force: allow multiple strong definitions too (lld/ld)
    # Using LINKER: form makes sure it is passed to the linker.
    target_link_options(Panda_Tales PRIVATE "LINKER:--allow-multiple-definition")
endif()

# =========================
# Allegro (Windows)
# =========================
if (WIN32)
    # Set this to the Allegro install root that contains include/, lib/, bin/
    # You can edit this ONCE and forget about it.
    set(ALLEGRO_ROOT "D:/Library/Allegro/allegro-x86_64-w64-mingw32-gcc-13.2.0-posix-seh-static-5.2.9.0/allegro"
            CACHE PATH "Allegro root folder (must contain include/, lib/, bin/)")

    # If you still also have C:/allegro, we also try it automatically as a fallback.
    set(_ALLEGRO_HINTS
            "${ALLEGRO_ROOT}"
            "C:/allegro"
            "D:/allegro"
    )

    find_path(ALLEGRO_INCLUDE_DIR
            NAMES allegro5/allegro.h
            HINTS ${_ALLEGRO_HINTS}
            PATH_SUFFIXES include
            REQUIRED
    )

    # Import lib for the DLL (your log shows liballegro_monolith.dll.a)
    find_library(ALLEGRO_MONOLITH_LIB
            NAMES allegro_monolith liballegro_monolith liballegro_monolith.dll.a
            HINTS ${_ALLEGRO_HINTS}
            PATH_SUFFIXES lib
            REQUIRED
    )

    target_include_directories(Panda_Tales PRIVATE "${ALLEGRO_INCLUDE_DIR}")
    target_link_libraries(Panda_Tales PRIVATE "${ALLEGRO_MONOLITH_LIB}")

    # Common Windows libs (your log already links these; keep stable)
    target_link_libraries(Panda_Tales PRIVATE winmm psapi ole32 uuid)

    # =========================
    # Copy Assets next to the exe after build
    # =========================
    add_custom_command(TARGET Panda_Tales POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${PROJECT_SOURCE_DIR}/Assets"
            "$<TARGET_FILE_DIR:Panda_Tales>/Assets"
    )

    # =========================
    # Copy Allegro DLL next to the exe after build (monolith)
    # =========================
    find_file(ALLEGRO_MONOLITH_DLL
            NAMES allegro_monolith-5.2.dll
            HINTS ${_ALLEGRO_HINTS}
            PATH_SUFFIXES bin
    )

    if (ALLEGRO_MONOLITH_DLL)
        add_custom_command(TARGET Panda_Tales POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${ALLEGRO_MONOLITH_DLL}"
                "$<TARGET_FILE_DIR:Panda_Tales>"
        )
    else()
        message(WARNING "Could not find allegro_monolith-5.2.dll under ALLEGRO_ROOT/bin. If the exe won't run, copy the DLL next to the exe manually.")
    endif()

else()
    # =========================
    # Linux/macOS via pkg-config (optional)
    # =========================
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(ALLEGRO5 REQUIRED
            allegro-5 allegro_main-5 allegro_font-5 allegro_dialog-5
            allegro_primitives-5 allegro_image-5 allegro_ttf-5
            allegro_audio-5 allegro_acodec-5
    )

    target_include_directories(Panda_Tales PRIVATE ${ALLEGRO5_INCLUDE_DIRS})
    target_link_directories(Panda_Tales PRIVATE ${ALLEGRO5_LIBRARY_DIRS})
    target_compile_options(Panda_Tales PRIVATE ${ALLEGRO5_CFLAGS_OTHER})
    target_link_libraries(Panda_Tales PRIVATE ${ALLEGRO5_LIBRARIES})

    add_custom_command(TARGET Panda_Tales POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${PROJECT_SOURCE_DIR}/Assets"
            "$<TARGET_FILE_DIR:Panda_Tales>/Assets"
    )
endif()