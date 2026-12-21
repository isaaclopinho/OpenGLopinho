cmake_minimum_required(VERSION 3.25)
project(OpenGLopinho C CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/Project1)

# --- Dependencies (vcpkg manifest: vcpkg.json) ---
find_package(SDL2 CONFIG REQUIRED)
find_package(SDL2_mixer CONFIG REQUIRED)
find_package(GLEW REQUIRED)
find_package(glm CONFIG REQUIRED)
find_package(assimp CONFIG REQUIRED)
find_package(OpenAL CONFIG REQUIRED)
find_package(Bullet CONFIG REQUIRED)
find_package(Stb REQUIRED)
find_package(OpenGL REQUIRED)
find_package(Ogg CONFIG REQUIRED)
find_package(Vorbis CONFIG REQUIRED)
find_package(unofficial-theora CONFIG REQUIRED)
# The code includes <SDL.h> and <al.h> without their folder prefix
find_path(SDL2_HEADER_DIR SDL.h PATH_SUFFIXES SDL2 REQUIRED)
find_path(AL_HEADER_DIR al.h PATH_SUFFIXES AL REQUIRED)

# --- Game ---
file(GLOB GAME_SOURCES CONFIGURE_DEPENDS
    ${SRC_DIR}/*.cpp ${SRC_DIR}/*.c ${SRC_DIR}/GameSrc/*.cpp)
add_executable(OpenGLopinho ${GAME_SOURCES})

target_include_directories(OpenGLopinho PRIVATE
    ${SRC_DIR} ${SDL2_HEADER_DIR} ${AL_HEADER_DIR} ${BULLET_INCLUDE_DIRS} ${Stb_INCLUDE_DIR})
target_compile_definitions(OpenGLopinho PRIVATE
    GLM_ENABLE_EXPERIMENTAL _CRT_SECURE_NO_WARNINGS NOMINMAX)

if(MSVC)
    # /MP: compile the files of the target in parallel (the VS generator
    # otherwise compiles one file at a time); /utf-8: sources are UTF-8
    target_compile_options(OpenGLopinho PRIVATE /MP /utf-8)
endif()

# Heavy third-party headers, compiled once instead of once per file
target_precompile_headers(OpenGLopinho PRIVATE
    $<$<COMPILE_LANGUAGE:CXX>:<GL/glew.h$<ANGLE-R>>
    $<$<COMPILE_LANGUAGE:CXX>:<SDL.h$<ANGLE-R>>
    $<$<COMPILE_LANGUAGE:CXX>:<glm/glm.hpp$<ANGLE-R>>
    $<$<COMPILE_LANGUAGE:CXX>:<glm/gtc/matrix_transform.hpp$<ANGLE-R>>
    $<$<COMPILE_LANGUAGE:CXX>:<glm/gtx/rotate_vector.hpp$<ANGLE-R>>
    $<$<COMPILE_LANGUAGE:CXX>:<btBulletDynamicsCommon.h$<ANGLE-R>>
    $<$<COMPILE_LANGUAGE:CXX>:<assimp/scene.h$<ANGLE-R>>
    $<$<COMPILE_LANGUAGE:CXX>:<string$<ANGLE-R>>
    $<$<COMPILE_LANGUAGE:CXX>:<vector$<ANGLE-R>>
    $<$<COMPILE_LANGUAGE:CXX>:<unordered_map$<ANGLE-R>>
    $<$<COMPILE_LANGUAGE:CXX>:<iostream$<ANGLE-R>>)

target_link_libraries(OpenGLopinho PRIVATE
    SDL2::SDL2 SDL2::SDL2main
    $<IF:$<TARGET_EXISTS:SDL2_mixer::SDL2_mixer>,SDL2_mixer::SDL2_mixer,SDL2_mixer::SDL2_mixer-static>
    GLEW::GLEW glm::glm assimp::assimp OpenAL::OpenAL OpenGL::GL
    ${BULLET_LIBRARIES}
    unofficial::theora::theoradec Vorbis::vorbis Ogg::ogg)

# Run from Project1/ so res/ and shaders/ are found
set_target_properties(OpenGLopinho PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY ${SRC_DIR})
