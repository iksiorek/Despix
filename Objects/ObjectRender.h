#pragma once
//nienawidze cpp co za czlowiek wyprodukowa� ten sposob includowania to powinno byc dawno zniszczone a nie dopiero w wersji cpp20
#include <vector>
#include <SDL3/SDL.h>
#include "../LTexture.h"
#include <string>
class GameWindow;

class ObjectRender {
private:
	std::string ObjectName = " ";
protected:
	std::vector<LTexture*> TextureList;
	GameWindow* window = nullptr;
	float xPos = 0;
	float yPos = 0;
	float sizeWidth = 0;
	float sizeHeight = 0;
	int TargetTexture = 0;
public:
	bool isOwned = false;
	void SetObjectName(std::string Name) {
		ObjectName = Name;
	}
	bool IsOwned() const {
		return isOwned;
	}
	std::string GetObjectName() const{
		return ObjectName;
	}
	float GetWidth() {
		return sizeWidth;
	}
	float GetHeight() {
		return sizeHeight;
	}
	float GetXPos(){
		return xPos;
	}
	float GetYPos() {
		return yPos;
	}
	virtual void rysuj() = 0;
	virtual void handleEvent(SDL_Event& ev) = 0;
	virtual ~ObjectRender();
	virtual bool wantsKeyboard() { return false; }
	ObjectRender() :window(nullptr) {

	};

	GameWindow* getWindow() { return window; }
	ObjectRender(GameWindow& w,int warstwa);

};
