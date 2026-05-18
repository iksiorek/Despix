#pragma once
#include "DiagramTemplate.h"
#include <string>
#include <SDL3/SDL.h>

class FunctionDraw : public DiagramTemplate
{
private:
	std::string FunctionString = " ";
	bool changed = true;
	std::string OldFunctionString = " ";
public:
	FunctionDraw(GameWindow& w);
	~FunctionDraw();
	void rysuj() override;
	void handleEvent(SDL_Event& ev) override {};
	void SetStringFunction(std::string st);
	SDL_Color GetColor();
};
