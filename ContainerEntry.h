#pragma once
#include <iostream>
#include <vector>
#include <SDL3/SDL.h>
#include "Objects/ObjectRender.h"

class FunctionDraw;
class Button;
class TextInputField;
class ViewBlock;

class ContainerEntry : ObjectRender
{
private:
	// czy potrzebuje tlo jako private ? Nie wiem
	int border = 0; //hehe mam bordera (:
	float gap = 100;
public:
	FunctionDraw* graf = nullptr;
	//Button* PrzyciskG = nullptr;
	//Button* PrzyciskD = nullptr;
	TextInputField* InputFunction = nullptr;
	std::vector< TextInputField*> variableslistfunction;
	std::vector< TextInputField*> RGBcolors;
	ViewBlock* ColorFunctionBlock = nullptr;
	ViewBlock* tlo = nullptr; // wali gdzies w tej okolicy errora ?
	ContainerEntry(GameWindow& w);
	void rysuj() override {};
	virtual void handleEvent(SDL_Event& ev) override {};
	~ContainerEntry();
	int GetBorder() {
		return border;
	}


};