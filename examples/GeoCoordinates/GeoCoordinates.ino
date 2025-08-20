#include <Coords.h>

void setup() {
    Serial.begin(9600);
    while (!Serial);
    
    Serial.println("=== Geographic Coordinates Example ===");
    
    // Различные форматы координат
    Coords coordinates[] = {
        Coords("51.5074N", false),    // Лондон
        Coords("0.1278W", true),
        Coords("40.7128N", false),    // Нью-Йорк
        Coords("74.0060W", true),
        Coords("35.6762N", false),    // Токио
        Coords("139.6503E", true)
    };
    
    for (int i = 0; i < 6; i += 2) {
        Serial.print("Город: ");
        Serial.print(coordinates[i].toString());
        Serial.print(", ");
        Serial.println(coordinates[i+1].toString());
        
        Serial.print("Память: ");
        Serial.print(sizeof(coordinates[i]) + sizeof(coordinates[i+1]));
        Serial.println(" байт");
        Serial.println();
    }
}

void loop() {
    // Nothing here
}