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
		SDL_Color backgroundColor = { 0,0,0 };
	};
	Window WindowObject;


	void renderWindow();  
	void eventLoop();     
protected:

public:

	SDL_Renderer* renderer = nullptr;
	SDL_Window* window = nullptr;
	GameWindow() = delete;
	GameWindow(int w, int h, std::string name) {
		WindowObject.width = w;
		WindowObject.height = h;
		WindowObject.namewindow = name;

	}
	void SetBackgroundColor(SDL_Color c) {
		WindowObject.backgroundColor = c;
	}
	int InitWindow() {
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
	void SetLogicWindowSize(int w, int h) {
		WindowObject.logicheight = h;
		WindowObject.logicwidth = w;
	}
	int InitLogicWindowSize() {
		if (!SDL_SetRenderLogicalPresentation(renderer, WindowObject.logicwidth, WindowObject.logicheight, SDL_LOGICAL_PRESENTATION_STRETCH)) {
			SDL_Log("Logical presentation error: %s", SDL_GetError());
			SDL_Log("LogicWidth/height: %d %d", WindowObject.logicwidth, WindowObject.logicheight);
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
	int TargetTexture = 0;
	float logicY = 0;
	float logicX = 0;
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
	SDL_SetRenderDrawColor(renderer, WindowObject.backgroundColor.r, WindowObject.backgroundColor.g, WindowObject.backgroundColor.b, 255); // ustawienie kolorku tla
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
	 void rysuj() override {
		 //SDL_Log("rysuj wywolane! TextureList size: %d", (int)TextureList.size());
		 //SDL_Log("xPos: %f yPos: %f", xPos, yPos);
		 //SDL_Log("isLoaded: %d", TextureList.at(TargetTexture).isLoaded());

		 TextureList.at(TargetTexture).render(xPos, yPos);
		 //SDL_Log("Tekstura Rysowana.");
	}
	 void handleEvent(SDL_Event& ev) {
		 const SDL_FPoint p = { logicX,logicY};
		 SDL_FRect button{.x =xPos,.y=yPos,.h=sizeHeight};
		 button.w = sizeWidth; // chuj wie czego sie czepia
		 if (ev.type == SDL_EVENT_MOUSE_BUTTON_DOWN && ev.button.button == 1 && SDL_PointInRectFloat(&p, &button)) {
				 TargetTexture = 1;
				 SDL_Log("Wcisnieto przycisk myszy !!!!");
		}
		else {
				 TargetTexture = 0;
			 }			 
		if(ev.type == SDL_EVENT_MOUSE_MOTION){
			 SDL_RenderCoordinatesFromWindow(window->renderer, ev.button.x, ev.button.y, &logicX, &logicY);
			 //SDL_Log("x,y: %f,%f ", logicX, logicY);
		 }
	 }
	 Przycisk() = delete;
	 // zdefiniowanie listy tektur rozmariu i przycisku
	 // "spakowac" tekstury do jednej na kazdy stan przycisku
	 Przycisk(GameWindow& win,float w,float h, float xpos, float ypos,SDL_Color buttonColor, SDL_Color borderColor, int borderWidth): ObjectRender(win) {
		 LTexture* texture= new LTexture(window->renderer);
		 //LTexture Clicked(window->renderer);
		 xPos = xpos;
		 yPos = ypos;
		 sizeWidth = w;
		 sizeHeight = h;
		 texture->CreateTexture(sizeWidth, sizeHeight);
		 //SDL_Log("Tekstura stworzona: %d x %d", (int)sizeWidth, (int)sizeHeight);
		 texture->CreateFillRectangleToTexture(sizeWidth, sizeHeight, borderColor, 0, 0);
		 //SDL_Log("Border narysowany");
		 texture->CreateFillRectangleToTexture(sizeWidth - (borderWidth*2), sizeHeight - (borderWidth*2), buttonColor, 0 + borderWidth, 0 + borderWidth);
		 //SDL_Log("Fill narysowany");
		 //SDL_Log("isLoaded: %d", Idle.isLoaded());
		 TextureList.push_back(std::move(*texture)); // sluzy do referencyjnego kopiowania czyli przenoszenia :) warto wiedzieźć nawet o tym nie iwedizalem ze musi miec wlasny kostruktor przenoszacy :) ja nawet kopiuijacego nie mialem xD
		 //SDL_Log("TextureList size: %d", (int)TextureList.size());
		 texture = nullptr;
		 texture = new LTexture(window->renderer);
		 texture->CreateTexture(sizeWidth, sizeHeight);
		 texture->CreateFillRectangleToTexture(sizeWidth, sizeHeight, borderColor, 0, 0);
		 SDL_Color ciemnuch = { buttonColor.r+50,buttonColor.g+50,buttonColor.b+50 };
		 texture->CreateFillRectangleToTexture(sizeWidth - (borderWidth * 2), sizeHeight - (borderWidth * 2), ciemnuch, 0 + borderWidth, 0 + borderWidth);
		 TextureList.push_back(std::move(*texture));
	 }
	 ~Przycisk(){
		 for (auto& obj : TextureList) {
			 obj.destroy();   
		 }
	}
};

int main(int argc, char* argv[])
{
	GameWindow gw(1280,720,"Despix");
	gw.InitWindow();
	gw.SetLogicWindowSize(1280, 720);
	gw.InitLogicWindowSize();
	gw.SetBackgroundColor(SDL_Color(125, 125, 125));
	Przycisk guzik(gw,300,100,100,100,SDL_Color(255,0,0,255),SDL_Color(0,0,0,255),8);
	gw.Run();
	return 0;
}
