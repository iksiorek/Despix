#pragma once
#include <iostream>
#include <string>

#include "GameWindow.h"
#include "Objects/ObjectRender.h"

#include "ContainerEntry.h"
#include "Objects/Button.h" // na pozniej
#include "Objects/TextInputField.h"
#include "Diagram/FunctionDraw.h"
#include "Objects/ViewBlock.h"
GameWindow::GameWindow(int w, int h, std::string name) {
	{
		WindowObject.width = w;
		WindowObject.height = h;
		WindowObject.namewindow = name;

	}
}

bool GameWindow::CheckArea(float w,float h,float xpos,float ypos, float xmouse,float ymouse){
	const SDL_FPoint p = { xmouse,ymouse };
	if(p.x >=xpos && p.x <=(xpos+w) && p.y >= ypos && p.y <=(ypos+h) ){
		return true;
	}else{
		return false;
	}
}

float GameWindow::GetMouseX() const{

	return maus.xposition;
}

float GameWindow::GetMouseY() const{

	return maus.yposition;
}

bool GameWindow::CheckClickedArea(float w,float h,float xpos,float ypos,int buttontype){
	const SDL_FPoint p = { maus.clicked_x,maus.clicked_y };
	if (maus.button == buttontype && maus.clicked == true && CheckArea(w,h,xpos,ypos,p.x,p.y)) {
		return true;
	}
	return false;
}


int GameWindow::InitWindow()
{
	if (!SDL_Init(SDL_INIT_VIDEO)) { // jesli jakims cudem cos by sie zjebalo
		SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
		return SDL_APP_FAILURE;
	}

	if (!SDL_CreateWindowAndRenderer(WindowObject.namewindow.c_str(), WindowObject.width, WindowObject.height, SDL_WINDOW_RESIZABLE, &window, &renderer)) {
		SDL_Log("Couldn't create window/renderer: %s", SDL_GetError());
		return SDL_APP_FAILURE;
	}

	return SDL_APP_CONTINUE;
}
int GameWindow::InitLogicWindowSize() {
	{
		if (!SDL_SetRenderLogicalPresentation(renderer, WindowObject.logicwidth, WindowObject.logicheight, SDL_LOGICAL_PRESENTATION_STRETCH)) {
			SDL_Log("Logical presentation error: %s", SDL_GetError());
			SDL_Log("LogicWidth/height: %d %d", WindowObject.logicwidth, WindowObject.logicheight);
			return SDL_APP_FAILURE;
		}
		else {
			return SDL_APP_CONTINUE;
		}
	}
}
GameWindow::~GameWindow() {
	for (auto& obj : warstwa0) {
		delete obj;  // ale pamiec lubi wolmo spierdalac.
	}
	TTF_Quit();
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();

}
void GameWindow::renderWindow() {
	// wyczyszczenie tla koloru
	SDL_SetRenderDrawColor(renderer, WindowObject.backgroundColor.r, WindowObject.backgroundColor.g, WindowObject.backgroundColor.b, 255); // ustawienie kolorku tla
	SDL_RenderClear(renderer);
	SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
	for (auto& obj : warstwa0) {
		obj->rysuj();  
	}
	for (auto& obj : warstwa1) {
		obj->rysuj();   
	}
	for (auto& obj : warstwa2) {
		obj->rysuj();   
	}
	SDL_RenderPresent(renderer); //renderowanie klatki
}

void GameWindow::eventLoop() {
	SDL_Event event;
	while (SDL_PollEvent(&event)) {
		if (event.type == SDL_EVENT_QUIT) dziala = false;
		if (event.type == SDL_EVENT_WINDOW_RESIZED) {
			WindowObject.width = event.window.data1;
			WindowObject.height = event.window.data2;
		}
		else
			if (event.type == SDL_EVENT_MOUSE_MOTION) {
				SDL_RenderCoordinatesFromWindow(renderer, event.button.x, event.button.y, &logicX, &logicY);
				SDL_RenderCoordinatesFromWindow(renderer, event.button.x, event.button.y, &maus.xposition, &maus.yposition);
			}
		else
			if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
				MouseClicked = 1;
				maus.clicked = true;
				maus.clicked_x = maus.xposition;
				maus.clicked_y = maus.yposition;
				maus.button = event.button.button;
				/*
				bool hitAnyInputField = false;
				for (auto* obj : warstwa2) {
					// Sprawdzamy czy klikniêto w pole tekstowe w tym kontenerze
					if (CheckArea(obj->GetWidth(),obj->GetHeight(),obj->GetXPos(),obj->GetYPos(),GetMouseX(),GetMouseY()) {

						// Jeœli to inne pole ni¿ poprzednio, po prostu zmieniamy focus wewnêtrznie
						// NIE wo³amy StopTextInput, bo i tak zaraz bêdziemy pisaæ
						this->SetActiveField(entry->InputFunction);

						hitAnyInputField = true;
						SDL_StartTextInput(this->window); // Upewniamy siê, ¿e dzia³a
						break;
					}
				}

				// TYLKO jeœli NIE trafiliœmy w ¿adne pole, gasimy klawiaturê
				if (!hitAnyInputField) {
					this->ClearFocus();
					SDL_StopTextInput(this->window);
					SDL_Log("Klikniêto w t³o - zamykam wpisywanie");
				}
				*/
			}
		else
			if (event.type == SDL_EVENT_MOUSE_BUTTON_UP) {
				MouseClicked = 0;
				maus.clicked = false;
				maus.button = event.button.button;
			}




		for (auto& obj : warstwa0) {
			obj->handleEvent(event);
		}
		for (auto& obj : warstwa1) {
			obj->handleEvent(event);
		}
		for (auto& obj : warstwa2) {
			obj->handleEvent(event);
		}
	}
}

void GameWindow::update() {
	for (auto& cb : updateVoid) {
		cb();
	}
	for (auto& entry : ContainterList) {
			//SDL_Log("Sprawdzam bloczek, tekst: %s\n", entry->InputFunction->GetText().c_str());
			entry->graf->SetStringFunction(entry->InputFunction->GetText());
			entry->graf->SetColor(atoi(entry->RGBcolors[0]->GetText().c_str()),atoi(entry->RGBcolors[1]->GetText().c_str()),atoi(entry->RGBcolors[2]->GetText().c_str()));
			if(entry->graf->GetState()){
				entry->ColorFunctionBlock->addFillRectangle(entry->ColorFunctionBlock->GetWidth() - 2 * entry->GetBorder(), entry->ColorFunctionBlock->GetHeight() - 2 * entry->GetBorder(), entry->GetBorder(), entry->GetBorder(), entry->graf->GetColor());
			}
		}

}

void GameWindow::Run() {
	uint64_t prevTicks = SDL_GetTicks();

	while (dziala) {
		uint64_t currentTicks = SDL_GetTicks();
		deltaTime = (currentTicks - prevTicks) / 1000.0f;
		prevTicks = currentTicks;
		update();
		eventLoop();
		renderWindow();
	}
}
