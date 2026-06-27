#include <Wire.h> 
#include <LiquidCrystal_I2C.h>

// Инициализация дисплея. Адрес I2C обычно 0x27 или 0x3F. Размер 16х2.
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Определение пинов для 4-х датчиков HC-SR04
const int trigPins[4] = {2, 4, 6, 8};   // Пины Trig для датчиков 1, 2, 3, 4
const int echoPins[4] = {3, 5, 7, 9};   // Пины Echo для датчиков 1, 2, 3, 4

// Пороговое расстояние для вывода предупреждения (20 см)
const int distanceThreshold = 20;

void setup() {
  // Настройка пинов датчиков
  for (int i = 0; i < 4; i++) {
    pinMode(trigPins[i], OUTPUT);
    pinMode(echoPins[i], INPUT);
  }

  // Инициализация дисплея
  lcd.init();
  lcd.backlight(); // Включаем подсветку экрана
  
  // Приветственная надпись
  lcd.setCursor(2, 0); // Куpсор на 2 символ, 0 строка
  lcd.print("Parktronic");
  lcd.setCursor(4, 1); // Куpсор на 4 символ, 1 строка
  lcd.print("System");
  delay(2000);
  lcd.clear(); // Очищаем экран перед выводом данных
}

void loop() {
  int distances[4]; // Массив для хранения текущих расстояний
  bool alert = false; // Флаг опасного сближения

  // 1. Опрашиваем все 4 датчика
  for (int i = 0; i < 4; i++) {
    digitalWrite(trigPins[i], LOW);
    delayMicroseconds(2);
    digitalWrite(trigPins[i], HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPins[i], LOW);

    long duration = pulseIn(echoPins[i], HIGH, 30000);

    if (duration == 0) {
      distances[i] = 99; // Если объект слишком далеко, пишем максим. 99 см для компактности на экране
    } else {
      distances[i] = duration * 0.0343 / 2;
      if (distances[i] > 99) distances[i] = 99; // Ограничиваем двузначным числом, чтобы всё влезло
    }

    // Если хоть один датчик видит препятствие ближе 20 см (но не ошибку 0)
    if (distances[i] > 1 && distances[i] <= distanceThreshold) {
      alert = true;
    }
    delay(20); // Пауза против эхо-помех между датчиками
  }

  // 2. Вывод информации на дисплей
  // Первая строка: Датчики 1 и 2
  lcd.setCursor(0, 0);
  lcd.print("S1:");
  printFormattedDistance(distances[0]);
  
  lcd.setCursor(8, 0);
  lcd.print("S2:");
  printFormattedDistance(distances[1]);

  // Вторая строка: Датчики 3 и 4
  lcd.setCursor(0, 1);
  lcd.print("S3:");
  printFormattedDistance(distances[2]);
  
  lcd.setCursor(8, 1);
  lcd.print("S4:");
  printFormattedDistance(distances[3]);

  // 3. Индикация тревоги (мигающий восклицательный знак, если объект ближе 20 см)
  if (alert) {
    lcd.setCursor(15, 0); lcd.print("!");
    lcd.setCursor(15, 1); lcd.print("!");
  } else {
    lcd.setCursor(15, 0); lcd.print(" ");
    lcd.setCursor(15, 1); lcd.print(" ");
  }

  delay(200); // Обновление экрана 5 раз в секунду
}

// Вспомогательная функция для красивого вывода расстояния
// Если число однозначное (например, 5), она допишет пробел, чтобы текст не "плыл"
void printFormattedDistance(int dist) {
  if (dist < 10) {
    lcd.print(dist);
    lcd.print("cm ");
  } else {
    lcd.print(dist);
    lcd.print("cm");
  }
}
