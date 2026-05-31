#pragma once
#include "../GameWindow.h"
#include "Grid.h"

// ZMIENIC SIZEWIDTH I SIZEHEIGHT
Grid::Grid(GameWindow& w) : DiagramTemplate(w,0) {
	sizeWidth = window->GetViewPortWidth();
	sizeHeight = window->GetViewPortHeight();
	PixelSize = window->GetPixelSize();
	scaleDiagram = window->GetXscale();
	xPos = 0;
	yPos = 0;
	renderposX = sizeWidth / 2 - PixelSize / 2 + window->GetPanX();
	renderposY = sizeHeight / 2 - PixelSize / 2;
	LTexture* texture = new LTexture(window->renderer);
	texture->CreateTexture(sizeWidth, sizeHeight);
	texture->ClearTexture();
	TextureList.push_back(texture);
}


void Grid::rysuj() {

	PixelSize = window->GetPixelSize();
	scaleDiagram = window->GetXscale();
	if (PixelSize != oldPixelSize || scaleDiagram != oldScale || CheckPanChange(window)) {
		oldPixelSize = PixelSize;
		oldScale = scaleDiagram;
		changed = true;
		SDL_Log("ZMIENIONO Klatke lub skale GRID");
	}
	if(changed){
	TextureList.at(0)->ClearTexture();
	float centerY = sizeHeight / 2 + window->GetPanY();
	float centerX = sizeWidth / 2 + window->GetPanX();
	if(scaleDiagram > 1){
	for (int i = 0; i < centerY + 5; i += PixelSize) {
		if (((i / PixelSize) % scaleDiagram) == 0) {
			for (int j = 0; j < centerX + 5; j += PixelSize) {
				if (((j / PixelSize) % scaleDiagram) == 0) {
					TextureList.at(0)->CreateFillRectangleToTexture(PixelSize, PixelSize, SDL_Color(150, 150, 255, 240), centerX + j - (PixelSize / 2), centerY + i - (PixelSize / 2));
					TextureList.at(0)->CreateFillRectangleToTexture(PixelSize, PixelSize, SDL_Color(150, 150, 255, 240), centerX - j - (PixelSize / 2), centerY + i - (PixelSize / 2));
					TextureList.at(0)->CreateFillRectangleToTexture(PixelSize, PixelSize, SDL_Color(150, 150, 255, 240), centerX + j - (PixelSize / 2), centerY - i - (PixelSize / 2));
					TextureList.at(0)->CreateFillRectangleToTexture(PixelSize, PixelSize, SDL_Color(150, 150, 255, 240), centerX - j - (PixelSize / 2), centerY - i - (PixelSize / 2));
				}
			}
		}
	}
	}
	changed = false;
	}
	TextureList.at(0)->render(xPos, yPos);

}

Grid::~Grid() {
	/*
	for (auto& obj : TextureList) {
		obj->destroy();
		delete obj;
	}
	*/
}