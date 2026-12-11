#pragma once
#include <string>
#include <cmath>
#include <cstdlib>
#include <cctype>
#include "Container.h"
#include "Token.h"
#include "Stack.h"
/*
класс калькулятор: тесты на отдельные операции, комбинации, длинные выражения + все комбинации, простое выражение
в мейне можно ввести и вывести выражение, выражение может быь введено неверно, не хватает операндов, операций(консольное приложение)
доп задание: оформить графический  интерфейс. Установить штуки для графического интерфейса 

*/
/*доп задание: графический интерфейс. для sin(x) задавать диапазон, а по нему будет строится график в окне*/
class Calculator {
	std::string infix, postfix;
	Container<Token> inf_cont, post_cont;
	Stack <double> num;
	Stack <Token> oper;
public:
	Calculator() {
		infix = "";
		postfix = "";
		inf_cont.clear();
		post_cont.clear();
	}
private:
	void infix_to_cont() {
		inf_cont.clear();
		inf_cont.push_back(Token{ OpenBr, "(", 0.0, 0 });
		int i = 0;
		while (i < infix.size()) {
			if (infix[i] == ' ') {
				i++;
				continue;
			}
			if (infix[i] == '(') {
				Token t;
				t.type = OpenBr;
				t.str = '(';
				inf_cont.push_back(t);
				i++;
				continue;
			}
			if (infix[i] == ')') {
				Token t;
				t.type = CloseBr;
				t.str = ')';
				inf_cont.push_back(t);
				i++;
				continue;
			}
			if ((infix[i] >= '0' && infix[i] <= '9') || infix[i] == '.' ||
				((infix[i] == '-' || infix[i] == '+') &&
					(inf_cont[inf_cont.get_count() - 1].type == OpenBr ||
						inf_cont[inf_cont.get_count() - 1].type == Oper))) {

				char* p;
				double val = strtod(&infix[i], &p);

				if (p == &infix[i]) {
					throw "Invalid number";
				}

				Token t;
				t.type = Number;
				t.val = val;

				int d = p - &infix[i];
				t.str = infix.substr(i, d);

				inf_cont.push_back(t);
				i += d;
				continue;
			}
			if (infix[i] == '+' || infix[i] == '-' || infix[i] == '*' || infix[i] == '/' || infix[i] == '^') {
				Token t;
				t.type = Oper;
				t.str = infix[i];

				if (infix[i] == '+' || infix[i] == '-') {
					t.priority = 1;
				}
				else if (infix[i] == '*' || infix[i] == '/') {
					t.priority = 2;
				}
				else if (infix[i] == '^') {
					t.priority = 3;
				}
				inf_cont.push_back(t);
				i++;
				continue;
			}
			std::string name;
			if (std::isalpha(infix[i])) {
				while (i < infix.size() && std::isalpha(infix[i])) {
					name += infix[i];
					i++;
				}
				if (i >= infix.size() || infix[i] != '(') {
					throw "Invalid function syntax";
				}
				if (name != "sin" && name != "cos" &&
					name != "tg" && name != "ctg" &&
					name != "ln" && name != "exp") {
					throw "Unknown function";
				}
				Token t;
				t.type = Function;
				t.str = name;
				inf_cont.push_back(t);
				continue;
			}
			throw "Invalid character";
		}
		if (inf_cont.get_count() == 1 ||
			inf_cont[1].type == CloseBr) {
			throw "Empty or invalid expression";
		}
		inf_cont.push_back(Token{ CloseBr, ")", 0.0, 10 });
	}
	void calculate_operation() {

		if (oper.IsEmpty()) { throw "Missing operator"; }
		Token t = oper.Pop();
		if (num.IsEmpty()) { throw "Missing operand"; }
		double right = num.Pop();
		if (num.IsEmpty()) { throw "Missing operand"; }
		double left = num.Pop();
		double res;
		if (t.str == "+") { res = left + right; }
		else if(t.str == "-") { res = left - right; }
		else if (t.str == "*") { res = left * right; }
		else if (t.str == "/") {
			if (right == 0) { throw "Division by zero"; }
			res = left / right;
		}
		else if (t.str == "^") { res = pow(left, right); }
		else { throw "Unknown operator"; }

		if (!std::isfinite(res)) {
			throw "Result is out of range";
		}
		num.Push(res);
	}
	void calculate_function() {
		if (oper.IsEmpty()) { throw "Missing function"; }
		Token t = oper.Pop();
		if (num.IsEmpty()) { throw "Missing operand"; }
		double arg = num.Pop();
		double res;
		if (t.type == Function) {
			if (t.str == "sin") {
				res = std::sin(arg);
			}
			else if (t.str == "cos"){
				res = std::cos(arg);
			}
			else if (t.str == "tg") {
				if (std::abs(std::cos(arg)) <= 1e-12) { throw "Math domain error"; }
				res = std::tan(arg);
			}
			else if (t.str == "ctg") {
				if (std::abs(std::tan(arg)) <= 1e-12) { throw "Math domain error"; }
				else { res = 1.0 / std::tan(arg); }
			}
			else if (t.str == "ln") {
				if (arg <= 0) { throw "Math domain error"; }
				else { res = std::log(arg); }
			}
			else if (t.str == "exp") {
				res = std::exp(arg);
			}
			else{ throw "Unknown function"; }
		}
		else { throw "Unknown function"; }
		if (!std::isfinite(res)) {
			throw "Result is out of range";
		}
		num.Push(res);
	}
public:
	void set_infix(std::string str) {
		infix = str;
		postfix = "";
		inf_cont.clear();
		post_cont.clear();
	}
	double Calc() {
		infix_to_cont();
		oper.Clear_Stack();
		num.Clear_Stack();
		for (int i = 0; i < inf_cont.get_count(); i++) {
			if (inf_cont[i].type == OpenBr) { oper.Push(inf_cont[i]);}
			else if (inf_cont[i].type == Number) { num.Push(inf_cont[i].val);}
			else if (inf_cont[i].type == CloseBr) { 
				while (!oper.IsEmpty() && oper.Top().type != OpenBr) {
					calculate_operation();
				}
				if (oper.IsEmpty()) { throw "Mismatched parentheses"; }
				oper.Pop();
				if (!oper.IsEmpty() && oper.Top().type == Function) { calculate_function(); }
			}
			else if (inf_cont[i].type == Oper) {
				while (!oper.IsEmpty() && oper.Top().type == Oper && (inf_cont[i].priority < oper.Top().priority ||(inf_cont[i].priority == oper.Top().priority &&inf_cont[i].str != "^"))) {
					calculate_operation();
				}
				oper.Push(inf_cont[i]);
			}
			else if (inf_cont[i].type == Function) {
				oper.Push(inf_cont[i]);
			}
			else { throw "Invalid expression"; }
		}
		if (!oper.IsEmpty() || num.IsEmpty()) {
			throw "Invalid expression";
		}
		double res = num.Pop();
		if (!num.IsEmpty()) {
			throw "Missing operator";
		}
		return res;
	}


};
