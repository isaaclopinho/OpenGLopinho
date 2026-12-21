/*
 * PostProcessing.h
 *
 * Chain of post-processing passes applied to the rendered scene.
 */

#ifndef POSTPROCESSING_H_
#define POSTPROCESSING_H_

#include "ContrastChanger.h"
#include "Loader.h"
#include "RawModel.h"

class PostProcessing {
public:
	RawModel quad;
	ContrastChanger cc;

	void DoPostProcessing(GLuint colourTexture);
	void CleanUp();
	void Init();
	void Start();
	void End();

	~PostProcessing();
};

#endif /* POSTPROCESSING_H_ */
