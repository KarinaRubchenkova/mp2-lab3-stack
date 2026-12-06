#pragma once
#include <string>
#include <cstdlib>
#include <cmath>
#include "Token.h"
#include "Stack.h"
#include "Container.h"
/*
класс калькулятор: тесты на отдельные операции, комбинации, длинные выражения + все комбинации, простое выражение
в мейне можно ввести и вывести выражение, выражение может быь введено неверно, не хватает операндов, операций(консольное приложение)
доп задание: оформить графический  интерфейс. Установить штуки для графического интерфейса 

*/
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
					throw "Error";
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
			throw "Error";
		}
		if (inf_cont.get_count() == 1) { throw "Error"; }
		inf_cont.push_back(Token{ CloseBr, ")", 0.0, 10 });
	}
	void to_postfix() {
		oper.Clear_Stack();
		post_cont.clear();
		if (inf_cont.get_count() == 0) {
			throw "Error";
		}
		for (int i = 0; i < inf_cont.get_count(); i++) {
			if (inf_cont[i].type == OpenBr) {
				oper.Push(inf_cont[i]);
				continue;
			}
			if (inf_cont[i].type == Number) {
				post_cont.push_back(inf_cont[i]);
				continue;
			}
			if (inf_cont[i].type == CloseBr) {
				while (!oper.IsEmpty() && oper.Top().type != OpenBr) {
					post_cont.push_back(oper.Pop());
				}
				if (oper.IsEmpty()) {
					throw "Error";
				}
				oper.Pop();
				continue;
			}
			if (inf_cont[i].type == Oper) {
				if (inf_cont[i].str == "^") {
					while (!oper.IsEmpty() && oper.Top().type == Oper && inf_cont[i].priority < oper.Top().priority) {
						post_cont.push_back(oper.Pop());
					}
				}
				else {
					while (!oper.IsEmpty() && oper.Top().type == Oper && inf_cont[i].priority <= oper.Top().priority) {
						post_cont.push_back(oper.Pop());
					}
				}
				oper.Push(inf_cont[i]);
				continue;
			}
			throw "Error";
		}
		while (!oper.IsEmpty()) {
			if (oper.Top().type == OpenBr) {
				throw "Error";
			}
			post_cont.push_back(oper.Pop());
		}
		postfix = "";
		if (post_cont.get_count() > 0) {
			postfix += post_cont[0].str;
			for (int i = 1; i < post_cont.get_count(); i++) {
				postfix += " " + post_cont[i].str;
			}
		}
	}
	double calc_postfix() {
		num.Clear_Stack();
		if (post_cont.get_count() == 0) {
			throw "Error";
		}
		for (int i = 0; i < post_cont.get_count(); i++) {
			if (post_cont[i].type == Number) {
				num.Push(post_cont[i].val);
				continue;
			}
			if (post_cont[i].type == Oper) {
				if (num.IsEmpty()) {
					throw "Error";
				}
				double right = num.Pop();
				if (num.IsEmpty()) {
					throw "Error";
				}
				double left = num.Pop();
				double res;
				if (post_cont[i].str == "+") {
					res = left + right;
				}
				else if (post_cont[i].str == "-") {
					res = left - right;
				}
				else if (post_cont[i].str == "*") {
					res = left * right;
				}
				else if (post_cont[i].str == "/") {
					if (right == 0) { throw "Error"; }
					res = left / right;
				}
				else if (post_cont[i].str == "^") {
					res = pow(left, right);
				}
				else { throw "Error"; }
				if (!std::isfinite(res)) {
					throw "Error";
				}
				num.Push(res);
				continue;
			}
			throw "Error";
		}
		if (num.IsEmpty()) {
			throw "Error";
		}
		double result = num.Pop();
		if (!num.IsEmpty()) {
			throw "Error";
		}
		return result;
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
			to_postfix();
			return calc_postfix();
		}
		std::string get_postfix() {
			return postfix;
		}
};
