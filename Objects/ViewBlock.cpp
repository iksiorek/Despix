#include "../GameWindow.h"
#include "ViewBlock.h"

ViewBlock::ViewBlock(GameWindow& win) : ObjectRender(win,2)
{

}

void ViewBlock::CreateTexture(int w, int h, float xposrender, float yposrender) {
	sizeWidth = w;
	sizeHeight = h;
	xPos = xposrender;
	yPos = yposrender;
	LTexture* texture = new LTexture(window->renderer);
	texture->CreateTexture(sizeWidth, sizeHeight);
	texture->ClearTexture();
	TextureList.push_back(texture);

}
void ViewBlock::addText(const char* text, int size, int textalign, const char* fontpath, SDL_Color c) {
	TextureList.at(0)->SetTexttoTexture(text, size, textalign, fontpath, c);
}
void ViewBlock::CreateText(const char* text, int size, float xposrender, float yposrender, SDL_Color c, const char* fontpath) {
	LTexture* texture = new LTexture(window->renderer);
	texture->CreateTextTexture(text, size, fontpath, c);
	this->xPos = xposrender;
	this->yPos = yposrender;
	TextureList.push_back(texture);
	SDL_Log("Stworzono tekst");
}
void ViewBlock::addFillRectangle(float w, float h, float xpos, float ypos, SDL_Color Color) {
	TextureList.at(0)->CreateFillRectangleToTexture(w, h, Color, xpos, ypos);
}

void ViewBlock::rysuj() {
	try {
		if (TextureList.empty()) {
			throw "Brak tekstur";
		}
		TextureList.at(0)->render(xPos, yPos);
	}
	catch (const char* c) {
		SDL_Log(c);
	}
}
void ViewBlock::CreateFillRectangle(float w, float h, SDL_Color c, float xposrender, float yposrender) {
	LTexture* texture = new LTexture(window->renderer);
	sizeWidth = w;
	sizeHeight = h;
	xPos = xposrender;
	yPos = yposrender;
	texture->CreateTexture(sizeWidth, sizeHeight);
	texture->ClearTexture(); // nadanie przezroczystosci i wyczyszczenie tekstury.
	texture->CreateFillRectangleToTexture(sizeWidth, sizeHeight, c, 0, 0);
	TextureList.push_back(texture);
}

void ViewBlock::handleEvent(SDL_Event& ev){

}
ViewBlock::~ViewBlock()
{
	/*
	for (auto& obj : TextureList) {
		obj->destroy();
		delete obj;
	}
	*/
}
