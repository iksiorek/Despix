#include <iostream>
#include <string>
#include <algorithm>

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

void GameWindow::RemoveFromList(ObjectRender* obiekt) {
	//lambda.
	auto removeFromVector = [&](std::vector<ObjectRender*>& v) {
		v.erase(std::remove(v.begin(), v.end(), obiekt), v.end());
	};
	removeFromVector(warstwa0);
	removeFromVector(warstwa1);
	removeFromVector(warstwa2);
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
	TTF_Init();
	//SDL_SetRenderVSync(renderer, true);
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

void GameWindow::RemoveContainerEntry(ContainerEntry* entry) {
	auto& v = ContainterList;
	v.erase(std::remove(v.begin(), v.end(), entry), v.end());
}

void GameWindow::RemoveContainerContents(ContainerEntry* entry) {
	auto removeFrom = [](std::vector<ObjectRender*>& v, ObjectRender* obj) {
		v.erase(std::remove(v.begin(), v.end(), obj), v.end());
		};
	removeFrom(warstwa1, entry->graf);
	removeFrom(warstwa2, entry->tlo);
	removeFrom(warstwa2, entry->InputFunction);
	removeFrom(warstwa2, entry->ColorFunctionBlock);
	for (auto* v : entry->variableInputs)     removeFrom(warstwa2, v);
	for (auto* v : entry->TextBlockVariables)  removeFrom(warstwa2, v);
	for (auto* v : entry->RGBcolors)          removeFrom(warstwa2, v);
	removeFrom(warstwa2, entry);  // sam container
	RemoveContainerEntry(entry);  // z ContainterList
}
void GameWindow::AddContainerEntry() {
	if (ContainterList.size() < 5) {
		new ContainerEntry(*this);
	}
}
void GameWindow::DeleteContainerEntry() {
	if (!ContainterList.empty() && ContainterList.size() > 1) {
		delete ContainterList.back();
	}
}

GameWindow::~GameWindow() {
	auto kopia0 = warstwa0;
	auto kopia1 = warstwa1;
	auto kopia2 = warstwa2;
	warstwa0.clear();
	warstwa1.clear();
	warstwa2.clear();
	ContainterList.clear();

	// Pass 1: zbierz owned wskaźniki — czytamy isOwned na ŻYWYCH obiektach
	std::vector<ObjectRender*> skipOwned;
	for (auto* obj : kopia0) if (obj->IsOwned()) skipOwned.push_back(obj);
	for (auto* obj : kopia1) if (obj->IsOwned()) skipOwned.push_back(obj);
	for (auto* obj : kopia2) if (obj->IsOwned()) skipOwned.push_back(obj);
	// Pass 2: usuń tylko spoza ownedSet (porównanie VALUE wskaźnika, bez dereferencji)

	for (auto* obj : kopia0) {
		if (std::find(skipOwned.begin(), skipOwned.end(), obj) == skipOwned.end()) delete obj;
	}
	for (auto* obj : kopia1) {
		if (std::find(skipOwned.begin(), skipOwned.end(), obj) == skipOwned.end()) delete obj;
	}
	for (auto* obj : kopia2) {
		if (std::find(skipOwned.begin(), skipOwned.end(), obj) == skipOwned.end()) delete obj;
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
				if (ViewScale.dragging) {
					ViewScale.panX += event.motion.xrel;
					ViewScale.panY += event.motion.yrel;
				}
			}
		else
			if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
				MouseClicked = 1;
				maus.clicked = true;
				maus.clicked_x = maus.xposition;
				maus.clicked_y = maus.yposition;
				maus.button = event.button.button;
				if (event.button.button == 1) {
					if (CheckArea(ViewScale.width, ViewScale.height, 0, 0, maus.xposition, maus.yposition)) {
						ViewScale.dragging = true;
					}
				}
			}
		else
			if (event.type == SDL_EVENT_MOUSE_BUTTON_UP) {
				MouseClicked = 0;
				maus.clicked = false;
				ViewScale.dragging = false;
				maus.button = event.button.button;
			}
		else
				if (event.type == SDL_EVENT_MOUSE_WHEEL) {
					if (CheckArea(ViewScale.width, ViewScale.height, 0, 0, maus.xposition, maus.yposition)) {
						//ViewScale.skalaX += event.wheel.y * 1;
						ViewScale.skalaX *= (1.0f + event.wheel.y * 0.1f);
						ViewScale.skalaX = std::clamp(ViewScale.skalaX + event.wheel.y, 1.0f, 50.0f);
					}
			}
		for (int i = 0; i < warstwa0.size(); i++) warstwa0.at(i)->handleEvent(event);
		for (int i = 0; i < warstwa1.size(); i++) warstwa1.at(i)->handleEvent(event);
		for (int i = 0; i < warstwa2.size(); i++) warstwa2.at(i)->handleEvent(event);
	}
}

void GameWindow::update() {
	for (auto& cb : updateVoid) {
		cb();
	}

	for (auto& entry : ContainterList) {
		entry->graf->SetStringFunction(entry->InputFunction->GetText());
		// 2. Pobranie zmiennych z parsera
		std::vector<std::string> wykryteZmienne = entry->graf->GetActiveVariablesFromParser();
		entry->graf->ClearUnusedParams(wykryteZmienne);
		auto& mapaParametrow = entry->graf->GetFunctionVariablesList();

		// 3. AKTUALIZACJA I USUWANIE (Najpierw czy�cimy to co jest)
		for (auto it = entry->variableInputs.begin(); it != entry->variableInputs.end(); ) {
			std::string nazwaZmiennej = (*it)->getAssignedVariable();

			if (mapaParametrow.find(nazwaZmiennej) != mapaParametrow.end()) {
				std::string tekst = (*it)->GetText();
				if (!tekst.empty() && tekst != "-" && tekst != ".") {
					double nowaWartosc = atof(tekst.c_str());
					// 2. Pobierz aktualną wartość z mapy (jeśli istnieje)
					double staraWartosc = entry->graf->GetParameterValue(nazwaZmiennej);
					// 3. Aktualizuj tylko wtedy, gdy wartość jest inna!
					if (nowaWartosc != staraWartosc) {
    					entry->graf->UpdateParameter(nazwaZmiennej, nowaWartosc);
    					SDL_Log("Wykryto zmianę wartości, aktualizuję...");
					}
				}
				++it;
			}
			else {
				delete (*it);
				entry->SubTractOffset();
				it = entry->variableInputs.erase(it);
				delete (entry->TextBlockVariables.back());
				entry->TextBlockVariables.pop_back();
			}
		}
		for (auto const& [nazwa, wartosc] : mapaParametrow) {
			if (nazwa == "x") continue;

			if (!entry->czyPoleIstnieje(nazwa) && entry->variableInputs.size() <= 5) { // jako tako dziala
				entry->dodajDynamicznePole(nazwa, wartosc);
				entry->AddOffset();
				SDL_Log("Dodaje pole: ");
			}
		}


		entry->graf->SetColor(atoi(entry->RGBcolors[0]->GetText().c_str()),atoi(entry->RGBcolors[1]->GetText().c_str()),atoi(entry->RGBcolors[2]->GetText().c_str()));

		if (entry->graf->GetState()) {
			entry->ColorFunctionBlock->addFillRectangle(entry->ColorFunctionBlock->GetWidth() - 2 * entry->GetBorder(),entry->ColorFunctionBlock->GetHeight() - 2 * entry->GetBorder(),entry->GetBorder(), entry->GetBorder(), entry->graf->GetColor());
		}
	}

	for (auto& obj : warstwa2) {
		if (obj->GetObjectName() == "PixelSize") {
			TextInputField* field = dynamic_cast<TextInputField*>(obj); // zapomnialem o rzutowaniu gdzie ma sens
			if (field) {
				if (std::atoi(field->GetText().c_str()) != GetPixelSize() && std::atoi(field->GetText().c_str()) != 0) {
					SetPixelSize(std::atoi(field->GetText().c_str()));
				}
			}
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
		SDL_Delay(20);
	}
}
