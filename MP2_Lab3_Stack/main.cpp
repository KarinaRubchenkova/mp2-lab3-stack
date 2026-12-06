#include <iostream>
#include <string>"
#include "Calculator.h"

int main() {
	std::string str;
	Calculator calc;
	try {
		std::cout << "Input your expression" << std::endl;
		std::getline(std::cin, str);
		calc.set_infix(str);
		double res = calc.Calc();
		std::cout << "Infix: " << str << std::endl;
		std::cout << "Postfix: " << calc.get_postfix() << std::endl;
		std::cout << "Result: " << res << std::endl;
	}
	catch (...) { std::cout << "Error" << std::endl; }
	return 0;
}
