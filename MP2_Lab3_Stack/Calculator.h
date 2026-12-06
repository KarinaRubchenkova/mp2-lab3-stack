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
		if (inf_cont.get_count() == 1 ||
			inf_cont[1].type == CloseBr) {
			throw "Error";
		}
		inf_cont.push_back(Token{ CloseBr, ")", 0.0, 10 });
	}
	void apply_op() {

		if (oper.IsEmpty()) { throw "Error"; }
		Token t = oper.Pop();
		if (num.IsEmpty()) { throw "Error"; }
		double right = num.Pop();
		if (num.IsEmpty()) { throw "Error"; }
		double left = num.Pop();
		double res;
		if (t.str == "+") { res = left + right; }
		else if(t.str == "-") { res = left - right; }
		else if (t.str == "*") { res = left * right; }
		else if (t.str == "/") {
			if (right == 0) { throw "Error"; }
			res = left / right;
		}
		else if (t.str == "^") { res = pow(left, right); }
		else { throw "Error"; }

		if (!std::isfinite(res)) {
			throw "Error";
		}
		num.Push(res);
	}

	double calc_postfix() {
		num.Clear_Stack();
		for (int i = 0; i < post_cont.get_size(); i++) {
			if (post_cont[i].type == Number) {
				num.Push(post_cont[i].val);
				continue;
			}
			double res = 0.0;
			if (post_cont[i].type == Oper) {
				double op_2 = num.Pop();
				double op_1 = num.Pop();
				if (post_cont[i].str == "+") {
					res = op_2 + op_1;
				}
				if (post_cont[i].str == "-") {
					res = op_2 - op_1;
				}
				if (post_cont[i].str == "*") {
					res = op_2 * op_1;
				}
				if (post_cont[i].str == "/") {
					res = op_2 / op_1;
				}
				if (post_cont[i].str == "^") {
					res = pow(op_2,op_1);
				}
				num.Push(res);
			}
		}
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
					apply_op();
				}
				if (oper.IsEmpty()) { throw "Error"; }
				oper.Pop();
			}
			else if (inf_cont[i].type == Oper) {
				while (!oper.IsEmpty() && oper.Top().type == Oper && (inf_cont[i].priority < oper.Top().priority ||(inf_cont[i].priority == oper.Top().priority &&inf_cont[i].str != "^"))) {
					apply_op();
				}
				oper.Push(inf_cont[i]);
			}
			else { throw "Error"; }
		}
		if (!oper.IsEmpty() || num.IsEmpty()) {
			throw "Error";
		}
		double res = num.Pop();
		if (!num.IsEmpty()) {
			throw "Error";
		}
		return res;
	}


};
