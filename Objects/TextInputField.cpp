#pragma once
#include <SDL3/SDL.h>
#include "../GameWindow.h"
#include "TextInputField.h"


void TextInputField::rysuj() {
	for (auto& obj : TextureList) {
		obj->render(xPos, yPos);
	}
	if (changed) {
		TextureList.at(1)->ClearTexture();
		TextureList.at(1)->SetTexttoTexture(TextValue.c_str(), 20, 1);
		changed = false;
	}
}
void TextInputField::handleEvent(SDL_Event& ev) {
	const SDL_FPoint p = { window->logicX,window->logicY };
	SDL_FRect button{ .x = xPos,.y = yPos,.h = sizeHeight };
	button.w = sizeWidth; // chuj wie czego sie czepia
	if (ev.button.button == 1 && window->MouseClicked == 1 && SDL_PointInRectFloat(&p, &button)) {
		SDL_Log("Wlaczono tryb wpierdolu!!!!");
		activeInput = true;
		SDL_StartTextInput(window->window);
	}
	else if (ev.button.button == 1 && window->MouseClicked == 1 && !(SDL_PointInRectFloat(&p, &button))) {
		activeInput = false;
		SDL_Log("Wylaczono tryb KYSu");
		SDL_StopTextInput(window->window);
	}
	if (ev.type == SDL_EVENT_TEXT_INPUT) {
		if (activeInput) {
			TextValue += ev.text.text;
			changed = true;  // przebuduj tekstur�!
		}
	}
	if (ev.type == SDL_EVENT_KEY_DOWN) {
		if (activeInput && ev.key.key == SDLK_BACKSPACE && !TextValue.empty()) {
			TextValue.pop_back();
			changed = true; // przebuduj!
		}
	}
}
TextInputField::TextInputField(GameWindow& win, float w, float h, float xpos, float ypos, SDL_Color FieldColor, SDL_Color borderColor, int borderWidth) : ObjectRender(win,2) {
	// TLO POLA WPISOWEGO
	LTexture* texture = new LTexture(window->renderer);
	xPos = xpos;
	yPos = ypos;
	sizeWidth = w;
	sizeHeight = h;
	texture->CreateTexture(sizeWidth, sizeHeight);
	texture->CreateFillRectangleToTexture(sizeWidth, sizeHeight, borderColor, 0, 0);
	texture->CreateFillRectangleToTexture(sizeWidth - (borderWidth * 2), sizeHeight - (borderWidth * 2), FieldColor, 0 + borderWidth, 0 + borderWidth);
	TextureList.push_back(texture);
	texture = nullptr;
	// TEKST ps. du�o ��twiej stworzy� tak� sam� tekstur� ni� ja probwac zrzucic z gpu a wygladac to bedzie lepiej czanim ja "wyczyszcze" nisczy to sesns ktory chcialem miec dla tego "zastosowania" ale dziala.
	texture = new LTexture(window->renderer);
	texture->CreateTexture(sizeWidth, sizeHeight);
	texture->ClearTexture();
	//texture->CreateFillRectangleToTexture(sizeWidth, sizeHeight, borderColor, 0, 0);
	//texture->CreateFillRectangleToTexture(sizeWidth - (borderWidth * 2), sizeHeight - (borderWidth * 2), FieldColor, 0 + borderWidth, 0 + borderWidth);
	//texture->SetTexttoTexture(text);
	TextureList.push_back(texture);
}
TextInputField::~TextInputField() {
	/*
	for (auto& obj : TextureList) {
		obj->destroy();
		delete obj;
	}
	*/
}