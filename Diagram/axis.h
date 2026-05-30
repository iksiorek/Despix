#pragma once	
#include "DiagramTemplate.h"
#include <SDL3/SDL.h>
class axis : public DiagramTemplate
{
public:
	void rysuj() override;
	void handleEvent(SDL_Event& ev) override {};
	axis(GameWindow& win);
	struct Label {
		LTexture* tex;
		float x;
		float y;
	};
	std::vector<Label> labels;

	~axis();

private:
	bool changed = true;
	int oldPixelSize = 0;
	int oldScale = 0;
};