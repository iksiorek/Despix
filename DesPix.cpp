// DesPix.cpp: definiuje punkt wejścia dla aplikacji.
//

#include "DesPix.h"

struct MouseGlobal {
	double x;
	double y;
	int ButtonIndex;
	double x_clicked;
	double y_clicked;
	bool clicked;

	void reset() {
		 x =0;
		 y =0;
		 ButtonIndex = 0;
		 x_clicked =0;
		 y_clicked =0;
		 clicked =0;
	}
};


struct SDL_manager {
	MouseGlobal mouse;
	SDL_Renderer* renderer = nullptr;
	SDL_Window* window = nullptr;
	int height = 0, width = 0, logicwidth = 0, logicheight = 0;
	//AI GePeTe
	std::unordered_map<std::string, LTexture*> ListaTxT;

	bool addTexture(std::string name, std::string path) {
		LTexture* newTex = new LTexture(renderer);
		if (newTex->loadFromFile(path)) {
			ListaTxT[name] = newTex;
			return true;
		}
		delete newTex;
		return false;
	}

	bool addButton(std::string name,const char* button, int w,int h, int r, int g, int b ) {
		LTexture* newTex = new LTexture(renderer);
		if (newTex->PrzyciskTexture(w,h, button,SDL_Color(r,g,b))) {
			ListaTxT[name] = newTex;
			return true;
		}
		delete newTex;
		return false;
	}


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
// zrobic narazie proste rysowanie i obsluga przyciskow i trzeba myslec na zrobieniem z tego klasy tymu Frame/Windows -> Object/oknowyboru/pole/ --> wlasciwosci tych pol/okien i jak wtedy obslozyc render ?
// 

//PATO funkcja prosto z Choroszczy.
void RenderButtonTexture(SDL_manager manager,std::string name, const char* button, int w, int h,float xpos, float ypos,SDL_Color b1, SDL_Color b2) {
	if (!(manager.ListaTxT.contains(name))) {
		manager.addButton(name, button, w, h, b1.r, b1.g, b1.b);
		manager.addButton(name+std::to_string(1), button, w, h, b2.r, b2.g, b2.b);
	}
	else {
		manager.ListaTxT[name]->render(xpos, ypos); /// ZADZIALOLO OD STRZALA LOOOOOOOL
		if (manager.mouse.clicked == 1 && manager.mouse.ButtonIndex == 1 && manager.mouse.x_clicked >= xpos && manager.mouse.x_clicked <= xpos + manager.ListaTxT[name]->getWidth() && manager.mouse.y_clicked >= ypos && manager.mouse.y_clicked <= ypos + +manager.ListaTxT[name]->getHeight()) {
			manager.ListaTxT[name + std::to_string(1)]->render(xpos, ypos);
		}
	}
	
}


bool InitProgram(SDL_manager& manager) {
	manager.logicheight = 720;
	manager.logicwidth = 1280;
	manager.width = 1280;
	manager.height = 720;
	if (!SDL_Init(SDL_INIT_VIDEO)) { // jesli jakims cudem cos by sie zjebalo
		SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
		return SDL_APP_FAILURE;
	}

	if (!SDL_CreateWindowAndRenderer("DesPix", manager.width, manager.height, SDL_WINDOW_RESIZABLE, &manager.window, &manager.renderer)) {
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
	TTF_Quit();
	m.clearTextures();
	SDL_DestroyRenderer(m.renderer);
	SDL_DestroyWindow(m.window);
	SDL_Quit();

}


bool LoopProgram(SDL_manager& manager) {

	bool run = true;

	// tlumaczenie po ludzku: pierw ustawiamy KOLOR na caly obraz na ktorym ma byc ZAMALOWANE nastepnie ustawiamy render w tym wypadku caly ekran 
	// nastepnie czyscimy render w koncu wiem co ta funkcja robi usuwa tak naprawde wskaznik do rozmiaru pola z ktorego korzystamy
	// dzieki czemu jestesmy w stanie temu wskaznikowi np dzieki funkcji renderfillRect wpisac nową wartosc rendera czyli rozmiar
	// przez co tworzymy np prostokat na ekranie :), ps. to bedzie W CHUJ problematyczne przy nakladaniu sie warstw. to do: sprawdzic jak to mozna robic inaczej.
	// tak i nie to trcohe inaczej dziala.


	manager.addButton("guzik1","PRZYCISK", 200, 100, 255, 0, 0);
	manager.addButton("guzik2","DOCISK", 200, 100, 0, 255, 0);
	uint64_t PrevTimeTicks = SDL_GetTicks();
	while (run) {
		SDL_Event event = { 0 };
		uint64_t TimeTicks = SDL_GetTicks(); 
		float logicX, logicY;
		float deltaTime = (TimeTicks - PrevTimeTicks)/1000;
		// sprawdzenie zdarzenia czy uzyszkodnik kliknal zamknij okno musi byc pierwsze pomtem reszta kodu

		while (SDL_PollEvent(&event)) {
			switch (event.type) {
			case SDL_EVENT_QUIT:
				run = false;
				break;
			case SDL_EVENT_WINDOW_RESIZED:
				manager.width = event.window.data1;
				manager.height = event.window.data2;
				break;
			case SDL_EVENT_MOUSE_MOTION:
				SDL_RenderCoordinatesFromWindow(manager.renderer, event.motion.x, event.motion.y, &logicX, &logicY);
				SDL_Log("x,y: %f,%f ", logicX, logicY);
				manager.mouse.x = logicX;
				manager.mouse.y = logicY;
				break;
			case SDL_EVENT_MOUSE_BUTTON_DOWN:
				SDL_Log("Wcisnieto przycisk myszy !!!!");
				SDL_Log("%d",event.button.button);
				SDL_RenderCoordinatesFromWindow(manager.renderer, event.button.x, event.button.y, &logicX, &logicY);
				manager.mouse.ButtonIndex = event.button.button;
				manager.mouse.x_clicked = logicX;
				manager.mouse.y_clicked = logicY;
				manager.mouse.clicked = 1;
				break;
			case SDL_EVENT_MOUSE_BUTTON_UP:
				manager.mouse.clicked = 0;
				break;
			}


		}
		SDL_SetRenderDrawColor(manager.renderer, 203, 223, 230, 255);
		SDL_RenderClear(manager.renderer);
		

		// TO DO: zrobic z tego KOLEJNA FUNKCJE XDD.
		int xposButton1 = 300;
		int yposButton1 = 300;
		manager.ListaTxT["guzik1"]->render(xposButton1, yposButton1); /// ZADZIALOLO OD STRZALA LOOOOOOOL
		if (manager.mouse.clicked == 1 && manager.mouse.ButtonIndex == 1 && manager.mouse.x_clicked >= xposButton1 && manager.mouse.x_clicked <= xposButton1 + manager.ListaTxT["guzik1"]->getWidth() && manager.mouse.y_clicked >= yposButton1 && manager.mouse.y_clicked <= yposButton1 + +manager.ListaTxT["guzik1"]->getHeight()) {
			manager.ListaTxT["guzik2"]->render(xposButton1, yposButton1);
		}
		//SimpleButtonDraw(manager, 200, 200, 25, 25);
		//SimpleButtonDraw(manager, 400, 400, 200, 100);
		SDL_RenderPresent(manager.renderer); // czaje jesli cos wyrzuce na render to tak jabmy ze stosu wypierdalal i nie mam dostepu do poprzednich rzeczy i "nadpisuje" stare
		// efekt/wniosek renderpresent NA KOŃCU
		// DODac resetowanie klawiszy wszystkiego na po renderze.

		//manager.mouse.reset();
		PrevTimeTicks = TimeTicks;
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
