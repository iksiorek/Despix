#pragma once
#include "ObjectRender.h"
#include <SDL3/SDL.h>

class ViewBlock : public ObjectRender
{
private:
	/* data */
	// dodac zmienna by blokowac np jesli uzytkowni uzyje CreateText nie moze juz uzyc CreateTexture() chocia¿ morze.
public:
	ViewBlock(GameWindow& win);
	~ViewBlock();
	void CreateTexture(int w, int h, float xposrender, float yposrender);
	void addText(const char* text, int size, int textalign, const char* fontpath, SDL_Color c);
	//void addImage();
	void CreateFillRectangle(float w, float h, SDL_Color c, float xposrender, float yposrender);
	void addFillRectangle(float w, float h, float xpos, float ypos, SDL_Color buttonColor);
	void CreateText(const char* text, int size, float xpos, float ypos, SDL_Color c, const char* fontpath = "assets/fonts/minecraftia.ttf"); // domyslnie przezroczyste tlo
	//void CreateImage(std::string path);
	void rysuj() override;
	void handleEvent(SDL_Event& ev) override;

};
