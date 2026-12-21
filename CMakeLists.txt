cmake_minimum_required(VERSION 3.25)
project(OpenGLopinho LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# --- Dependencies (vcpkg manifest: vcpkg.json) --------------------------------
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

# --- Third-party code ----------------------------------------------------------

# TheoraPlay: Ogg Theora/Vorbis video decoding (the intro and story videos)
add_library(theoraplay STATIC third_party/theoraplay/theoraplay.c)
target_link_libraries(theoraplay PUBLIC unofficial::theora::theoradec Vorbis::vorbis Ogg::ogg)

# stb_image's implementation, optimized even in Debug: unoptimized, loading a level takes
# several times longer. /O2 cannot be combined with /RTC1, so the runtime checks are
# dropped for C files (only third-party code: stb_image and TheoraPlay).
string(REPLACE "/RTC1" "" CMAKE_C_FLAGS_DEBUG "${CMAKE_C_FLAGS_DEBUG}")
add_library(stb_image_impl STATIC engine/stb_image_impl.c)
target_include_directories(stb_image_impl PRIVATE ${Stb_INCLUDE_DIR})
if(MSVC)
	target_compile_options(stb_image_impl PRIVATE $<$<CONFIG:Debug>:/O2>)
endif()

# Heavy third-party headers, compiled once instead of once per file
set(PRECOMPILED_HEADERS
	<GL/glew.h> <SDL.h> <glm/glm.hpp> <glm/gtc/matrix_transform.hpp> <glm/gtx/rotate_vector.hpp>
	<btBulletDynamicsCommon.h> <assimp/scene.h> <string> <vector> <unordered_map> <iostream>)

function(set_project_options target)
	if(MSVC)
		# /MP: compile the target's files in parallel (the VS generator otherwise compiles
		# one at a time); /utf-8: sources are UTF-8
		target_compile_options(${target} PRIVATE /MP /utf-8 /W3)
	else()
		target_compile_options(${target} PRIVATE -Wall)
	endif()
	target_precompile_headers(${target} PRIVATE ${PRECOMPILED_HEADERS})
endfunction()

# --- Engine --------------------------------------------------------------------
# Rendering, physics, audio, input, video, states: nothing specific to this game.

file(GLOB ENGINE_SOURCES CONFIGURE_DEPENDS engine/*.cpp)
add_library(engine STATIC ${ENGINE_SOURCES})
target_include_directories(engine PUBLIC
	${SDL2_HEADER_DIR} ${AL_HEADER_DIR} ${BULLET_INCLUDE_DIRS} ${Stb_INCLUDE_DIR})
target_compile_definitions(engine
	PUBLIC
		GLM_ENABLE_EXPERIMENTAL _CRT_SECURE_NO_WARNINGS NOMINMAX
		# The code expects glm::mat4 m; to be the identity, as in glm before 0.9.9
		GLM_FORCE_CTOR_INIT
	PRIVATE
		# assets are read from here when they are not next to the executable (development)
		ASSETS_DIR="${CMAKE_SOURCE_DIR}/")
target_link_libraries(engine PUBLIC
	SDL2::SDL2
	$<IF:$<TARGET_EXISTS:SDL2_mixer::SDL2_mixer>,SDL2_mixer::SDL2_mixer,SDL2_mixer::SDL2_mixer-static>
	GLEW::GLEW glm::glm assimp::assimp OpenAL::OpenAL OpenGL::GL
	${BULLET_LIBRARIES} theoraplay stb_image_impl)
set_project_options(engine)

# --- Game ----------------------------------------------------------------------
# Everything but main.cpp goes in a library, so tests and tools can use the game code.

file(GLOB GAME_SOURCES CONFIGURE_DEPENDS game/*.cpp)
list(REMOVE_ITEM GAME_SOURCES ${CMAKE_SOURCE_DIR}/game/main.cpp)
add_library(game STATIC ${GAME_SOURCES})
target_link_libraries(game PUBLIC engine)
set_project_options(game)

add_executable(OpenGLopinho game/main.cpp)
target_link_libraries(OpenGLopinho PRIVATE game SDL2::SDL2main)
set_target_properties(OpenGLopinho PROPERTIES OUTPUT_NAME Shogun)
set_project_options(OpenGLopinho)

# --- Distribution: cmake --install build --config Release --prefix <folder> -----
# The executable, its DLLs and the asset folders side by side (the engine finds the
# assets next to the executable).
set(ASSET_FOLDERS models img sounds music videos shaders)
install(TARGETS OpenGLopinho RUNTIME DESTINATION .)
# every DLL vcpkg put next to the executable, including indirect ones (zlib, pugixml... for assimp)
install(DIRECTORY $<TARGET_FILE_DIR:OpenGLopinho>/ DESTINATION . FILES_MATCHING PATTERN "*.dll")
foreach(folder ${ASSET_FOLDERS})
	install(DIRECTORY ${folder} DESTINATION .)
endforeach()
