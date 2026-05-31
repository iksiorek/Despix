#pragma once
#include <iostream>
#include <vector>
#include <SDL3/SDL.h>
#include "Objects/ObjectRender.h"

class FunctionDraw;
class Button;
class TextInputField;
class ViewBlock;

class ContainerEntry : public ObjectRender
{
private:
	int border = 0; 
	float gap = 100;
	int offsetValue = 70;
	float xoffset = 0;
	float yoffset = 0;
	int VariablePosition = 0;
	void DodajTekst(std::string text, int fontsize, float xpos, float ypos, SDL_Color c = { 255,255,255,0 });
public:
	FunctionDraw* graf = nullptr;
	//Button* PrzyciskG = nullptr;
	//Button* PrzyciskD = nullptr;
	TextInputField* InputFunction = nullptr;
	std::vector<TextInputField*> variableInputs; 
	std::vector<std::string> variableNames;
	std::vector< TextInputField*> RGBcolors;
	std::vector<ViewBlock*> TextBlockVariables;
	ViewBlock* ColorFunctionBlock = nullptr;
	
	ViewBlock* tlo = nullptr; 
	void SetOffset();
	void SubTractOffset();
	void AddOffset();
	ContainerEntry(GameWindow& w);
	void rysuj() override {};
	virtual void handleEvent(SDL_Event& ev) override {};
	~ContainerEntry();
	int GetBorder() {
		return border;
	}
	bool czyPoleIstnieje(std::string nazwa);
	void dodajDynamicznePole(std::string nazwa, double wartosc);


};