// DesPix.cpp: definiuje punkt wejścia dla aplikacji.
//

#include "DesPix.h"

class ObjectRender;  // deklaracja "do przodu"

class GameWindow {
private:
	bool dziala = true;
	std::vector<ObjectRender*> listaobiektow;
	struct Window {
		int logicwidth = 0;
		int logicheight = 0;
		int width = 0;
		int height = 0;
		std::string namewindow = " ";

	};
	Window WindowObject;


	void renderWindow();  
	void eventLoop();     

public:

	SDL_Renderer* renderer = nullptr;
	SDL_Window* window = nullptr;
	GameWindow(int w=0, int h=0, std::string name=" ") {
		WindowObject.width = w;
		WindowObject.height = h;
		WindowObject.namewindow = name;

	}
	int SetBackground(SDL_Color c) {

	}
	int InitWindow() {
		if (!SDL_Init(SDL_INIT_VIDEO)) { // jesli jakims cudem cos by sie zjebalo
			SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
			return SDL_APP_FAILURE;
		}
		else {
			return SDL_APP_CONTINUE;
		}
		if (!SDL_CreateWindowAndRenderer(WindowObject.namewindow.c_str(), WindowObject.width, WindowObject.height, SDL_WINDOW_RESIZABLE, &window, &renderer)) {
			SDL_Log("Couldn't create window/renderer: %s", SDL_GetError());
			return SDL_APP_FAILURE;
		}
		else {
			return SDL_APP_CONTINUE;
		}
	}
	void SetLogicWindowSize(int &w, int &h) {
		WindowObject.logicheight = h;
		WindowObject.logicwidth = w;
	}
	int InitLogicWindowSize() {
		if (!SDL_SetRenderLogicalPresentation(renderer, WindowObject.logicwidth, WindowObject.logicheight, SDL_LOGICAL_PRESENTATION_STRETCH)) {
			SDL_Log("Logical presentation error: %s", SDL_GetError());
			return SDL_APP_FAILURE;
		}
		else {
			return SDL_APP_CONTINUE;
		}
	}
	void SetLogicAspectRatio(float &lowAspect1, float &lowAspect2, float &maxAspect1, float &maxAspect2) {
		SDL_SetWindowAspectRatio(window, lowAspect1 / lowAspect2, maxAspect1 / maxAspect2);
	}
	std::string GetNameWindow() {
		return WindowObject.namewindow;
	}
	// zwraca wskaznik do listy ktora przechowuje LogicWidth na 0, LogicHeight na 1;
	int* GetLogicSize() {
		int lista[2] = { WindowObject.logicwidth,WindowObject.logicheight };
		return lista;
	}

	void AddtoList(ObjectRender* obiekt) {
		listaobiektow.push_back(obiekt);
	}
	void Run();

	virtual ~GameWindow() {

		TTF_Quit();
		SDL_DestroyRenderer(renderer);
		SDL_DestroyWindow(window);
		SDL_Quit();

	}
};
class ObjectRender {
protected:
	std::vector<LTexture> TextureList;
	GameWindow* window = nullptr;
	float xPos=0;
	float yPos=0;
	float sizeWidth=0;
	float sizeHeight=0;
public:
	virtual void rysuj() = 0;
	virtual void handleEvent(SDL_Event& ev) = 0;
	virtual ~ObjectRender() {};
	ObjectRender() :window(nullptr) {
	
	};
	ObjectRender(GameWindow& w) : window(&w) {
		window->AddtoList(this);
	}

};


void GameWindow::renderWindow() {
	// dodac render i czyszczenie po klatce
	//SDL_SetRenderDrawColor(manager.renderer, 203, 223, 230, 255); // ustawienie kolorku tla
	SDL_RenderClear(renderer); // wyczyszczenie tla koloru
	for (auto& obj : listaobiektow) {
		obj->rysuj();  // 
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
			
		for (auto& obj : listaobiektow) {
			obj->handleEvent(event);  // 
		}
	}
}
// cyrk w chuj ale forward implementation jest OP
void GameWindow::Run() {
	while (dziala) {
		eventLoop();
		renderWindow();
	}
}

class Przycisk : public ObjectRender {
private:
	
public:
	 void rysuj() {

	}
	 void handleEvent(SDL_Event& ev) {

	 }
	 // zdefiniowanie listy tektur rozmariu i przycisku
	 // "spakowac" tekstury do jednej na kazdy stan przycisku
	 Przycisk(GameWindow& win,float &w,float &h, float &xpos, float &ypos,SDL_Color &buttonColor, SDL_Color &borderColor, int& borderWidth): ObjectRender(win) {
		 LTexture* BaseBackgroudTexture;
		 xPos = xpos;
		 yPos = ypos;
		 sizeWidth = w;
		 sizeHeight = h;

		 LTexture* backgroundColor = new LTexture(window->renderer);
		 backgroundColor->RectangleToTexture(w,h, borderColor);

		 LTexture* ButtonC = new LTexture(window->renderer);
		 ButtonC->RectangleToTexture(w-borderWidth, h-borderWidth, buttonColor);

		 
		 
		 
		 
		 TextureList.push_back(*backgroundColor);
	 }
	 ~Przycisk(){

	}
};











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

struct PoleTekstowe {
	LTexture* tekstura = nullptr;
	std::string tekst = " ";
	bool aktywne = false;
	bool zmieniony = true;  // czy trzeba przebudować teksturę
};

struct Viewport {
	float centerX = 640, centerY = 360;  // środek ekranu (logiczny)
	float skala = 10.0f;                  // ile pikseli = 1 jednostka
	int rozmiarPiksela = 50;              // pixel art – każdy punkt NxN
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

//PATO funkcja prosto z Choroszczy. Do tego Bombowa bez tego "&"

void RenderButtonTexture(SDL_manager &manager,std::string name, const char* button, int w, int h,float xpos, float ypos,SDL_Color b1, SDL_Color b2) {
	if (!manager.ListaTxT.contains(name)) {
		manager.addButton(name, button, w, h, b1.r, b1.g, b1.b);
		manager.addButton(name+std::to_string(1), button, w, h, b2.r, b2.g, b2.b);
	}
	else {
		manager.ListaTxT[name]->render(xpos, ypos); /// ZADZIALOLO OD STRZALA LOOOOOOOL
		if (manager.mouse.clicked == 1 && manager.mouse.ButtonIndex == 1 && manager.mouse.x_clicked >= xpos && manager.mouse.x_clicked <= xpos + manager.ListaTxT[name]->getWidth() && manager.mouse.y_clicked >= ypos && manager.mouse.y_clicked <= ypos + +manager.ListaTxT[name]->getHeight()) {
			manager.ListaTxT[name + std::to_string(1)]->render(xpos, ypos);
			// tu dodaj jeszcze arg do wywolywania funkcji
		}
	}
	
}

//szpont prompt
void RenderTextInput(SDL_manager& manager, PoleTekstowe& pole,
	float xpos, float ypos) {

	// obsługa kliknięcia
	if (manager.mouse.clicked == 1 && manager.mouse.ButtonIndex == 1) {
		bool wObszarze = manager.mouse.x_clicked >= xpos &&
			manager.mouse.x_clicked <= xpos + 400 &&
			manager.mouse.y_clicked >= ypos &&
			manager.mouse.y_clicked <= ypos + 50;
		if (wObszarze) {
			pole.aktywne = true;
			SDL_StartTextInput(manager.window);
		}
		else {
			pole.aktywne = false;
			SDL_StopTextInput(manager.window);
		}
	}

	// przebuduj teksturę TYLKO gdy tekst się zmienił
	if (pole.zmieniony) {
		if (pole.tekstura) {
			pole.tekstura->destroy();
			delete pole.tekstura;
		}
		pole.tekstura = new LTexture(manager.renderer);
		pole.tekstura->PrzyciskTexture(400, 50,
			pole.tekst.c_str(), { 0, 0, 0, 255 });
		pole.zmieniony = false;  // reset flagi!
	}

	// renderuj
	pole.tekstura->render(xpos, ypos);
}


void RysujOsie(SDL_Renderer* renderer, Viewport& vp) {
	SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);

	// oś X
	SDL_RenderLine(renderer, 0, vp.centerY, 1280, vp.centerY);
	// oś Y  
	SDL_RenderLine(renderer, vp.centerX, 0, vp.centerX, 720);

	// siatka co jednostkę
	SDL_SetRenderDrawColor(renderer, 200, 200, 200, 100);
	for (float x = vp.centerX; x < 1280; x += vp.skala) {
		SDL_RenderLine(renderer, x, 0, x, 720);
		SDL_RenderLine(renderer, vp.centerX - (x - vp.centerX), 0,
			vp.centerX - (x - vp.centerX), 720);
	}
	for (float y = vp.centerY; y < 720; y += vp.skala) {
		SDL_RenderLine(renderer, 0, y, 1280, y);
		SDL_RenderLine(renderer, 0, vp.centerY - (y - vp.centerY),
			1280, vp.centerY - (y - vp.centerY));
	}
}



// przelicz jednostkę matematyczną na piksel ekranu
float doPixelX(float x, Viewport& vp) {
    return vp.centerX + x * vp.skala;
}

float doPixelY(float y, Viewport& vp) {
    return vp.centerY - y * vp.skala;  // odwróć Y!
}
float doJednostkiY(float py, Viewport& vp) {
    return (vp.centerY - py) / vp.skala;  // odwrócone bo Y w dół!
}

// przelicz piksel na jednostkę matematyczną
float doJednostkiX(float px, Viewport& vp) {
    return (px - vp.centerX) / vp.skala;
}

void RysujWykres(SDL_Renderer* renderer, FunCpption& funkcja, Viewport& vp) {
	SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);

	// iteruj po jednostkach matematycznych, nie pikselach!
	float xMin = doJednostkiX(0, vp);
	float xMax = doJednostkiX(1280, vp);

	for (float x = xMin; x <= xMax; x += 1.0f) {  // co 1 jednostkę!
		funkcja.paramentry["x"] = x;
		double y = funkcja.obliczRPN();

		float px = doPixelX(x, vp);
		float py = doPixelY(y, vp);

		// kwadrat w miejscu siatki
		SDL_FRect rect = {
			px - vp.rozmiarPiksela / 2.0f,
			py - vp.rozmiarPiksela / 2.0f,
			(float)vp.rozmiarPiksela,
			(float)vp.rozmiarPiksela
		};
		SDL_RenderFillRect(renderer, &rect);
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


	//manager.addButton("guzik1","PRZYCISK", 200, 100, 255, 0, 0);
	//manager.addButton("guzik2","DOCISK", 200, 100, 0, 255, 0);
	uint64_t PrevTimeTicks = SDL_GetTicks();
	PoleTekstowe tekst1;
	Viewport vp;
	vp.skala = 10;       // 50 pikseli = 1 jednostka
	vp.rozmiarPiksela = 50;  // każdy punkt 2x2 piksele

	FunCpption funkcja("x^2");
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
			case SDL_EVENT_TEXT_INPUT:
				if (tekst1.aktywne) {
					tekst1.tekst += event.text.text;
					tekst1.zmieniony = true;  // przebuduj teksturę!
				}
				break;
			case SDL_EVENT_KEY_DOWN:
				if (tekst1.aktywne) {
					if (event.key.key == SDLK_BACKSPACE && !tekst1.tekst.empty()) {
						tekst1.tekst.pop_back();
						tekst1.zmieniony = true;  // przebuduj!
					}
				}
				break;
			case SDL_EVENT_MOUSE_WHEEL:
				vp.skala += event.wheel.y * 5.0f;  // scroll góra/dół
				vp.skala = max(10.0f, min(200.0f, vp.skala));  // ogranicz zakres
				break;
			}


		}
		SDL_SetRenderDrawColor(manager.renderer, 203, 223, 230, 255);
		SDL_RenderClear(manager.renderer);

		RysujOsie(manager.renderer, vp);
		RysujWykres(manager.renderer, funkcja, vp);
		RenderButtonTexture(manager, "przycisk", "DODAJ", 300, 100, 300, 300, SDL_Color(255, 0, 0), SDL_Color(0, 255, 0));
		RenderTextInput(manager, tekst1, 100, 100);
		 // czaje jesli cos wyrzuce na render to tak jabmy ze stosu wypierdalal i nie mam dostepu do poprzednich rzeczy i "nadpisuje" stare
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
