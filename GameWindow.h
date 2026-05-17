#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_ttf/SDL_ttf.h>
#include "LTexture.h"
class ObjectRender;


class GameWindow {
private:
	bool dziala = true;
	std::vector<ObjectRender*> listaobiektow;
	std::vector<void(*)()> updateVoid;
	//std::vector<FunctionEntry> FunctionList;
	struct Window {
		int logicwidth = 0;
		int logicheight = 0;
		int width = 0;
		int height = 0;
		std::string namewindow = " ";
		SDL_Color backgroundColor = { 0,0,0 };
	};
	Window WindowObject;


	void renderWindow();
	void eventLoop();
protected:
	struct ViewPort
	{
		float skalaX = 4.0f;
		float skalaY = 1.0f;
		int Pixelsize = 10;
	}ViewScale;
public:
	float logicY = 0;
	float logicX = 0;
	float deltaTime = 0;
	int MouseClicked = 0;
	SDL_Renderer* renderer = nullptr;
	SDL_Window* window = nullptr;
	GameWindow() = delete;
	GameWindow(int w, int h, std::string name);
	void SetBackgroundColor(SDL_Color c) {
		WindowObject.backgroundColor = c;
	}
	void AddFunction(void fun()) {
		updateVoid.push_back(fun);
	}
	/*
	void AddEntryBlock(TextInputField* pole, FunctionDraw* wykres) {
		FunctionList.push_back({ pole, wykres });
	}
	*/
	void update();
	int InitWindow();
	void SetLogicWindowSize(int w, int h) {
		WindowObject.logicheight = h;
		WindowObject.logicwidth = w;
	}
	int InitLogicWindowSize();
	void SetLogicAspectRatio(float lowAspect1, float lowAspect2, float maxAspect1, float maxAspect2) {
		SDL_SetWindowAspectRatio(window, lowAspect1 / lowAspect2, maxAspect1 / maxAspect2);
	}
	std::string GetNameWindow() {
		return WindowObject.namewindow;
	}
	int GetLogicWidth() { return WindowObject.logicwidth; }
	int GetLogicHeight() { return WindowObject.logicheight; }
	float GetXscale() { return ViewScale.skalaX; }
	float GetYscale() { return ViewScale.skalaY; }
	int GetPixelSize() { return ViewScale.Pixelsize; }
	void SetXscale(float x) { // kiedys zabezpieczyc przed "wartosciami ujemnymi"
		ViewScale.skalaX = x;
	}
	void SetYscale(float y) {
		ViewScale.skalaY = y;
	}
	void SetPixelSize(int px) {
		ViewScale.Pixelsize = px;
	}
	void AddtoList(ObjectRender* obiekt) {
		listaobiektow.push_back(obiekt);
	}
	void Run();
	virtual ~GameWindow();
};