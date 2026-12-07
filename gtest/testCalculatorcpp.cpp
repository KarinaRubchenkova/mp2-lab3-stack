#include "pch.h"
#include "../MP2_Lab3_Stack/Calculator.h"

//Простые операции
TEST(CalculatorTest, can_calculate_addition) {
    Calculator calc;
    calc.set_infix("2+3");
    EXPECT_DOUBLE_EQ(5, calc.Calc());
}
TEST(CalculatorTest, can_calculate_subtraction) {
    Calculator calc;
    calc.set_infix("5-3");
    EXPECT_DOUBLE_EQ(2, calc.Calc());
}
TEST(CalculatorTest, can_calculate_multiplication) {
    Calculator calc;
    calc.set_infix("4*3");
    EXPECT_DOUBLE_EQ(12, calc.Calc());
}
TEST(CalculatorTest, can_calculate_division) {
    Calculator calc;
    calc.set_infix("10/2");
    EXPECT_DOUBLE_EQ(5, calc.Calc());
}
TEST(CalculatorTest, can_calculate_power) {
    Calculator calc;
    calc.set_infix("2^3");
    EXPECT_DOUBLE_EQ(8, calc.Calc());
}
TEST(CalculatorTest, can_calculate_decimal_numbers) {
    Calculator calc;
    calc.set_infix("2.5+1.5");
    EXPECT_DOUBLE_EQ(4, calc.Calc());
}
TEST(CalculatorTest, can_calculate_negative_result) {
    Calculator calc;
    calc.set_infix("3-8");
    EXPECT_DOUBLE_EQ(-5, calc.Calc());
}
//Выражения с приоритетами и скобками
TEST(CalculatorTest, respects_multiplication_priority) {
    Calculator calc;
    calc.set_infix("2+3*4");
    EXPECT_DOUBLE_EQ(14, calc.Calc());
}
TEST(CalculatorTest, respects_brackets_priority) {
    Calculator calc;
    calc.set_infix("(2+3)*4");
    EXPECT_DOUBLE_EQ(20, calc.Calc());
}
TEST(CalculatorTest, can_calculate_nested_brackets) {
    Calculator calc;
    calc.set_infix("2*(3+(4-1))");
    EXPECT_DOUBLE_EQ(12, calc.Calc());
}
TEST(CalculatorTest, can_calculate_multiple_operations) {
    Calculator calc;
    calc.set_infix("10+6/2-3");
    EXPECT_DOUBLE_EQ(10, calc.Calc());
}
TEST(CalculatorTest, can_calculate_power_with_brackets) {
    Calculator calc;
    calc.set_infix("(2+1)^2");
    EXPECT_DOUBLE_EQ(9, calc.Calc());
}

//Некорректные выражения
TEST(CalculatorTest, throws_on_empty_expression) {
    Calculator calc;
    calc.set_infix("");
    ASSERT_ANY_THROW(calc.Calc());
}
TEST(CalculatorTest, throws_on_division_by_zero) {
    Calculator calc;
    calc.set_infix("5/0");
    ASSERT_ANY_THROW(calc.Calc());
}
TEST(CalculatorTest, throws_on_missing_operand) {
    Calculator calc;
    calc.set_infix("5+");
    ASSERT_ANY_THROW(calc.Calc());
}
TEST(CalculatorTest, throws_on_missing_operator) {
    Calculator calc;
    calc.set_infix("2 3");
    ASSERT_ANY_THROW(calc.Calc());
}
TEST(CalculatorTest, throws_on_unmatched_opening_bracket) {
    Calculator calc;
    calc.set_infix("(2+3");
    ASSERT_ANY_THROW(calc.Calc());
}
TEST(CalculatorTest, throws_on_unmatched_closing_bracket) {
    Calculator calc;
    calc.set_infix("2+3)");
    ASSERT_ANY_THROW(calc.Calc());
}
TEST(CalculatorTest, throws_on_invalid_character) {
    Calculator calc;
    calc.set_infix("2+a");
    ASSERT_ANY_THROW(calc.Calc());
}
TEST(CalculatorTest, throws_on_empty_brackets) {
    Calculator calc;
    calc.set_infix("()");
    ASSERT_ANY_THROW(calc.Calc());
}
//Действия с отрицательными числами
TEST(CalculatorTest, can_calculate_multiplication_by_negative) {
    Calculator calc;
    calc.set_infix("2*-3");
    EXPECT_DOUBLE_EQ(-6, calc.Calc());
}
TEST(CalculatorTest, can_calculate_subtraction_of_negative) {
    Calculator calc;
    calc.set_infix("2--3");
    EXPECT_DOUBLE_EQ(5, calc.Calc());
}
TEST(CalculatorTest, can_calculate_division_by_negative) {
    Calculator calc;
    calc.set_infix("1/-2");
    EXPECT_DOUBLE_EQ(-0.5, calc.Calc());
}

TEST(CalculatorTest, can_calculate_positive_number_after_multiplication) {
    Calculator calc;
    calc.set_infix("2*+3");
    EXPECT_DOUBLE_EQ(6, calc.Calc());
}
TEST(CalculatorTest, can_calculate_multiplication_of_negative_numbers) {
    Calculator calc;
    calc.set_infix("(-2)*(-3)");
    EXPECT_DOUBLE_EQ(6, calc.Calc());
}
TEST(CalculatorTest, can_calculate_addition_with_negative_number) {
    Calculator calc;
    calc.set_infix("2+(-3)");
    EXPECT_DOUBLE_EQ(-1, calc.Calc());
}
TEST(CalculatorTest, can_calculate_subtraction_with_spaces_and_negative) {
    Calculator calc;
    calc.set_infix("2 - -3");
    EXPECT_DOUBLE_EQ(5, calc.Calc());
}
TEST(CalculatorTest, respects_power_priority_with_negative_brackets) {
    Calculator calc;
    calc.set_infix("(-2)^2");
    EXPECT_DOUBLE_EQ(4, calc.Calc());
}
TEST(CalculatorTest, can_calculate_negative_number) {
    Calculator calc;
    calc.set_infix("-5+3");
    EXPECT_DOUBLE_EQ(-2, calc.Calc());
}
TEST(CalculatorTest, can_calculate_negative_number_in_brackets) {
    Calculator calc;
    calc.set_infix("2*(-3)");
    EXPECT_DOUBLE_EQ(-6, calc.Calc());
}
TEST(CalculatorTest, can_calculate_two_negative_numbers) {
    Calculator calc;
    calc.set_infix("-5-(-3)");
    EXPECT_DOUBLE_EQ(-2, calc.Calc());
}
//Математические функции
TEST(CalculatorTest, can_calculate_sin) {
    Calculator calc;
    calc.set_infix("sin(0)");
    EXPECT_DOUBLE_EQ(0, calc.Calc());
}
TEST(CalculatorTest, can_calculate_cos) {
    Calculator calc;
    calc.set_infix("cos(0)");
    EXPECT_DOUBLE_EQ(1, calc.Calc());
}
TEST(CalculatorTest, can_calculate_tg) {
    Calculator calc;
    calc.set_infix("tg(0)");
    EXPECT_DOUBLE_EQ(0, calc.Calc());
}
TEST(CalculatorTest, can_calculate_ctg) {
    Calculator calc;
    calc.set_infix("ctg(1)");
    EXPECT_NEAR(0.6420926159, calc.Calc(), 1e-9);
}
TEST(CalculatorTest, can_calculate_ln) {
    Calculator calc;
    calc.set_infix("ln(1)");
    EXPECT_DOUBLE_EQ(0, calc.Calc());
}
TEST(CalculatorTest, can_calculate_exp) {
    Calculator calc;
    calc.set_infix("exp(0)");
    EXPECT_DOUBLE_EQ(1, calc.Calc());
}
//Выражения с функциями
TEST(CalculatorTest, can_calculate_nested_functions) {
    Calculator calc;
    calc.set_infix("sin(cos(0))");
    EXPECT_NEAR(0.8414709848,calc.Calc(), 1e-9);
}
TEST(CalculatorTest, can_calculate_functions_with_arithmetic) {
    Calculator calc;
    calc.set_infix("2*sin(0)+ln(exp(1))");
    EXPECT_DOUBLE_EQ(1, calc.Calc());
}
//Некорректная область допустимых значений
TEST(CalculatorTest, throws_on_ln_zero) {
    Calculator calc;
    calc.set_infix("ln(0)");
    ASSERT_ANY_THROW(calc.Calc());
}
TEST(CalculatorTest, throws_on_ctg_zero) {
    Calculator calc;
    calc.set_infix("ctg(0)");
    ASSERT_ANY_THROW(calc.Calc());
}
TEST(CalculatorTest, throws_on_tg_undefined) {
    Calculator calc;
    calc.set_infix("tg(1.5707963267948966)");
    ASSERT_ANY_THROW(calc.Calc());
}
//Некорректное использование функций 
TEST(CalculatorTest, throws_on_unknown_function) {
    Calculator calc;
    calc.set_infix("sqrt(1)");
    ASSERT_ANY_THROW(calc.Calc());
}
TEST(CalculatorTest, throws_on_empty_function_argument) {
    Calculator calc;
    calc.set_infix("sin()");
    ASSERT_ANY_THROW(calc.Calc());
}