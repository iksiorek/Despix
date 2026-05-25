#pragma once	
#include "axis.h"
#include <SDL3/SDL.h>
#include "../GameWindow.h"
// TO DO: Wykonac skalowanie osi i wrzucic do pieca(rysuj)
axis::axis(GameWindow& win) : DiagramTemplate(win,0)
{
	sizeWidth = window->GetLogicWidth();
	sizeHeight = window->GetLogicHeight();
	PixelSize = window->GetPixelSize();
	scaleDiagram = window->GetXscale();
	xPos = 0;
	yPos = 0;
	float const centerY = sizeHeight / 2;
	float const centerX = sizeWidth / 2;
	//tworzenie osi Y z odpowiednia skala(zadzialaj pls od strzala)
	LTexture* texture = new LTexture(window->renderer);
	texture->CreateTexture(PixelSize * 6, sizeHeight);
	texture->ClearTexture();
	texture->CreateFillRectangleToTexture(PixelSize, sizeHeight, SDL_Color(0, 0, 0, 255), PixelSize, 0);
	// totalny benger petla.
	for (int i = 0; i < centerY + 5; i = i + PixelSize) { // dodane +5 NA PEWNO wyrenderowal cala oske
		if (((i / PixelSize) % scaleDiagram) == 0) {
			texture->CreateFillRectangleToTexture(PixelSize * 3, PixelSize, SDL_Color(0, 0, 0, 255), 0, centerY + i - (PixelSize / 2));
			texture->CreateFillRectangleToTexture(PixelSize * 3, PixelSize, SDL_Color(0, 0, 0, 255), 0, centerY - i - (PixelSize / 2));
			// ale bedzie rizz jak to zadziala taki tuff bede.
		}
	}
	texture->CreateFillRectangleToTexture(PixelSize * 3, PixelSize, SDL_Color(0, 128, 0, 255), 0, centerY - (PixelSize / 2));
	TextureList.push_back(texture); // GUWNO ORZYLO od strzala.



	texture = nullptr;
	//tworzenie osi X z odpowiednia skala(zadzialaj pls od strzala)
	texture = new LTexture(window->renderer);
	texture->CreateTexture(sizeWidth, PixelSize * 3);
	texture->ClearTexture();
	texture->CreateFillRectangleToTexture(sizeWidth, PixelSize, SDL_Color(0, 0, 0, 255), 0, PixelSize);
	// totalny benger petla.
	for (int i = 0; i < centerX + 5; i = i + PixelSize) { // dodane +5 NA PEWNO wyrenderowal cala oske
		if (((i / PixelSize) % scaleDiagram) == 0) {
			texture->CreateFillRectangleToTexture(PixelSize, PixelSize * 3, SDL_Color(0, 0, 0, 255), centerX + i - (PixelSize / 2), 0);
			texture->CreateFillRectangleToTexture(PixelSize, PixelSize * 3, SDL_Color(0, 0, 0, 255), centerX - i - (PixelSize / 2), 0);
			// ale bedzie rizz jak to zadziala taki tuff bede.
		}
	}
	texture->CreateFillRectangleToTexture(PixelSize, PixelSize * 3, SDL_Color(0, 128, 0, 255), centerX - (PixelSize / 2), 0);
	TextureList.push_back(texture); // GUWNO ORZYLO od strzala.

}


// wez Rozmiar w tym wypadku okna najwyzej zmienie to na reczne dodawnaie zobacz jak.
void axis::rysuj() {






	/*
	for (auto& obj : TextureList) {
		//wez sie wyrenderuj na srodku pls.
		float renderpos = (sizeWidth / 2.0f) - (PixelSize * 3.0f / 2.0f);
		obj->render(renderpos, 0);

	}
	*/
	float renderpos_x = (sizeWidth / 2.0f) - (PixelSize * 3.0f / 2.0f);
	TextureList.at(0)->render(renderpos_x, 0);

	float renderpos_y = (sizeHeight / 2.0f) - (PixelSize * 3.0f / 2.0f);
	TextureList.at(1)->render(0, renderpos_y);
}

axis::~axis()
{
	/*
	for (auto& obj : TextureList) {
		obj->destroy();
		delete obj;
	}
	*/
}