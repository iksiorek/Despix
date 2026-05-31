#pragma once	
#include <iostream>
#include <string>
#include <vector>
#include <functional>
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_ttf/SDL_ttf.h>

#include "../GameWindow.h"
//#include "../LTexture.h"
#include "Button.h"



void Button::rysuj() {
	//SDL_Log("rysuj wywolane! TextureList size: %d", (int)TextureList.size());
	//SDL_Log("xPos: %f yPos: %f", xPos, yPos);
	//SDL_Log("isLoaded: %d", TextureList.at(TargetTexture).isLoaded());
	TextureList.at(TargetTexture)->render(xPos, yPos);
	//SDL_Log("Tekstura Rysowana.");
}

void Button::handleEvent(SDL_Event& ev) {
	const SDL_FPoint p = { window->logicX,window->logicY };
	SDL_FRect button{ .x = xPos,.y = yPos,.h = sizeHeight };
	button.w = sizeWidth; //
	
	if (window->CheckClickedArea(sizeWidth,sizeHeight,xPos,yPos,1)) {
		TargetTexture = 1;

		if (callback && used == 1) {
			callback();
			used = 0;
		}
		SDL_Log("Wcisnieto przycisk myszy !!!!");
	}
	else {
		TargetTexture = 0;
		used = 1;
	}
}

Button::Button(GameWindow& win, float w, float h, float xpos, float ypos, SDL_Color buttonColor, SDL_Color borderColor, int borderWidth, const char* text, std::function<void()> cfun) : ObjectRender(win,2) {
	callback = cfun;
	LTexture* texture = new LTexture(window->renderer);
	//LTexture Clicked(window->renderer);
	xPos = xpos;
	yPos = ypos;
	sizeWidth = w;
	sizeHeight = h;
	texture->CreateTexture(sizeWidth, sizeHeight);
	//SDL_Log("Tekstura stworzona: %d x %d", (int)sizeWidth, (int)sizeHeight);
	texture->CreateFillRectangleToTexture(sizeWidth, sizeHeight, borderColor, 0, 0);
	//SDL_Log("Border narysowany");
	texture->CreateFillRectangleToTexture(sizeWidth - (borderWidth * 2), sizeHeight - (borderWidth * 2), buttonColor, 0 + borderWidth, 0 + borderWidth);
	texture->SetTexttoTexture(text, 40, 0);
	//SDL_Log("Fill narysowany");
	//SDL_Log("isLoaded: %d", Idle.isLoaded());
	TextureList.push_back(texture); // sluzy do referencyjnego kopiowania czyli przenoszenia :) warto wiedzie�� nawet o tym nie iwedizalem ze musi miec wlasny kostruktor przenoszacy :) ja nawet kopiuijacego nie mialem xD
	//SDL_Log("TextureList size: %d", (int)TextureList.size());
	texture = nullptr;
	texture = new LTexture(window->renderer);
	texture->CreateTexture(sizeWidth, sizeHeight);
	texture->CreateFillRectangleToTexture(sizeWidth, sizeHeight, borderColor, 0, 0);
	SDL_Color ciemnuch = { buttonColor.r >> 1,buttonColor.g >> 1,buttonColor.b >> 1 };
	texture->CreateFillRectangleToTexture(sizeWidth - (borderWidth * 2), sizeHeight - (borderWidth * 2), ciemnuch, 0 + borderWidth, 0 + borderWidth);
	texture->SetTexttoTexture(text, 40, 0);
	TextureList.push_back(texture);
}

Button::~Button() {
/*
for (auto& obj : TextureList) {
	obj->destroy();
	//delete obj;
}
*/
}