#include "password.hpp"
#include <gtest/gtest.h>

// Пустой пароль
TEST(PasswordTest, EmptyInput) {
    EXPECT_EQ(checkPassword("").score, 0);
}

// Короткий пароль
TEST(PasswordTest, ShortPassword) {
    EXPECT_LT(checkPassword("A7!x").score, 40);
}

// Распространённый пароль
TEST(PasswordTest, CommonPassword) {
    EXPECT_LT(checkPassword("Password123!").score, 40);
}

// Подстановка символов
TEST(PasswordTest, CommonSubstitutions) {
    EXPECT_LT(checkPassword("P@ssw0rd!9382").score, 40);
}

// Повторение символов
TEST(PasswordTest, RepeatedCharacter) {
    EXPECT_LT(checkPassword("aaaaaaaaaaaaaaaaaaaa").score, 40);
}

// Повторение блоков
TEST(PasswordTest, RepeatedBlock) {
    EXPECT_LT(checkPassword("Az7!Az7!Az7!Az7!").score, 40);
}

// Обратная последовательность
TEST(PasswordTest, ReverseSequence) {
    EXPECT_LT(checkPassword("Z9!4321gH%6mT8#v").score, 40);
}

// Последовательность на клавиатуре
TEST(PasswordTest, KeyboardSequence) {
    EXPECT_TRUE(checkPassword("Qwerty!68hF#9m2x").pattern);
}

// Запрет пробелов
TEST(PasswordTest, SpaceRestriction) {
    EXPECT_FALSE(checkPassword("hello world").supported);
}

// Неподдерживаемые символы
TEST(PasswordTest, UnicodeRestriction) {
    EXPECT_FALSE(checkPassword("Пароль123!").supported);
}

// Надёжный пароль
TEST(PasswordTest, StrongPassword) {
    const PasswordResult good = checkPassword("K7#mQ2!vR9@pL4$x");
    EXPECT_GE(good.score, 70);
    EXPECT_FALSE(good.pattern);
}

// Наличие всех типов символов
TEST(PasswordTest, CharacterTypes) {
    const PasswordResult good = checkPassword("K7#mQ2!vR9@pL4$x");
    EXPECT_TRUE(good.lower);
    EXPECT_TRUE(good.upper);
    EXPECT_TRUE(good.digit);
    EXPECT_TRUE(good.special);
}
