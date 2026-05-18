#pragma once
//nienawidze cpp co za czlowiek wyprodukowa� ten sposob includowania to powinno byc dawno zniszczone a nie dopiero w wersji cpp20
#include <vector>
#include <SDL3/SDL.h>
#include "../LTexture.h"
class GameWindow;

class ObjectRender {
protected:
	std::vector<LTexture*> TextureList;
	GameWindow* window = nullptr;
	float xPos = 0;
	float yPos = 0;
	float sizeWidth = 0;
	float sizeHeight = 0;
	int TargetTexture = 0;
public:
	virtual void rysuj() = 0;
	virtual void handleEvent(SDL_Event& ev) = 0;
	virtual ~ObjectRender();
	ObjectRender() :window(nullptr) {

	};
	GameWindow* getWindow() { return window; }
	ObjectRender(GameWindow& w,int warstwa);

};