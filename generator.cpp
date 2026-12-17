#include "generator.hpp"
#include "password.hpp"
#include <stdexcept>
#include <string>

// Подключение библиотек в зависимости от системы
#ifdef _WIN32
#include <windows.h>
#include <bcrypt.h>
#else
#include <fstream>
#endif


//число выдает встроенный генератор линукс. ОН использует данные от устройств компбютера а программая проуечает число через /dev/urandom
// Получаем случайный байт от операционной системы
unsigned char randomByte() {
    unsigned char value; // Сюда запишется случайный байт

#ifdef _WIN32 // Ветка для Windows
    // Записываем один байт от системного генератора Windows в value
    if (BCryptGenRandom(nullptr, &value, 1, BCRYPT_USE_SYSTEM_PREFERRED_RNG) != 0) {
        throw std::runtime_error("Random generator failed"); // Получить байт не удалось
    }
#else // Ветка для Linux и WSL
    std::ifstream source("/dev/urandom", std::ios::binary); // Открываем источник случайных байтов

    // Читаем один байт в value, передавая его адрес как char*
    if (!source.read(reinterpret_cast<char*>(&value), 1)) {
        throw std::runtime_error("Random generator failed"); // Прочитать байт не удалось
    }
#endif // Конец выбора ветки

    return value; // Возвращаем случайный байт
}

// Генерация подходящего пароля
std::string generatePassword() {
    // Набор символов для создания пароля
    const std::string alphabet =
        "abcdefghijklmnopqrstuvwxyz"
        "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
        "0123456789"
        "!@#$%&*+-_=";

    // Граница для равновероятного выбора символов
    const unsigned int limit = 256 - 256 % alphabet.size();

    // Не больше 1000 попыток создать подходящий пароль
    for (int attempt = 0; attempt < 1000; ++attempt) {
        std::string password;

        // Создаём пароль длиной 20 символов
        while (password.size() < 20) {
            unsigned int value = randomByte();

            // Числа за пределом limit отбрасываем
            if (value < limit) {
                password += alphabet[value % alphabet.size()];
            }
        }

        // Проверяем пароль существующей функцией
        const PasswordResult result = checkPassword(password);

        // Если пароль соответствует условиям, возвращаем его
        if (result.supported &&result.score >= 70 &&result.lower &&result.upper &&result.digit &&result.special &&!result.pattern) {
            return password;
        }

        // Если пароль не подошёл, создаём новый
    }

    // Не удалось создать пароль за 1000 попыток
    throw std::runtime_error("Could not generate password");
}