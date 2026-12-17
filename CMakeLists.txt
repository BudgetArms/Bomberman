cmake_minimum_required(VERSION 4.1)

project(Bomberman)

set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

set(PROJECT_FOLDER "Game")
set(RESOURCE_FOLDER_NAME "Resources")

message("\nRoot CMakeList")

# Settings

# Submodule
set(UPDATE_SUBMODULES ON)

# Steamworks
set(STEAMWORKS_ROOT "${CMAKE_SOURCE_DIR}/3rdParty/steamworks")
set(STEAMWORKS_ENABLED ON)

# AddressSanitizer
option(ENABLE_ASAN "Build with AddressSanitizer" OFF)


# Enable Console
if(CMAKE_BUILD_TYPE STREQUAL "Release")
    set(ENABLE_CONSOLE ON)
else()
    set(ENABLE_CONSOLE OFF)
endif()


if(STEAMWORKS_ENABLED AND NOT EMSCRIPTEN AND EXISTS "${STEAMWORKS_ROOT}")
    set(STEAMWORKS_ENABLED ON)
else()
    set(STEAMWORKS_ENABLED OFF)
endif()


if(UPDATE_SUBMODULES)
    execute_process(
        COMMAND git submodule update --remote --rebase
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
        RESULT_VARIABLE GIT_SUBMODULE_RESULT
    )

    # Can be triggered because of unstaged changes
    if(NOT GIT_SUBMODULE_RESULT EQUAL 0)
        message(WARNING "Warning: failed to update the submodules")
    endif()
endif()

# Add AddressSanitizer
if(EMSCRIPTEN)
    SET(ENABLE_ASAN OFF CACHE BOOL "Build with AddressSanitizer" FORCE)
endif()

if(ENABLE_ASAN)
    message(STATUS "AddressSanitizer is Enabled")

    add_library(asan INTERFACE)

    if(MSVC)
        target_compile_options(asan INTERFACE
            /fsanitize=address
        )
    else()
        target_compile_options(asan INTERFACE
            -fsanitize=address
            -fno-omit-frame-pointer
            -g
        )

        target_link_options(asan INTERFACE
            -fsanitize=address
        )
    endif()
endif()


# Add Steamworks
if(STEAMWORKS_ENABLED)
    list(APPEND CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/cmake/steam")
    find_package(Steamworks QUIET)
    if(NOT Steamworks_FOUND)
        message("\n")
        message(WARNING "Steamworks package NOT found")
        set(STEAMWORKS_ENABLED FALSE)

    else()
        message("\n")
        message("Steamworks package Found")
        set(STEAMWORKS_ENABLED TRUE)

    endif()
endif()

add_subdirectory(BudgetArmsEngine)
add_subdirectory(Game)
