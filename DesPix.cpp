// DesPix.cpp: definiuje punkt wejścia dla aplikacji.
//

#include "DesPix.h"
using namespace std;

struct SDL_manager {

	SDL_Renderer* renderer = nullptr;
	SDL_Window* window = nullptr;
	int height = 0, width = 0, logicwidth = 0, logicheight = 0;
	//AI GePeTe
	std::unordered_map<std::string, LTexture*> ListaTxT;

	// Funkcja pomocnicza do dodawania i ładowania
	bool addTexture(std::string name, std::string path) {
		LTexture* newTex = new LTexture(renderer);
		if (newTex->loadFromFile(path)) {
			ListaTxT[name] = newTex;
			return true;
		}
		delete newTex;
		return false;
	}

	// Twoja pętla kasująca
	void clearTextures() {
		for (auto& pair : ListaTxT) {
			if (pair.second != nullptr) {
				pair.second->destroy(); 
				delete pair.second;     
			}
		}
		ListaTxT.clear();
		SDL_Log("Texture cleared.");
	}



};

bool InitProgram(SDL_manager& manager) {
	manager.logicheight = 360;
	manager.logicwidth = 640;
	manager.width = 1280;
	manager.height = 720;
	if (!SDL_Init(SDL_INIT_VIDEO)) { // jesli jakims cudem cos by sie zjebalo
		SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
		return SDL_APP_FAILURE;
	}

	if (!SDL_CreateWindowAndRenderer("Andryhood", manager.width, manager.height, SDL_WINDOW_RESIZABLE, &manager.window, &manager.renderer)) {
		SDL_Log("Couldn't create window/renderer: %s", SDL_GetError());
		return SDL_APP_FAILURE;
	}
	SDL_SetWindowAspectRatio(manager.window, 16.0f / 9.0f, 16.0f / 9.0f);
	if (!SDL_SetRenderLogicalPresentation(manager.renderer, manager.logicwidth, manager.logicheight, SDL_LOGICAL_PRESENTATION_STRETCH)) {
		SDL_Log("Logical presentation error: %s", SDL_GetError());
	}


	return 1;
}

void ProgramEnder(SDL_manager& m) {
	m.clearTextures();
	SDL_DestroyRenderer(m.renderer);
	SDL_DestroyWindow(m.window);
	SDL_Quit();

}
bool LoopProgram(SDL_manager& manager) {
	bool run = true;
	SDL_SetRenderDrawColor(manager.renderer, 203, 223, 230, 255);
	while (run) {
		SDL_Event event = { 0 };
		// sprawdzenie zdarzenia czy uzyszkodnik kliknal zamknij okno
		while (SDL_PollEvent(&event)) {
			switch (event.type) {
			case SDL_EVENT_QUIT:
				run = false;
				break;
			}
		}
		SDL_RenderClear(manager.renderer);
		SDL_RenderPresent(manager.renderer);
	}




	return 1;
}

int main(int argc, char* argv[])
{
	SDL_manager manager;
	if (InitProgram(manager)) {
		SDL_Log("Program sie poprawnie zainicjalizowal");
	}
	else {
		SDL_Log("ERROR podczas inicjalizacji !!");
	}




	FunCpption funkcja("6x+2");
	funkcja.TokenPrintList();
	funkcja.paramentry["x"] = 2;
	double wynik = funkcja.obliczRPN();
	cout << wynik << endl;


	LoopProgram(manager);
	ProgramEnder(manager);
	return 0;
}
