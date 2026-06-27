#include <SoftwareSerial.class> // Позволяет использовать любые пины как RX/TX

SoftwareSerial sensorSerial(2, 3);
// Объявляем пины для подключения датчика
const int analogPin = A0;  // Аналоговый выход датчика
const int digitalPin = 2;  // Цифровой выход датчика
const int ledPin = 3;     // Встроенный светодиод на плате Arduino

void setup() {
  // Инициализируем последовательный порт для вывода данных на экран
  Serial.begin(9600);
  
  // Настраиваем режимы работы пинов
  pinMode(digitalPin, INPUT); // Пин датчика работает на вход
  pinMode(ledPin, OUTPUT);    // Пин светодиода работает на выход
  
  Serial.println("--- Датчик LM393 готов к работе ---");
}

void loop() {
  // 1. Чтение аналогового значения (0-1023)
  int analogValue = analogRead(analogPin);
  
  // 2. Чтение цифрового значения (0 или 1)
  int digitalValue = digitalRead(digitalPin);
  
  // Выводим данные в Монитор порта
  Serial.print("Analog val: ");
  Serial.print(analogValue);
  Serial.print(" | Digital val: ");
  Serial.println(digitalValue);
  
  // Логика управления светодиодом по цифровому сигналу.
  // Обычно при ТЕМНОТЕ на цифровом выходе LM393 появляется HIGH.
  if (digitalValue == HIGH) {
    digitalWrite(ledPin, HIGH); // Включаем светодиод (наступила темнота)
  } else {
    digitalWrite(ledPin, LOW);  // Выключаем светодиод (достаточно светло)
  }
  
  // Небольшая задержка, чтобы данные в порту не бежали слишком быстро
  delay(500);
}
