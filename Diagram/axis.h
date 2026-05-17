#pragma once	
#include "DiagramTemplate.h"
#include <SDL3/SDL.h>
class axis : public DiagramTemplate
{
public:
	void rysuj() override;
	void handleEvent(SDL_Event& ev) override {};
	axis(GameWindow& win);
	~axis();

private:
	bool changed = true;
};