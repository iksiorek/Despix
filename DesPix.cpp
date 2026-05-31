// DesPix.cpp: definiuje punkt wejścia dla aplikacji.
//
// TO DO: 1.dodac Viewport do funkcji zeby skalowalo autmatynzie glowna petla na szyi jak hudini do osbuli jesli w obrebie funkcji + scroll do skalowania(PRIORYTET)
// 2. Dodac mozliwosc skalowania tylko jednej osi (OPCJONALNE)
// 3. Dodac jeden blok do automatycznego tworzenia kolejnego bloku funkcja edycja koloru itp kolejna lista japidi.(czesciowo zreobione)
// 4. Dodac dynamiczne tworzenie ilosci zmiennych do edycji prócz "x" (PRIORYTET)
// 5. SPrzeżyć funkcje z z polem specjalnym do tego TextInput (PRIORYTET)(Zrobione)
// 6. Poprawic wyswietlanie tekstu w TextInput 
#include "DesPix.h"

void TestVoid() {
	SDL_Log("Wcisnieto przycisk i wywolano funkcje void !");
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

	new Button(*gw, 300, 100, 100, 100, SDL_Color{ 255,0,0,255 }, SDL_Color{ 0,0,0,255 }, 8, "DODAJ", DodajBlok);
	new Button(*gw, 200, 80, 500, 100, SDL_Color{ 255,0,0,255 }, SDL_Color{ 0,0,0,255 }, 8, "USUN", UsunBlok);
	TextInputField* pole = new TextInputField(*gw,300,80,50,50,SDL_Color(255,255,255,255),SDL_Color(0,0,0,255),5);
	pole->SetObjectName("PixelSize");
	pole->SetText(std::to_string(gw->GetPixelSize()));
	new Grid(*gw);
	new axis(*gw);
	//ContainerEntry* test = new ContainerEntry(gw);
	//new ContainerEntry(gw);
	new ContainerEntry(*gw);
	//new ContainerEntry(*gw);

	gw->Run();
	delete gw;
	return 0;
}
