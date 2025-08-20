#include <Coords.h>

void setup() {
    Serial.begin(9600);
    while (!Serial);
    
    Serial.println("=== Coords Library Basic Usage ===");
    
    // Создание из строки
    Coords lat1("65.12345N", false);
    Coords lon1("12.34567E", true);
    
    Serial.print("Широта: ");
    Serial.println(lat1.toString());
    Serial.print("Долгота: ");
    Serial.println(lon1.toString());
    
    // Сериализация
    uint8_t buffer[5];
    lat1.toByteArray(buffer);
    
    Serial.print("Размер данных: ");
    Serial.print(sizeof(buffer));
    Serial.println(" байт");
    
    // Десериализация
    Coords lat2 = Coords::fromByteArray(buffer);
    Serial.print("Восстановленная широта: ");
    Serial.println(lat2.toString());
    
    // Преобразование в double
    Serial.print("Как double: ");
    Serial.println(lat2.toDouble(), 8);
}

void loop() {
    // Nothing here
}