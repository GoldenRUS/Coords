#ifndef COORDS_H
#define COORDS_H

#include <Arduino.h>
#include <stdint.h>

class Coords {
private:
    int32_t value;          // Значение координаты
    uint8_t flags;          // Флаги: 4 старших бита - делитель, 2 младших - полушарие, 1 бит - тип координаты

    // Маски для флагов
    static const uint8_t DIVISOR_MASK = 0xF0;    // 4 старших бита (11110000)
    static const uint8_t HEMISPHERE_MASK = 0x03; // 2 младших бита (00000011)
    static const uint8_t TYPE_MASK = 0x04;       // 3-й бит (00000100)
    static const uint8_t DIVISOR_SHIFT = 4;

    // Предопределенные делители (10^0 до 10^15)
    static const uint64_t PREDEFINED_DIVISORS[16];

public:
    // Конструкторы
    Coords();
    Coords(int32_t val, uint8_t div_power, char hem = '\0', bool is_long = false);
    Coords(const String& str, bool is_long = false);
    Coords(double dbl_val, char hem = '\0', bool is_long = false);

    // Методы доступа
    int32_t getValue() const;
    uint64_t getDivisor() const;
    uint8_t getDivisorPower() const;
    char getHemisphere() const;
    bool isLongitude() const;

    void setDivisorPower(uint8_t power);
    void setHemisphere(char hem);
    void setIsLongitude(bool is_long);

    // Преобразования
    double toDouble() const;
    String toString(bool with_hemisphere = true) const;

    // Сериализация
    void toByteArray(uint8_t* buffer) const;
    static Coords fromByteArray(const uint8_t* buffer);

    // Валидация
    void validateRange() const;

    // Операторы сравнения
    bool operator==(const Coords& other) const;
    bool operator!=(const Coords& other) const;

private:
    // Вспомогательные методы
    static uint8_t getDivisorPowerFromValue(uint64_t divisor);
    void parseString(const String& str, char& hemisphere, String& num_str) const;
};

#endif