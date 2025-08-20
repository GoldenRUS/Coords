#include "Coords.h"
#include <cmath>
#include <cctype>

// Предопределенные делители (10^0 до 10^15)
const uint64_t Coords::PREDEFINED_DIVISORS[16] = {
    1, 10, 100, 1000, 10000, 100000, 1000000, 10000000,
    100000000, 1000000000, 10000000000, 100000000000,
    1000000000000, 10000000000000, 100000000000000, 1000000000000000
};

// Конструкторы
Coords::Coords() : value(0), flags(0) {}

Coords::Coords(int32_t val, uint8_t div_power, char hem, bool is_long)
    : value(val)
{
    setDivisorPower(div_power);
    setHemisphere(hem);
    setIsLongitude(is_long);
}

Coords::Coords(const String& str, bool is_long) {
    if (str.length() == 0) {
        value = 0;
        flags = 0;
        return;
    }

    char hemisphere = '\0';
    String num_str;
    parseString(str, hemisphere, num_str);

    // Парсим числовую часть
    int dot_pos = num_str.indexOf('.');
    uint8_t div_power = 0;

    if (dot_pos == -1) {
        // Нет точки - целое число
        value = num_str.toInt();
        div_power = 0;
    }
    else {
        // Есть дробная часть
        String int_part = num_str.substring(0, dot_pos);
        String frac_part = num_str.substring(dot_pos + 1);

        // Удаляем ведущие нули
        while (frac_part.length() > 0 && frac_part[0] == '0') {
            frac_part.remove(0, 1);
        }

        if (frac_part.length() == 0) {
            value = int_part.toInt();
            div_power = 0;
        }
        else {
            // Проверяем максимальную точность
            if (frac_part.length() > 15) {
                frac_part = frac_part.substring(0, 15); // Обрезаем до максимума
            }

            // Создаем полное число
            String full_num = int_part + frac_part;
            value = full_num.toInt();
            div_power = frac_part.length();
        }
    }

    setDivisorPower(div_power);
    setHemisphere(hemisphere);
    setIsLongitude(is_long);
    validateRange();
}

Coords::Coords(double dbl_val, char hem, bool is_long) {
    // Находим оптимальную степень делителя
    double abs_val = abs(dbl_val);
    uint8_t optimal_power = 0;

    // Пытаемся найти степень, которая даст целое число
    for (uint8_t i = 0; i < 16; ++i) {
        double test_val = dbl_val * PREDEFINED_DIVISORS[i];
        if (abs(test_val - round(test_val)) < 1e-12) {
            optimal_power = i;
            value = round(dbl_val * PREDEFINED_DIVISORS[i]);
            break;
        }
    }

    // Если не нашли, используем разумную точность
    if (optimal_power == 0 && abs(dbl_val) > 1e-12) {
        optimal_power = 8; // 10^8 = 100,000,000
        value = round(dbl_val * PREDEFINED_DIVISORS[optimal_power]);
    }

    setDivisorPower(optimal_power);
    setHemisphere(hem);
    setIsLongitude(is_long);
    validateRange();
}

// Методы доступа
int32_t Coords::getValue() const { return value; }
uint64_t Coords::getDivisor() const { return PREDEFINED_DIVISORS[getDivisorPower()]; }
uint8_t Coords::getDivisorPower() const { return (flags & DIVISOR_MASK) >> DIVISOR_SHIFT; }

char Coords::getHemisphere() const {
    uint8_t hem_flag = flags & HEMISPHERE_MASK;
    if (hem_flag == 0) return '\0';
    if (hem_flag == 1) return isLongitude() ? 'E' : 'N';
    return isLongitude() ? 'W' : 'S';
}

bool Coords::isLongitude() const { return (flags & TYPE_MASK) != 0; }

void Coords::setDivisorPower(uint8_t power) {
    if (power > 15) {
        power = 15; // Ограничиваем максимумом
    }
    flags = (flags & ~DIVISOR_MASK) | (power << DIVISOR_SHIFT);
}

void Coords::setHemisphere(char hem) {
    if (hem == '\0') {
        flags &= ~HEMISPHERE_MASK;
        return;
    }

    hem = toupper(hem);
    uint8_t hem_flag = 0;

    if (isLongitude()) {
        if (hem == 'E') hem_flag = 1;
        else if (hem == 'W') hem_flag = 2;
        // else оставляем 0 (без полушария)
    }
    else {
        if (hem == 'N') hem_flag = 1;
        else if (hem == 'S') hem_flag = 2;
        // else оставляем 0 (без полушария)
    }

    flags = (flags & ~HEMISPHERE_MASK) | hem_flag;
}

void Coords::setIsLongitude(bool is_long) {
    if (is_long) {
        flags |= TYPE_MASK;
    }
    else {
        flags &= ~TYPE_MASK;
    }
    // Обновляем полушарие для корректной валидации
    char current_hem = getHemisphere();
    setHemisphere(current_hem);
}

// Преобразование в double
double Coords::toDouble() const {
    double result = static_cast<double>(value) / getDivisor();

    // Учитываем полушарие
    char hem = getHemisphere();
    if (hem == 'S' || hem == 'W') {
        result = -abs(result);
    }
    else if (hem == 'N' || hem == 'E') {
        result = abs(result);
    }

    return result;
}

// Преобразование в строку
String Coords::toString(bool with_hemisphere) const {
    String result;
    uint64_t divisor_val = getDivisor();
    uint8_t divisor_power = getDivisorPower();

    if (divisor_power == 0) {
        result = String(abs(value));
    }
    else {
        String str_val = String(abs(value));
        int total_digits = str_val.length();

        if (total_digits <= divisor_power) {
            // Добавляем ведущие нули
            String zeros;
            for (int i = 0; i < divisor_power - total_digits + 1; ++i) {
                zeros += '0';
            }
            str_val = zeros + str_val;
            total_digits = str_val.length();
        }

        // Вставляем точку
        int dot_pos = total_digits - divisor_power;
        result = str_val.substring(0, dot_pos) + "." + str_val.substring(dot_pos);

        // Удаляем trailing zeros
        while (result.length() > 0 && result[result.length() - 1] == '0') {
            result.remove(result.length() - 1);
        }
        if (result.length() > 0 && result[result.length() - 1] == '.') {
            result.remove(result.length() - 1);
        }
    }

    // Добавляем полушарие
    char hem = getHemisphere();
    if (with_hemisphere && hem != '\0') {
        result += hem;
    }
    else if (value < 0 && hem == '\0') {
        result = "-" + result;
    }

    return result;
}

// Сериализация в байт-массив
void Coords::toByteArray(uint8_t* buffer) const {
    buffer[0] = value & 0xFF;
    buffer[1] = (value >> 8) & 0xFF;
    buffer[2] = (value >> 16) & 0xFF;
    buffer[3] = (value >> 24) & 0xFF;
    buffer[4] = flags;
}

// Десериализация из байт-массива
Coords Coords::fromByteArray(const uint8_t* buffer) {
    int32_t val = (static_cast<int32_t>(buffer[3]) << 24) |
        (static_cast<int32_t>(buffer[2]) << 16) |
        (static_cast<int32_t>(buffer[1]) << 8) |
        static_cast<int32_t>(buffer[0]);

    Coords coord;
    coord.value = val;
    coord.flags = buffer[4];
    coord.validateRange();

    return coord;
}

// Валидация диапазона
void Coords::validateRange() const {
    double coord_value = abs(toDouble());

    if (isLongitude()) {
        if (coord_value > 180.0) {
            // Автокоррекция долготы
            const_cast<Coords*>(this)->value = 180 * getDivisor();
        }
    }
    else {
        if (coord_value > 90.0) {
            // Автокоррекция широты
            const_cast<Coords*>(this)->value = 90 * getDivisor();
        }
    }
}

// Операторы сравнения
bool Coords::operator==(const Coords& other) const {
    uint64_t common_divisor = getDivisor() * other.getDivisor();
    int64_t this_val = static_cast<int64_t>(value) * other.getDivisor();
    int64_t other_val = static_cast<int64_t>(other.value) * getDivisor();

    return this_val == other_val && flags == other.flags;
}

bool Coords::operator!=(const Coords& other) const {
    return !(*this == other);
}

// Вспомогательные методы
uint8_t Coords::getDivisorPowerFromValue(uint64_t divisor) {
    for (uint8_t i = 0; i < 16; ++i) {
        if (PREDEFINED_DIVISORS[i] == divisor) {
            return i;
        }
    }
    return 0; // По умолчанию
}

void Coords::parseString(const String& str, char& hemisphere, String& num_str) const {
    num_str = str;
    hemisphere = '\0';

    if (str.length() > 0) {
        char last_char = toupper(str[str.length() - 1]);
        if (last_char == 'N' || last_char == 'S' || last_char == 'E' || last_char == 'W') {
            hemisphere = last_char;
            num_str = str.substring(0, str.length() - 1);
        }
    }
}