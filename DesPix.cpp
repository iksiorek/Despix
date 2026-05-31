// DesPix.cpp: definiuje punkt wejścia dla aplikacji.
//
// TO DO: 1.dodac Viewport do funkcji zeby skalowalo autmatynzie glowna petla na szyi jak hudini do osbuli jesli w obrebie funkcji + scroll do skalowania(PRIORYTET)
// 2. Dodac mozliwosc skalowania tylko jednej osi (OPCJONALNE)
// 3. Dodac jeden blok do automatycznego tworzenia kolejnego bloku funkcja edycja koloru itp kolejna lista .(czesciowo zreobione)
// 4. Dodac dynamiczne tworzenie ilosci zmiennych do edycji prócz "x" (PRIORYTET)
// 5. SPrzeżyć funkcje z z polem specjalnym do tego TextInput (PRIORYTET)(Zrobione)
// 6. Poprawic wyswietlanie tekstu w TextInput 
// EDIT chyba wiekszosc powyzej zrobione nie wiem

#include "DesPix.h"

void TestVoid() {
	SDL_Log("Wcisnieto przycisk i wywolano funkcje void !");
}

void DodajBlok() {

}


int main(int argc, char* argv[])
{
	
	GameWindow* gw = new GameWindow(1280,720,"Despix");
	gw->InitWindow();
	gw->SetLogicWindowSize(1280, 720);
	gw->InitLogicWindowSize();
	gw->SetBackgroundColor(SDL_Color(125, 125, 125));
	gw->SetLogicAspectRatio(16, 9, 16, 9);
	gw->SetWidthHeight(gw->GetLogicWidth(), gw->GetLogicHeight()/2);
	auto DodajBlok = [gw]() {
		gw->AddContainerEntry();
		};
	auto UsunBlok = [gw]() {
		gw->DeleteContainerEntry();
	};
	new Grid(*gw);
	new axis(*gw);

	ViewBlock* BackgroundContainerColor = new ViewBlock(*gw);
	BackgroundContainerColor->CreateFillRectangle(gw->GetLogicWidth(), gw->GetLogicHeight() / 2, SDL_Color(0,0,0,255), 0, gw->GetLogicHeight() / 2);
	BackgroundContainerColor->addFillRectangle(gw->GetLogicWidth(), gw->GetLogicHeight() / 2 - 5, 0, 5, SDL_Color(84, 82, 69, 255));

	new Button(*gw,85, 40, gw->GetLogicWidth() - 200, gw->GetLogicHeight() / 2 + 10, SDL_Color{ 225,225,225,255 }, SDL_Color{ 0,0,0,255 }, 4, "DODAJ", DodajBlok);
	new Button(*gw,85, 40, gw->GetLogicWidth() - 100, gw->GetLogicHeight() / 2 + 10, SDL_Color{ 225,225,225,255 }, SDL_Color{ 0,0,0,255 }, 4, "USUN", UsunBlok);

	TextInputField* pole = new TextInputField(*gw, 50, 50, gw->GetLogicWidth() - 400, gw->GetLogicHeight() / 2 + 10, SDL_Color(255, 255, 255, 255), SDL_Color(0, 0, 0, 255), 5);
	pole->SetObjectName("PixelSize");
	pole->SetText(std::to_string(gw->GetPixelSize()));
	
	ViewBlock* textInputField = new ViewBlock(*gw);
	textInputField->CreateText("PixelSize:", 20, gw->GetLogicWidth() - 520, gw->GetLogicHeight() / 2 + 20, SDL_Color(255, 255, 255, 0));
	textInputField = new ViewBlock(*gw);
	textInputField->CreateText("Px.", 20, gw->GetLogicWidth() - 340, gw->GetLogicHeight() / 2 + 20, SDL_Color(255, 255, 255, 0));

	new Button(*gw, 120, 40, gw->GetLogicWidth() - 1260, gw->GetLogicHeight() / 2 + 10, SDL_Color{ 225,225,225,255 }, SDL_Color{ 0,0,0,255 }, 4, "WCZYTAJ", nullptr);
	new Button(*gw, 120, 40, gw->GetLogicWidth() - 1120, gw->GetLogicHeight() / 2 + 10, SDL_Color{ 225,225,225,255 }, SDL_Color{ 0,0,0,255 }, 4, "ZAPISZ", nullptr);
	BackgroundContainerColor->addFillRectangle(gw->GetLogicWidth(), 5, 0, 65, SDL_Color(0, 0, 0, 255));
	BackgroundContainerColor->addFillRectangle(gw->GetLogicWidth(), 5, 0, 105, SDL_Color(0, 0, 0, 255));

	textInputField = new ViewBlock(*gw);
	textInputField->CreateText("PODGLAD:", 20, gw->GetLogicWidth() - 1230, gw->GetLogicHeight() / 2 + 75, SDL_Color(255, 255, 255, 0));
	textInputField = new ViewBlock(*gw);
	textInputField->CreateText("KOLORY:", 20, gw->GetLogicWidth() - 1000, gw->GetLogicHeight() / 2 + 75, SDL_Color(255, 255, 255, 0));
	textInputField = new ViewBlock(*gw);
	textInputField->CreateText("ZMIENNE:", 20, gw->GetLogicWidth() - 720, gw->GetLogicHeight() / 2 + 75, SDL_Color(255, 255, 255, 0));
	textInputField = new ViewBlock(*gw);
	textInputField->CreateText("FUNKCJA:", 20, gw->GetLogicWidth() - 390, gw->GetLogicHeight() / 2 + 75, SDL_Color(255, 255, 255, 0));

	new ContainerEntry(*gw);

	gw->Run();
	delete gw;
	return 0;
}
