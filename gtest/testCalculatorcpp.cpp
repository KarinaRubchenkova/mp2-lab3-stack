#include "pch.h"
#include "../MP2_Lab3_Stack/Calculator.h"

//ïðîñòûå îïåðàöèè
TEST(CalculatorTest, can_calculate_addition) {
    Calculator calc;
    double res = 2 + 3;
    calc.set_infix("2+3");
    EXPECT_DOUBLE_EQ(res, calc.Calc());
}
TEST(CalculatorTest, can_calculate_subtraction) {
    Calculator calc;
    double res = 5 - 3;
    calc.set_infix("5-3");
    EXPECT_DOUBLE_EQ(res, calc.Calc());
}
TEST(CalculatorTest, can_calculate_multiplication) {
    Calculator calc;
    calc.set_infix("4*3");
    double res = 4 * 3;
    EXPECT_DOUBLE_EQ(res, calc.Calc());
}
TEST(CalculatorTest, can_calculate_division) {
    Calculator calc;
    double res = 10 / 2;
    calc.set_infix("10/2");
    EXPECT_DOUBLE_EQ(res, calc.Calc());
}
TEST(CalculatorTest, can_calculate_power) {
    Calculator calc;
    double res = std::pow(2, 3);
    calc.set_infix("2^3");
    EXPECT_DOUBLE_EQ(res, calc.Calc());
}
TEST(CalculatorTest, can_calculate_decimal_numbers) {
    Calculator calc;
    calc.set_infix("2.5+1.5");
    double res = 2.5 + 1.5;
    EXPECT_DOUBLE_EQ(res, calc.Calc());
}
TEST(CalculatorTest, can_calculate_negative_result) {
    Calculator calc;
    calc.set_infix("3-8");
    double res = 3 - 8;
    EXPECT_DOUBLE_EQ(res, calc.Calc());
}
//Ïðèîðèòåò îïåðàöèé è ñêîáîê
TEST(CalculatorTest, respects_multiplication_priority) {
    Calculator calc;
    calc.set_infix("2+3*4");
    double res = 2 + 3 * 4;
    EXPECT_DOUBLE_EQ(res, calc.Calc());
}
TEST(CalculatorTest, respects_brackets_priority) {
    Calculator calc;
    calc.set_infix("(2+3)*4");
    double res = (2 + 3) * 4;
    EXPECT_DOUBLE_EQ(res, calc.Calc());
}
TEST(CalculatorTest, can_calculate_complex_nested_expression) {
    Calculator calc;
    calc.set_infix("((2+3)*(4-1)+((8/2)-1))*2");
    double res = ((2 + 3) * (4 - 1) + ((8.0 / 2) - 1)) * 2;
    EXPECT_DOUBLE_EQ(res, calc.Calc());
}
TEST(CalculatorTest, can_calculate_complex_expression_with_power) {
    Calculator calc;
    calc.set_infix("(2+3*(4-(1+1)))*(6-2)^2");
    double res = (2 + 3 * (4 - (1 + 1))) * std::pow(6 - 2, 2);
    EXPECT_DOUBLE_EQ(res, calc.Calc());
}
TEST(CalculatorTest, can_calculate_power_with_brackets) {
    Calculator calc;
    double res = std::pow((2 + 1), 2);
    calc.set_infix("(2+1)^2");
    EXPECT_DOUBLE_EQ(res, calc.Calc());
}
//Îòðèöàòåëüíûå ÷èñëà
TEST(CalculatorTest, can_calculate_negative_number) {
    Calculator calc;
    calc.set_infix("-5+3");
    double res = -5 + 3;
    EXPECT_DOUBLE_EQ(res, calc.Calc());
}
TEST(CalculatorTest, can_calculate_negative_number_in_brackets) {
    Calculator calc;
    double res = 2 * (-3);
    calc.set_infix("2*(-3)");
    EXPECT_DOUBLE_EQ(res, calc.Calc());
}
TEST(CalculatorTest, can_calculate_two_negative_numbers) {
    Calculator calc;
    calc.set_infix("-5-(-3)");
    double res = -5 - (-3);
    EXPECT_DOUBLE_EQ(res, calc.Calc());
}
//Íåêîððåêòíûå âûðàæåíèÿ 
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
//Ñëîæíûå âûðàæåíèÿ
TEST(CalculatorTest, can_calculate_multiplication_by_negative) {
    Calculator calc;
    calc.set_infix("2*-3");
    double res = 2 * -3;
    EXPECT_DOUBLE_EQ(res, calc.Calc());
}
TEST(CalculatorTest, can_calculate_subtraction_of_negative) {
    Calculator calc;
    calc.set_infix("2--3");
    double res = 2 - (-3);
    EXPECT_DOUBLE_EQ(res, calc.Calc());
}
TEST(CalculatorTest, can_calculate_division_by_negative) {
    Calculator calc;
    calc.set_infix("1/-2");
    double res = 1.0 / (-2);
    EXPECT_DOUBLE_EQ(res, calc.Calc());
}
TEST(CalculatorTest, can_calculate_negative_number_with_multiplication) {
    Calculator calc;
    calc.set_infix("-5*2");
    double res = -5 * 2;
    EXPECT_DOUBLE_EQ(res, calc.Calc());
}
TEST(CalculatorTest, can_calculate_positive_number_after_multiplication) {
    Calculator calc;
    calc.set_infix("2*+3");
    double res = 2 * +3;
    EXPECT_DOUBLE_EQ(res, calc.Calc());
}
TEST(CalculatorTest, can_calculate_multiplication_of_negative_numbers) {
    Calculator calc;
    calc.set_infix("(-2)*(-3)");
    double res = (-2) * (-3);
    EXPECT_DOUBLE_EQ(res, calc.Calc());
}
TEST(CalculatorTest, can_calculate_addition_with_negative_number) {
    Calculator calc;
    calc.set_infix("2+(-3)");
    double res = 2 + (-3);
    EXPECT_DOUBLE_EQ(res, calc.Calc());
}
TEST(CalculatorTest, can_calculate_subtraction_with_spaces_and_negative) {
    Calculator calc;
    calc.set_infix("2 - -3");
    double res = 2 - -3;
    EXPECT_DOUBLE_EQ(res, calc.Calc());
}
TEST(CalculatorTest, respects_power_priority_with_negative_brackets) {
    Calculator calc;
    calc.set_infix("(-2)^2");
    double res = std::pow(-2, 2);
    EXPECT_DOUBLE_EQ(res, calc.Calc());
}