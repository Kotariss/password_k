#pragma once

#include <string>
#include <vector>

// Все результаты проверки в одной структуре
class PasswordResult {
public:
    int score = 0;
    bool supported = true;
    bool lower = false;
    bool upper = false;
    bool digit = false;
    bool special = false;
    bool pattern = false;
    std::string level;
    std::vector<std::string> tips;
};

// Функция не зависит от интерфейса и не сохраняет пароль
PasswordResult checkPassword(const std::string& password);
