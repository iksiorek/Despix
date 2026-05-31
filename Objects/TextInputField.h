#pragma once	
#include <string>
#include <vector>
#include <SDL3/SDL.h>
#include "ObjectRender.h"

class TextInputField : public ObjectRender {
private:
	bool activeInput = false;
	bool changed = false;
	std::string TextValue = "";
	std::string assignedVariable = ""; // Nazwa zmiennej, np. "a" nazwa pola bardziej
public:
	bool wantsKeyboard() override { return true; } // TO DO:poprawic implementacje przejmowania klawiatury, nigdy nie uzyte trudno
	void setAssignedVariable(std::string var) { assignedVariable = var; }
	std::string getAssignedVariable() { return assignedVariable; }
	std::string GetText() {

		return TextValue;
	}
	void SetText(std::string text){
		TextValue = text;
		changed = true;
	}
	bool GetStateInput() {
		return activeInput;
	}
	bool GetStateChanged() {
		return changed;
	}
	void rysuj() override;
	void handleEvent(SDL_Event& ev) override;
	TextInputField(GameWindow& win, float w, float h, float xpos, float ypos, SDL_Color FieldColor, SDL_Color borderColor, int borderWidth);


	~TextInputField();
};