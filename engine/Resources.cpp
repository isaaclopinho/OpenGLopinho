/*
 * Resources.cpp
 *
 * Author: Isaac
 */

#include "Resources.h"

#include <filesystem>

#include <SDL.h>

#ifndef ASSETS_DIR
#define ASSETS_DIR ""
#endif

const std::string& Resources::Root() {
	static const std::string ROOT = [] {
		std::string base;
		if (char* path = SDL_GetBasePath()) {
			base = path;
			SDL_free(path);
		}
		// an installed game has its asset folders next to the executable
		std::error_code error;
		if (!base.empty() && std::filesystem::is_directory(base + "shaders", error)) {
			return base;
		}
		return std::string(ASSETS_DIR);
	}();
	return ROOT;
}

std::string Resources::Path(const std::string& file) {
	if (file.empty() || std::filesystem::path(file).is_absolute()) {
		return file;
	}
	return Root() + file;
}
