#include "pch.h"
#include "../MP2_Lab3_Stack/Calculator.h"

//простые операции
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
//Приоритет операций и скобок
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
//Отрицательные числа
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
//Сложные выражения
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
TEST(CalculatorTest, can_calculate_negative_number_with_multiplication) {
    Calculator calc;
    calc.set_infix("-5*2");
    EXPECT_DOUBLE_EQ(-10, calc.Calc());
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