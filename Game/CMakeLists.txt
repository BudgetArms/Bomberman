cmake_minimum_required(VERSION 4.1)

set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

message("\n")
message("${PROJECT_NAME} CMake")

if(EMSCRIPTEN)
    set(PROJECT_NAME ${PROJECT_NAME}_web)
    set(TARGET_PARAM)
else()
    set(PROJECT_NAME ${PROJECT_NAME})

    if(ENABLE_CONSOLE)
        set(TARGET_PARAM WIN32)
    else()
        set(TARGET_PARAM)
    endif()

endif()


add_executable(${PROJECT_NAME} ${TARGET_PARAM}
    "Main.cpp"

    "Base/BombHandler.cpp"
    "Base/CommonManagerVariables.hpp"
    "Base/DirectionEnum.hpp"
    "Base/EnemyMovement.cpp"
    "Base/GameMode.hpp"
    "Base/Level.cpp"
    "Base/LevelGraphNode.cpp"
    "Base/LevelGridGraph.cpp"
    "Base/LevelNodeType.hpp"
    "Base/SoundAssets.hpp"

    "Commands/ForceDamageCommand.cpp"
    "Commands/ForceMoveCommand.cpp"
    "Commands/LogMousePositionCommand.cpp"
    "Commands/MoveCommand.cpp"
    "Commands/PlaceBombCommand.cpp"
    "Commands/RemoteControlBombCommand.cpp"
    "Commands/SelectionCommands.cpp"
    "Commands/SkipLevelCommand.cpp"
    "Commands/ToggleMuteSoundsCommand.cpp"

    "Components/BombComponent.cpp"
    "Components/BombermanComponent.cpp"
    "Components/DoorComponent.cpp"
    "Components/EnemyComponent.cpp"
    "Components/FireComponent.cpp"
    "Components/GridComponent.cpp"
    "Components/HitboxComponent.cpp"
    "Components/ItemComponent.cpp"
    "Components/LifeComponent.cpp"
    "Components/LifeDisplayComponent.cpp"
    "Components/ManagersComponent.cpp"
    "Components/MovementGridComponent.cpp"
    "Components/RenderCenterComponent.cpp"
    "Components/ScoreComponent.cpp"
    "Components/ScoreDisplayComponent.cpp"
    "Components/TemporaryWallComponent.cpp"

    "Managers/CollisionManager.cpp"
    "Managers/LevelManager.cpp"
    "Managers/ScenesManager.cpp"

    "States/Entities/BombermanStates.cpp"
    "States/Entities/EnemyStates.cpp"
    "States/Entities/EntityState.cpp"

    "States/UI/GameModeSelectionState.cpp"
    "States/UI/GameState.cpp"
    "States/UI/InputLeaderboardNameState.cpp"
    "States/UI/LeaderboardState.cpp"
    "States/UI/MainMenuState.cpp"
    "States/UI/SceneState.cpp"
)


# Compile at max warning level + treat warnings as errors
if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /W4 /WX)
else()
    target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -Wpedantic -Werror)
    target_link_libraries(${PROJECT_NAME} PRIVATE stdc++exp)
endif()


if(EMSCRIPTEN)
    target_link_options(${PROJECT_NAME} PRIVATE
        "-sEXPORTED_FUNCTIONS=[_main,_malloc,_free]"
        "-sEXPORTED_RUNTIME_METHODS=[HEAPF32,ccall,cwrap]"
    )
endif()

if(STEAMWORKS_ENABLED)
    target_compile_definitions(${PROJECT_NAME} PRIVATE
        "STEAMWORKS_ENABLED"
    )
endif()

target_include_directories(${ENGINE_NAME} PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(${PROJECT_NAME} PUBLIC ${ENGINE_NAME})


# Link AddressSanitizer
if(ENABLE_ASAN)
    target_link_libraries(${PROJECT_NAME} PRIVATE asan)

    # Link Sanitizer
    if(ENABLE_ASAN)
        target_link_libraries(${PROJECT_NAME} PRIVATE asan)
        target_link_libraries(${ENGINE_NAME} PRIVATE asan)
    endif()
endif()


if(EMSCRIPTEN)
    set_target_properties(${PROJECT_NAME} PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
    )

    set(EMSCRIPTEN_COMPILE_FLAGS "${EMSCRIPTEN_LINK_FLAGS} -g")
    set(EMSCRIPTEN_LINK_FLAGS "${EMSCRIPTEN_LINK_FLAGS} -sUSE_FREETYPE=1 -sUSE_HARFBUZZ=1 -g -sALLOW_MEMORY_GROWTH \
        --preload-file \"${CMAKE_SOURCE_DIR}/${RESOURCE_FOLDER_NAME}@/\"")

    # Use the Emscripten toolchain
    set(CMAKE_TOOLCHAIN_FILE "${CMAKE_SOURCE_DIR}/cmake/EmscriptenToolchain.cmake")

    # Additional settings for Emscripten build
    set_target_properties(${PROJECT_NAME} PROPERTIES
        COMPILE_FLAGS "${EMSCRIPTEN_COMPILE_FLAGS}"
        LINK_FLAGS "${EMSCRIPTEN_LINK_FLAGS}"
    )

    add_custom_command(
        TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND "${CMAKE_COMMAND}" -E copy_directory
        "${CMAKE_SOURCE_DIR}/web"
        "${CMAKE_BINARY_DIR}"
    )

    # Have emscripten generate a html page too.
    set(CMAKE_EXECUTABLE_SUFFIX ".html")

endif()


if(WIN32)
    add_custom_command(
        TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND "${CMAKE_COMMAND}" -E copy_directory
        "${CMAKE_SOURCE_DIR}/${RESOURCE_FOLDER_NAME}"
        "${CMAKE_BINARY_DIR}/${PROJECT_FOLDER}/${RESOURCE_FOLDER_NAME}"
    )
endif()


message("\n")

