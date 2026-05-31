#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_ttf/SDL_ttf.h>
#include "LTexture.h"

class ObjectRender;
class ContainerEntry;

class GameWindow {
private:
	bool dziala = true;
	std::vector<ContainerEntry*> ContainterList;
	std::vector<ObjectRender*> warstwa0;
	std::vector<ObjectRender*> warstwa1;
	std::vector<ObjectRender*> warstwa2; // moglem zrobic dynamiczna liste vector do vectorow ObjectRender ale to zbyt duzy overkill dla tego projektu :)
	std::vector<void(*)()> updateVoid;
	
	struct Window {
		int logicwidth = 0;
		int logicheight = 0;
		int width = 0;
		int height = 0;
		std::string namewindow = " ";
		SDL_Color backgroundColor = { 0,0,0 };
	};
	Window WindowObject;
	struct Mouse{
		float xposition = 0;
		float yposition = 0;
		float clicked_x = 0;
		float clicked_y = 0;
		int button = 0;
		bool clicked = 0;
	};
	Mouse maus;
	

	void renderWindow();
	void eventLoop();
protected:
	struct ViewPort
	{
		float skalaX = 4.0f;
		float skalaY = 1.0f;
		int Pixelsize = 10;
		float width = 0;
		float height = 0;
		float panX = 0;
		float panY = 0;
		bool dragging = false;
	}ViewScale;
public:
	int GetContainerListLength() const{
		return ContainterList.size();
	}
	float GetPanX() { return ViewScale.panX; }
	float GetPanY() { return ViewScale.panY; }
	float GetViewPortWidth() { return ViewScale.width; }
	float GetViewPortHeight() { return ViewScale.height; }
	float logicY = 0;
	float logicX = 0;
	float deltaTime = 0;
	int MouseClicked = 0;
	SDL_Renderer* renderer = nullptr;
	SDL_Window* window = nullptr;
	GameWindow() = delete;
	GameWindow(int w, int h, std::string name);
	float GetMouseX() const;
	float GetMouseY() const;
	void SetBackgroundColor(SDL_Color c) {
		WindowObject.backgroundColor = c;
	}
	void AddFunction(void fun()) {
		updateVoid.push_back(fun);
	}
	void AddContainerEntry(ContainerEntry* block) {

		ContainterList.push_back(block);
	}
	void SetWidthHeight(float w, float h){
		ViewScale.width = w;
		ViewScale.height = h;
	}
	bool CheckClickedArea(float w,float h,float xpos,float ypos,int buttontype);
	bool CheckArea(float w,float h,float xpos,float ypos,float xmouse,float ymouse);
	void RemoveFromList(ObjectRender* obiekt);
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
	// 3 warstwy 0- tlo 1- wykresy elementy majace byc przykryte(i tak overkill przy tym ze rozmiar maja miec mniejszy) 2 - wszystko inne przyciski itp
	void AddtoList(ObjectRender* obiekt, int warstwa = 0) {
		switch (warstwa)
		{
		case 0:
				warstwa0.push_back(obiekt);
			break;
		case 1:
				warstwa1.push_back(obiekt);
			break;
		case 2:
				warstwa2.push_back(obiekt);
			break;
		default:
			break;
		}
	}
	void AddContainerEntry();
	void DeleteContainerEntry();
	void RemoveContainerContents(ContainerEntry* entry);
	void RemoveContainerEntry(ContainerEntry* entry);
	void Run();
	virtual ~GameWindow();
};