#pragma once
#include "DiagramTemplate.h"
#include <string>
#include <unordered_map>
#include <SDL3/SDL.h>
class FunCpption;

class FunctionDraw : public DiagramTemplate
{
private:
	std::string FunctionString = " ";
	bool changed = true;
	std::string OldFunctionString = " ";
	SDL_Color Kolorek{0,0,0};
	FunCpption *FunctionTypePointer = nullptr;
	std::unordered_map<std::string, double> ParamList;
public:
	FunctionDraw(GameWindow& w);
	~FunctionDraw();
	void rysuj() override;
	void handleEvent(SDL_Event& ev) override {};
	void SetStringFunction(std::string st);
	//SDL_Color GetColor();
	void SetState(bool state){
		changed = state;
	}
	bool GetState() const{
		return changed;
	}
	std::unordered_map<std::string, double>& GetFunctionVariablesList();
	void SetColor(Uint8 r,Uint8 g, Uint8 b){
		if (Kolorek.r != r || Kolorek.g != g || Kolorek.b != b) {
			Kolorek = { r,g,b };
			changed = true;
			SDL_Log("ZmieniaczKoloruLGBT");
		}
	}
	void ClearUnusedParams(std::vector<std::string> activeVars);
	std::vector<std::string> GetActiveVariablesFromParser();
	SDL_Color GetColor(){
		return Kolorek;
	}
	void UpdateParameter(std::string name, double value);

	double GetParameterValue(std::string name){
		return ParamList.at(name);
	}
};
