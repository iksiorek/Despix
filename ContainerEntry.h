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
	// czy potrzebuje tlo jako private ? Nie wiem
	int border = 0; //hehe mam bordera (:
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
	std::vector<TextInputField*> variableInputs; // Ta jedna lista do wszystkiego
	std::vector<std::string> variableNames;
	std::vector< TextInputField*> RGBcolors;
	std::vector<ViewBlock*> TextBlockVariables;
	ViewBlock* ColorFunctionBlock = nullptr;
	
	ViewBlock* tlo = nullptr; // wali gdzies w tej okolicy errora ?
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