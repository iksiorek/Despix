// DesPix.cpp: definiuje punkt wejścia dla aplikacji.
//

#include "DesPix.h"

using namespace std;

enum class TypTokenu {
	BRAK,
	LICZBA,
	OPERATOR,    // + - * / ) (
	FUNKCJA,     // sin cos log
	ZMIENNA      // x a c cokolwiek
};
enum class OperatorDzialania {
	BRAK,DODAWANIE,MNOZENIE,DZIELENIE,NAWIASP,NAWIASL,POTEGOWANIE,PIERWIASTKOWANIE

};

struct Token {
	TypTokenu typ;
	double wartosc;      
	string nazwa;   
	OperatorDzialania rodzaj;
};

void tokenizer(std::string function){
	std::vector<Token> TokenList;
	std::vector<Token> RPNlist;
	for (int i = 0; i < function.length(); i++) {
		//czy to liczba japierdole zadzialalo od strzala jestem PROGRAMISTOM(MuzykaTv playboicarti i te sprawy)
		if ((function.at(i) >= '0') && (function.at(i) <= '9')) {
			int inumber = i;
			while (inumber < (function.length()) && ((function.at(inumber) >= '0') && (function.at(inumber) <= '9') || (function.at(inumber) == '.'))) { //uzywanie at jest lepsze ale musze sobie przypomniec czemu
				inumber++;
			}
			std::string CutNumber = function.substr(i, inumber - i);
			Token liczba = { TypTokenu::LICZBA,stod(CutNumber),"",OperatorDzialania::BRAK };
			RPNlist.push_back(liczba);
			i = inumber -1; // Jest to po to by nie przeskakiwać nad kolejnymi znakami 
		}	
	}


	// IMPOSTOR while ((function.at(inumber) >= '0') && (function.at(inumber) <= '9') && (inumber < (function.length())) || (function.at(inumber) == '.'))

	std::cout << RPNlist[0].wartosc << " " << RPNlist[1].wartosc << "\n";
}

int main()
{
	std::string funkcja = "6x+2.5";
	tokenizer(funkcja);
	//RPN notacja 6x*2+
	cout << "Hello CMake." << endl;
	return 0;
}
