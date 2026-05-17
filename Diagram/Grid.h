

#pragma once
#include "DiagramTemplate.h"
#include <SDL3/SDL.h>

class Grid : public DiagramTemplate {
public:
	Grid(GameWindow& w);
	~Grid();
	void rysuj() override;
	void handleEvent(SDL_Event& ev) override {};
private:
};