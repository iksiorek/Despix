#pragma once
#include "../GameWindow.h"
#include "../FunCpption.h"
#include <cmath>
#include "FunctionDraw.h"

FunctionDraw::FunctionDraw(GameWindow& w) : DiagramTemplate(w,1)
{
	sizeWidth = window->GetLogicWidth();
	sizeHeight = window->GetLogicHeight();
	PixelSize = window->GetPixelSize();
	scaleDiagram = window->GetXscale(); // kiedys dodac skalowanie po osi Y
	xPos = 0;
	yPos = 0;
	renderposX = sizeWidth / 2 - PixelSize / 2;
	renderposY = sizeHeight / 2 - PixelSize / 2;
	LTexture* texture = new LTexture(window->renderer);
	texture->CreateTexture(sizeWidth, sizeHeight);
	texture->ClearTexture();
	TextureList.push_back(texture);
}
void FunctionDraw::SetStringFunction(std::string st) {
	FunctionString = st;
	changed = true;
}

void FunctionDraw::rysuj() {
	//FunctionString = "x^2";
	/*
	if (FunctionString != OldFunctionString ) { // dodac przy inseterach
		changed = true;
	} // chyba na to mialem kiedys inny pomysl ? wtf ?
	*/
	if (changed && FunctionString != " " && !(FunctionString.empty())) {
		TextureList.at(0)->ClearTexture();
		// dodac przetwarzanie freaky niepoprawnych wartosci. prawie dziala ale wciaz niepoprawnie trzeba bedzie sprawdzac po porstu funkcje oblicz rpn
		FunCpption funkcja(FunctionString); // tu sie wywala. problem z obslug� dzikich znakow jak "@" czy "!"
		std::vector<float> pointsX;
		std::vector<float> pointsY;
		
		// Liczenie surowych wartosci i wrzucanie do tablic.
		for (int i = -((sizeWidth / PixelSize) / 2); i < ((sizeWidth / PixelSize) / 2); i++) {
			funkcja.paramentry["x"] = static_cast<double>(i) / static_cast<double>(scaleDiagram);
			float yValue = funkcja.obliczRPN();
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
FunctionDraw::~FunctionDraw()
{
	/*
	for (auto& obj : TextureList) {
		obj->destroy();
		delete obj;
	}
	*/
}