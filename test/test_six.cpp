#include <gtest/gtest.h>
#include "../include/Six.h"

TEST(SixTest, DefaultConstructor) {
    Six num;
    EXPECT_EQ(num.size, 1);
    EXPECT_EQ(num.toString(), "0");
}

TEST(SixTest, SizeConstructor) {
    Six num(4, '3');
    EXPECT_EQ(num.size, 4);
    EXPECT_EQ(num.toString(), "3333");
}

TEST(SixTest, InitializerListConstructor) {
    Six num{'1', '2', '3', '4', '5'};
    EXPECT_EQ(num.size, 5);
    EXPECT_EQ(num.toString(), "12345");
}

TEST(SixTest, StringConstructor) {
    Six num("12345");
    EXPECT_EQ(num.size, 5);
    EXPECT_EQ(num.toString(), "12345");
}

TEST(SixTest, InvalidDigits) {
    EXPECT_THROW(Six("16"), std::invalid_argument);
    EXPECT_THROW(Six("78"), std::invalid_argument);
    EXPECT_THROW(Six("9A"), std::invalid_argument);
    EXPECT_THROW(Six(3, '6'), std::invalid_argument);
    EXPECT_THROW(Six{'7'}, std::invalid_argument);
}

TEST(SixTest, CopyConstructor) {
    Six num1("12345");
    Six num2 = num1.copy();
    EXPECT_TRUE(num1.equals(num2));
}

TEST(SixTest, MoveConstructor) {
    Six num1("12345");
    Six num2 = std::move(num1);
    EXPECT_EQ(num2.toString(), "12345");
    EXPECT_EQ(num1.size, 0);
}

TEST(SixTest, AddAssign) {
    Six num1("45");
    Six num2("23");
    Six result = num1.addAssign(num2);
    EXPECT_EQ(result.toString(), "112");
}

TEST(SixTest, AddAssignWithCarry) {
    Six num1("555");
    Six num2("1");
    Six result = num1.addAssign(num2);
    EXPECT_EQ(result.toString(), "1000");
}

TEST(SixTest, SubtractAssign) {
    Six num1("112");
    Six num2("23");
    Six result = num1.subtractAssign(num2);
    EXPECT_EQ(result.toString(), "45");
}

TEST(SixTest, SubtractAssignToZero) {
    Six num1("123");
    Six num2("123");
    Six result = num1.subtractAssign(num2);
    EXPECT_EQ(result.toString(), "0");
}

TEST(SixTest, SubtractAssignThrowsWhenLarger) {
    Six num1("12");
    Six num2("45");
    EXPECT_THROW(num1.subtractAssign(num2), std::invalid_argument);
}

TEST(SixTest, Comparison) {
    Six num1("45");
    Six num2("23");
    Six num3("45");
    
    EXPECT_TRUE(num1.greater(num2));
    EXPECT_TRUE(num2.less(num1));
    EXPECT_TRUE(num1.equals(num3));
    EXPECT_FALSE(num1.less(num2));
    EXPECT_FALSE(num2.greater(num1));
}

TEST(SixTest, LargeNumbers) {
    Six num1("12345012345");
    Six num2("543210");
    Six sum = num1.addAssign(num2);
    Six diff = num1.subtractAssign(num2);
    
    EXPECT_TRUE(sum.greater(num1));
    EXPECT_TRUE(diff.less(num1));
}