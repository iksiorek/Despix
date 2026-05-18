// DesPix.cpp: definiuje punkt wejścia dla aplikacji.
//
// TO DO: 1.dodac Viewport do funkcji zeby skalowalo autmatynzie glowna petla na szyi jak hudini do osbuli jesli w obrebie funkcji + scroll do skalowania(PRIORYTET)
// 2. Dodac mozliwosc skalowania tylko jednej osi (OPCJONALNE)
// 3. Dodac jeden blok do automatycznego tworzenia kolejnego bloku funkcja edycja koloru itp kolejna lista japidi.
// 4. Dodac dynamiczne tworzenie ilosci zmiennych do edycji prócz "x" (PRIORYTET)
// 5. SPrzeżyć funkcje z z polem specjalnym do tego TextInput (PRIORYTET)
#include "DesPix.h"

/*
struct FunctionEntry {
	TextInputField* pole = nullptr;
	FunctionDraw* wykres = nullptr;
	std::unordered_map<std::string, TextInputField*> polaZmiennych;

	void aktualizujZmienne();
};
FunctionEntry::aktualizujZmienne() {
	{
		GameWindow* gw = pole->getWindow();  // lub wykres->getWindow()
		// pobierz zmienne z funkcji
		FunCpption f(pole->GetText());
		auto zmienne = f.paramentry;
		// stwórz pola dla nowych zmiennych
		float yOffset = 25;
		for (auto& [nazwa, wartosc] : zmienne) {
			if (nazwa == "x") continue;  // pomiń x – nie twórz pola!

			if (polaZmiennych.find(nazwa) == polaZmiennych.end()) {
				polaZmiennych[nazwa] = new TextInputField(*gw,50, 50,1000, 300, SDL_Color(255,255,255,255), SDL_Color(0,0,0,255), 10);
			}
		}

		// usuń pola dla usuniętych zmiennych
		for (auto it = polaZmiennych.begin(); it != polaZmiennych.end();) {
			if (zmienne.find(it->first) == zmienne.end()) {
				delete it->second;
				it = polaZmiennych.erase(it);
			}
			else {
				++it;
			}
		}
	}
}
*/

void TestVoid() {
	SDL_Log("Wcisnieto przycisk i wywolano funkcje void !");
}

//Diaboliczny plan >:)
// zrobic osobna funkcje na sprawdzanie listy ? Czy z bomby dodawac funkcje void z structa ?
struct FunctionEntry{
	int position = 0;
	GameWindow *gw = nullptr;
	ViewBlock *tlo = nullptr;
	FunctionDraw *funkcja = nullptr;
	TextInputField *polefunkcji = nullptr;

	float GetPosition();
	void CheckFunction();
};

void CheckListofFunctionEntry(){
	
}


int main(int argc, char* argv[])
{
	
	GameWindow gw(1280,720,"Despix");
	gw.InitWindow();
	gw.SetLogicWindowSize(1280, 720);
	gw.InitLogicWindowSize();
	gw.SetBackgroundColor(SDL_Color(125, 125, 125));
	gw.SetLogicAspectRatio(16, 9, 16, 9);
	//Grid grid(gw);
	//axis os(gw);
	//FunctionDraw *funkcja = new FunctionDraw(gw);
	std::vector<FunctionEntry> FunctionList;
	new Button(gw, 300, 100, 100, 100, SDL_Color{ 255,0,0,255 }, SDL_Color{ 0,0,0,255 }, 8, "TEKST", TestVoid);
	new TextInputField(gw,300,80,500,250,SDL_Color(255,255,255,255),SDL_Color(0,0,0,255),5);
	new Grid(gw);
	new axis(gw);
	new FunctionDraw(gw);
	
	//ViewBlock tekst(gw);
//	tekst.CreateText("Deys", 20, 250, 250, SDL_Color(128, 0, 128, 255));
	//gw.AddEntryBlock(TextInput, funkcja);
	gw.Run();
	return 0;
}
