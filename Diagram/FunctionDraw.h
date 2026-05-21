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
	SDL_Color Kolorek{0,0,0};
public:
	FunctionDraw(GameWindow& w);
	~FunctionDraw();
	void rysuj() override;
	void handleEvent(SDL_Event& ev) override {};
	void SetStringFunction(std::string st);
	SDL_Color GetColor();
	void SetColor(Uint8 r,Uint8 g, Uint8 b){
		Kolorek = {r,g,b};
	}
};
