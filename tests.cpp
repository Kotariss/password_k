#include "password.hpp"
#include <iostream>
#include <stdexcept>

// Проверяем значимые случаи, в том числе переоценку простых шаблонов.
void require(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

int main() {
    require(checkPassword("").score == 0, "Empty input");
    require(checkPassword("A7!x").score < 40, "Short password");
    require(checkPassword("Password123!").score < 40, "Common password");
    require(checkPassword("P@ssw0rd!9382").score < 40, "Common substitutions");
    require(checkPassword("aaaaaaaaaaaaaaaaaaaa").score < 40, "Repeated character");
    require(checkPassword("Az7!Az7!Az7!Az7!").score < 40, "Repeated block");
    require(checkPassword("Z9!4321gH%6mT8#v").score < 40, "Reverse sequence");
    require(checkPassword("Qwerty!68hF#9m2x").pattern, "Keyboard sequence");
    require(!checkPassword("hello world").supported, "Space restriction");
    require(!checkPassword("Пароль123!").supported, "Unicode restriction");
    const PasswordResult good = checkPassword("K7#mQ2!vR9@pL4$x");
    require(good.score >= 70 && !good.pattern, "Non-patterned example");
    require(good.lower && good.upper && good.digit && good.special, "Character types");
    std::cout << "All checks passed\n";
}
