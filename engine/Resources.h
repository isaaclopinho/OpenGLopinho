/*
 * Resources.h
 *
 * Finds the asset folders (next to the executable, or the source tree in
 * development builds).
 *
 * Author: Isaac
 */

#ifndef RESOURCES_H_
#define RESOURCES_H_

#include <string>

class Resources {
public:
	// Full path of an asset; absolute paths are returned unchanged.
	static std::string Path(const std::string& file);
	// The folder assets are read from (with a trailing slash).
	static const std::string& Root();
};

#endif /* RESOURCES_H_ */
