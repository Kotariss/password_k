#include "password.hpp"
#include <algorithm>
#include <array>

namespace {

bool repeatedBlock(const std::string& text) { // Ищем повтор одного блока во всей строке
    for (std::size_t size = 1; size <= text.size() / 2; ++size) { // Пробуем разные длины блока
        if (text.size() % size != 0) continue; // Пропускаем размер, который не делит длину строки
        bool repeats = true; // Пока считаем блок подходящим
        for (std::size_t i = size; i < text.size(); ++i) { // Проверяем символы после первого блока
            if (text[i] != text[i % size]) { // Сравниваем с нужной позицией первого блока
                repeats = false; // Несовпадение: блок не подходит
                break; // Прекращаем проверку этого размера
            }
        }
        if (repeats) return true; // Все совпали: повтор найден
    }
    return false; // Подходящего блока нет
}

bool hasSequence(const std::string& text) { // Ищем простые последовательности
    const std::array<std::string, 5> rows = { // Образцы для поиска
        "01234567890", "abcdefghijklmnopqrstuvwxyz", "qwertyuiop", "asdfghjkl", "zxcvbnm" 
    };

    for (std::string row : rows) { // Берём образец
        for (int direction = 0; direction < 2; ++direction) { // Проверяем оба направления
            for (std::size_t i = 0; i + 4 <= row.size(); ++i) { // Перебираем фрагменты по четыре символа
                if (text.find(row.substr(i, 4)) != std::string::npos) return true; // Фрагмент найден в пароле
            }
            std::reverse(row.begin(), row.end()); // Разворачиваем образец для обратного поиска
        }
    }
    return false; // Последовательности не найдены
}

}

PasswordResult checkPassword(const std::string& password) { // Выполняем проверку пароля
    PasswordResult result; // Создаём результат проверки
    if (password.empty()) { // Проверяем пустой ввод
        result.level = "Введите пароль"; 
        return result; 
    }

    for (unsigned char c : password) { // Проверяем каждый символ
        if (c < 33 || c > 126) { // Символ вне разрешённого ASCII-диапазона
            result.supported = false; // Отмечаем неподдерживаемый ввод
            result.level = "Неподдерживаемые символы"; 
            result.tips.push_back("Используйте латиницу, цифры и знаки без пробелов.");
            return result; 
        }
        if (c >= 'a' && c <= 'z') result.lower = true; // Найдена строчная буква
        else if (c >= 'A' && c <= 'Z') result.upper = true; // Найдена заглавная буква
        else if (c >= '0' && c <= '9') result.digit = true; // Найдена цифра
        else result.special = true; // Найден специальный знак
    }

    std::string normalized = password; 
    for (char& c : normalized) { // Перебираем символы копии
        if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a'); // Приводим буквы к нижнему регистру
    }

    std::string decoded = normalized; // Создаём копию для распознавания подстановок
    for (char& c : decoded) { // Проверяем знаки, похожие на буквы
        if (c == '@' || c == '4') c = 'a';
        else if (c == '0') c = 'o'; 
        else if (c == '$' || c == '5') c = 's'; 
        else if (c == '3') c = 'e'; 
        else if (c == '1' || c == '!') c = 'i';
    }

    const std::array<std::string, 7> common = { // Список распространённых вариантов
        "password", "qwerty", "admin", "letmein","welcome", "iloveyou", "passw0rd"
    };
    bool commonWord = false; // Пока известное слово не найдено
    for (const std::string& word : common) { // Проверяем каждое слово списка
        if (normalized.find(word) != std::string::npos || // Ищем без учёта регистра
            decoded.find(word) != std::string::npos) commonWord = true; // Ищем после подстановок и отмечаем совпадение
    }

    bool repeated = repeatedBlock(normalized); // Проверяем повтор всего блока
    for (std::size_t i = 2; i < normalized.size(); ++i) { // Проверяем тройки соседних символов
        if (normalized[i] == normalized[i - 1] && // Текущий совпадает с предыдущим
            normalized[i] == normalized[i - 2]) repeated = true; // Все три одинаковые: найден повтор
    }
    const bool sequence = hasSequence(normalized); // Проверяем последовательности
    result.pattern = commonWord || repeated || sequence; // Отмечаем наличие любого шаблона

    const auto length = password.size(); // Определяем длину пароля
    result.score = length >= 20 ? 60 : length >= 16 ? 50 : // Начисляем баллы за длину от 16
                   length >= 12 ? 40 : length >= 8 ? 20 : 0; // Начисляем баллы за меньшую длину
    result.score += 10 * (result.lower + result.upper + result.digit + result.special); // По 10 за каждый тип символов

    if (length < 8) result.score = std::min(result.score, 25); // Короткому паролю — не больше 25
    else if (length < 12) result.score = std::min(result.score, 55); // Длине 8–11 — не больше 55
    if (result.pattern) result.score = std::min(result.score, 35); // Паролю с шаблоном — не больше 35

    result.level = result.score < 40 ? "Слабый" : result.score < 70 ? "Средний" : "Надёжный по правилам программы"; 

    if (length < 12) result.tips.push_back("Увеличьте длину хотя бы до 12 символов."); 
    else if (length < 16) result.tips.push_back("Для более высокой оценки используйте от 16 символов."); 
    if (!result.lower) result.tips.push_back("Добавьте строчные буквы: a–z."); 
    if (!result.upper) result.tips.push_back("Добавьте заглавные буквы: A–Z."); 
    if (!result.digit) result.tips.push_back("Добавьте цифры: 0–9."); 
    if (!result.special) result.tips.push_back("Добавьте специальные символы, например #, %, &."); 
    if (commonWord) result.tips.push_back("Избегайте распространённых слов вроде password и admin."); 
    if (repeated) result.tips.push_back("Уберите повторяющиеся символы или блоки.");
    if (sequence) result.tips.push_back("Уберите последовательности вроде 1234, abcd и qwerty.");
    if (result.tips.empty()) result.tips.push_back("Простых слабых мест по нашим правилам не найдено."); 
    return result; // Возвращаем оценку и рекомендации.
}