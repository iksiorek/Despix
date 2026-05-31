#pragma once
#include "../GameWindow.h"
#include "../FunCpption.h"
#include <cmath>
#include "FunctionDraw.h"

FunctionDraw::FunctionDraw(GameWindow& w) : DiagramTemplate(w,1)
{
	sizeWidth = window->GetViewPortWidth();
	sizeHeight = window->GetViewPortHeight();
	PixelSize = window->GetPixelSize();
	scaleDiagram = window->GetXscale(); // kiedys dodac skalowanie po osi Y
	xPos = 0;
	yPos = 0;
	renderposX = sizeWidth / 2 - PixelSize / 2 + window->GetPanX();
	renderposY = sizeHeight / 2 - PixelSize / 2 + window->GetPanY();
	LTexture* texture = new LTexture(window->renderer);
	texture->CreateTexture(sizeWidth, sizeHeight);
	texture->ClearTexture();
	TextureList.push_back(texture);
}
void FunctionDraw::SetStringFunction(std::string st) {
	if (this->FunctionString != st) {
		this->FunctionString = st;
		this->changed = true; 
		SDL_Log("ZmieniaczTekstu");
	}
}

void FunctionDraw::rysuj() {
	//FunctionString = "x^2";
	/*
	if (FunctionString != OldFunctionString ) { // dodac przy inseterach
		changed = true;
	} // chyba na to mialem kiedys inny pomysl ? wtf ?
	*/
	PixelSize = window->GetPixelSize();
	scaleDiagram = window->GetXscale();

	if ((changed && FunctionString != " " && !(FunctionString.empty())) || PixelSize != oldPixelSize || scaleDiagram != oldScale || CheckPanChange(window)) {
		oldPixelSize = PixelSize;
		oldScale = scaleDiagram;
		renderposX = sizeWidth / 2 - PixelSize / 2 + window->GetPanX();
		renderposY = sizeHeight / 2 - PixelSize / 2 + window->GetPanY();
		SDL_Log("ZMIENIONO Klatke lub skale FUNCTIODRAW");
		TextureList.at(0)->ClearTexture();
		if (FunctionTypePointer != nullptr) {
			delete FunctionTypePointer;
			FunctionTypePointer = nullptr;
		}
		SDL_Log("Zmieniono tekst funkcji");
		// dodac przetwarzanie freaky niepoprawnych wartosci. prawie dziala ale wciaz niepoprawnie trzeba bedzie sprawdzac po porstu funkcje oblicz rpn
		FunctionTypePointer = new FunCpption(FunctionString, ParamList); // tu sie wywala. problem z obslug� dzikich znakow jak "@" czy "!"
		std::vector<float> pointsX;
		std::vector<float> pointsY;
		
		// Liczenie surowych wartosci i wrzucanie do tablic.
		for (int i = -((sizeWidth / PixelSize) / 2); i < ((sizeWidth / PixelSize) / 2); i++) {
			ParamList["x"] = static_cast<double>(i) / static_cast<double>(scaleDiagram);
			float yValue = FunctionTypePointer->obliczRPN();
			float drawX = renderposX + (i * PixelSize);
			float drawY = renderposY - (round(yValue * scaleDiagram) * PixelSize);

			if (drawY >= 0 && drawY < sizeHeight) {
				pointsX.push_back(drawX);
				pointsY.push_back(drawY);
			}
		}

		// Rysowanie pierw wypelnieni potem w osobnej petli "punkty" z rzeczywistymi (zaokraglonymi)wartosciami.
		for (int i = 0; i < pointsX.size(); i++) {
			if (i > 0) {
				float diff = abs(pointsY[i] - pointsY[i - 1]);
				if (diff > PixelSize) {
					float minY = min(pointsY[i], pointsY[i - 1]);
					float maxY = max(pointsY[i], pointsY[i - 1]);
					float fillX = (pointsY[i] < pointsY[i - 1]) ? pointsX[i] : pointsX[i - 1]; // warunek na wartosci od srodka osi.
					for (float fillY = minY; fillY <= maxY; fillY += PixelSize) {
						TextureList.at(0)->CreateFillRectangleToTexture(PixelSize, PixelSize, SDL_Color(Kolorek.r>>1,Kolorek.g>>1,Kolorek.b>>1), fillX, fillY);
					}
				}
			}
		}
		// petla pelnych puntktow.
		for (int i = 0; i < pointsX.size(); i++) {
			TextureList.at(0)->CreateFillRectangleToTexture(PixelSize, PixelSize, Kolorek, pointsX[i], pointsY[i]);
		}
		changed = false;
		OldFunctionString = FunctionString;
	}
	if (FunctionString != " " && !(FunctionString.empty())) {
		TextureList.at(0)->render(xPos, yPos);
	}
}

std::unordered_map<std::string, double>&  FunctionDraw::GetFunctionVariablesList() {

	return ParamList;
}


void FunctionDraw::ClearUnusedParams(std::vector<std::string> activeVars) {
	// Przechodzimy przez całą mapę parametrów (naszą spiżarnię)
	for (auto it = ParamList.begin(); it != ParamList.end(); ) {

		std::string nazwaZmiennej = it->first; // np. "a"
		bool czyZnaleziono = false;

		// Szukamy tej zmiennej w liście aktywnych (zwykły for po wektorze)
		for (const std::string& active : activeVars) {
			if (active == nazwaZmiennej) {
				czyZnaleziono = true;
				break;
			}
		}

		// Jeśli zmiennej nie ma w nowym wzorze funkcji -> usuwamy z mapy
		if (!czyZnaleziono) {
			it = ParamList.erase(it);
		}
		else {
			++it; // Przechodzimy do kolejnego elementu mapy
		}
	}
}


// Okej zwraca aktywna tablice zmiennych stworzona w funkcji 
std::vector<std::string> FunctionDraw::GetActiveVariablesFromParser() {
	// KLUCZOWE ZABEZPIECZENIE
	if (FunctionTypePointer == nullptr) {
		// Jeśli parsera nie ma, spróbuj go stworzyć na szybko, żeby nie wywalić programu
		if (!FunctionString.empty() && FunctionString != " ") {
			FunctionTypePointer = new FunCpption(FunctionString, ParamList);
			return FunctionTypePointer->GetFoundVariables();
		}
		return {};
	}
	return FunctionTypePointer->GetFoundVariables();
}

void FunctionDraw::UpdateParameter(std::string name, double value) {
	if (name == "" || name == " ") return; // Ignoruj śmieci
	SDL_Log("Z moimi ludzmi spotkamy sie na Parametrze");
	this->ParamList[name] = value;
	this->changed = true;
}

FunctionDraw::~FunctionDraw()
{
	delete FunctionTypePointer;
	/*
	for (auto& obj : TextureList) {
		obj->destroy();
		delete obj;
	}
	*/
}