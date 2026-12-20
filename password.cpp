#include "password.hpp"
#include <algorithm>
#include <array>

namespace {

// Вспомогательные функции проверки пароля

// Проверяем допустимость и типы символов
bool checkCharacters(const std::string& password, PasswordResult& result) {
    for (unsigned char c : password) { // Проверяем каждый символ
        if (c < 33 || c > 126) { // Символ вне разрешённого ASCII-диапазона
            result.supported = false;
            result.level = "Неподдерживаемые символы";
            result.tips.push_back("Используйте латиницу, цифры и знаки без пробелов.");
            return false;
        }
        if (c >= 'a' && c <= 'z') result.lower = true; // Строчная буква
        else if (c >= 'A' && c <= 'Z') result.upper = true; // Заглавная буква
        else if (c >= '0' && c <= '9') result.digit = true; // Цифра
        else result.special = true; // Специальный знак
    }
    return true;
}

// Приводим буквы к нижнему регистру
std::string normalize(const std::string& password) {
    std::string text = password;
    for (char& c : text) {
        if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
    }
    return text;
}

// Заменяем цифры и знаки, похожие на буквы
std::string decode(const std::string& normalized) {
    std::string decoded = normalized;
    for (char& c : decoded) {
        if (c == '@' || c == '4') c = 'a';
        else if (c == '0') c = 'o';
        else if (c == '$' || c == '5') c = 's';
        else if (c == '3') c = 'e';
        else if (c == '1' || c == '!') c = 'i';
    }
    return decoded;
}

// Ищем распространённые слова в обоих вариантах пароля
bool hasCommonWord(const std::string& normalized, const std::string& decoded) {
    const std::array<std::string, 7> common = {
        "password", "qwerty", "admin", "letmein", "welcome", "iloveyou", "passw0rd"
    };
    for (const std::string& word : common) { // Проверяем каждое слово
        if (normalized.find(word) != std::string::npos ||
            decoded.find(word) != std::string::npos) return true;
    }
    return false;
}

// Ищем повтор одного блока во всей строке
bool repeatedBlock(const std::string& text) {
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

// Ищем три одинаковых соседних символа
bool hasRepeatedCharacters(const std::string& text) {
    for (std::size_t i = 2; i < text.size(); ++i) {
        if (text[i] == text[i - 1] && text[i] == text[i - 2]) return true;
    }
    return false;
}

// Ищем простые последовательности
bool hasSequence(const std::string& text) {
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

// Подсчитываем баллы и применяем ограничения
int calculateScore(std::size_t length, const PasswordResult& result) {
    int score = length >= 20 ? 60 : length >= 16 ? 50 :
                length >= 12 ? 40 : length >= 8 ? 20 : 0; // Баллы за длину
    score += 10 * (result.lower + result.upper + result.digit + result.special); // Баллы за типы символов

    if (length < 8) score = std::min(score, 25); // Короткому паролю — не больше 25
    else if (length < 12) score = std::min(score, 55); // Длине 8–11 — не больше 55
    if (result.pattern) score = std::min(score, 35); // Паролю с шаблоном — не больше 35
    return score;
}

// Определяем уровень надёжности по баллам
std::string getLevel(int score) {
    return score < 40 ? "Слабый" : score < 70 ? "Средний" : "Надёжный по правилам программы";
}

// Добавляем рекомендации по результатам проверки
void addTips(std::size_t length, bool commonWord, bool repeated, bool sequence, PasswordResult& result) {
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
}

}

// Основная функция проверки пароля
PasswordResult checkPassword(const std::string& password) {
    PasswordResult result;

    if (password.empty()) { // Проверяем пустой ввод
        result.level = "Введите пароль";
        return result;
    }

    if (!checkCharacters(password, result)) return result; // Проверяем символы

    const std::string normalized = normalize(password); // Нижний регистр
    const std::string decoded = decode(normalized); // Распознаём подстановки

    const bool commonWord = hasCommonWord(normalized, decoded); // Распространённые слова
    const bool repeated = repeatedBlock(normalized) || hasRepeatedCharacters(normalized); // Повторы
    const bool sequence = hasSequence(normalized); // Последовательности
    result.pattern = commonWord || repeated || sequence; // Любой небезопасный шаблон

    const auto length = password.size();
    result.score = calculateScore(length, result); // Подсчитываем баллы
    result.level = getLevel(result.score); // Определяем уровень
    addTips(length, commonWord, repeated, sequence, result); // Добавляем рекомендации

    return result;
}
