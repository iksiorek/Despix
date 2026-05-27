#pragma once
#include <unordered_map>
#include <iostream>
#include <string>
#include <vector>
#include <cmath>


using namespace std;

class FunCpption {
private:
	enum class TypTokenu {
		BRAK,
		LICZBA,
		OPERATOR,    // + - * / ) (
		FUNKCJA,     // sin cos log
		ZMIENNA      // x a c cokolwiek
	};
	enum class OperatorDzialania {
		BRAK, DODAWANIE, ODEJMOWANIE, MNOZENIE, DZIELENIE, NAWIAS_P, NAWIAS_L, POTEGOWANIE, PIERWIASTKOWANIE, FUNKCJA

	};
	struct Token {
		TypTokenu typ;
		double wartosc;
		string nazwa;
		OperatorDzialania rodzaj;
	};
	std::vector<Token> PTokenList;
	std::string StringFunction = "";
	std::vector<Token> tokenizer(std::string function);
	std::vector<Token> TokenListToRPN(std::vector<Token> list);
	std::unordered_map<std::string, double>& paramentry;
public:
	double obliczRPN();
	void TokenPrintList();
	FunCpption(std::string InputFunction, std::unordered_map<std::string, double>& zewnetrzneParametry);
	std::vector<std::string> GetFoundVariables();
	//std::unordered_map<std::string, double> paramentry;
	//~FunCpption();
};

