#include <Wire.h> 
#include <LiquidCrystal_I2C.h> 
#include <Servo.h> 

// Инициализация экрана по шине I2C (Адрес 0х27, 16 знаков в строке, 2 строки)
LiquidCrystal_I2C lcd(0x27, 16, 2); 

// Создаем объект сервопривода
Servo barrierServo; 

// Назначение аппаратных портов для ультразвуковых интерфейсов
const int trigIn = 9;   
const int echoIn = 10;   
const int trigOut = 4;  
const int echoOut = 5;  

// Назначение порта для сервомотора
const int servoPin = 11; 

// Константные параметры конфигурации парковочной зоны
const int MAX_SPACES = 5;       // Полная вместимость макета парковки 
const int THRESHOLD_DIST = 15;  // Порог срабатывания ультразвукового луча (в см)

// Константы положений шлагбаума (в градусах)
const int SERVO_CLOSED = 0;     // Шлагбаум закрыт
const int SERVO_OPEN = 90;      // Шлагбаум открыт

// Переменные оперативного мониторинга и флагов состояний
int carCount = 0;           // Количество занятых парковочных мест 
bool isCarInZone = false;   // Логический флаг присутствия на линии въезда 
bool isCarOutZone = false;  // Логический флаг присутствия на линии выезда 

// Программный подмодуль измерения дистанции (с защитой от циклического зависания)
int getDistance(int trigPin, int echoPin) { 
  digitalWrite(trigPin, LOW); 
  delayMicroseconds(2); 
  digitalWrite(trigPin, HIGH); 
  delayMicroseconds(10); 
  digitalWrite(trigPin, LOW); 
  
  long duration = pulseIn(echoPin, HIGH, 30000); 
  if (duration == 0) return 999; 
  
  return duration * 0.0343 / 2; 
}

// Программный подмодуль обновления информации на LCD дисплее
void updateDisplay() { 
  int freeSpaces = MAX_SPACES - carCount; 
  lcd.clear(); 
  
  lcd.setCursor(0, 0); 
  lcd.print("Free Places: "); 
  lcd.print(freeSpaces); 
  
  lcd.setCursor(0, 1); 
  if (freeSpaces == 0) { 
    lcd.print(" PARKING FULL "); 
  } else { 
    lcd.print("Occupied: "); 
    lcd.print(carCount); 
  }
}

void setup() { 
  pinMode(trigIn, OUTPUT); 
  pinMode(trigOut, OUTPUT); 
  pinMode(echoIn, INPUT); 
  pinMode(echoOut, INPUT); 
  
  // Инициализация сервомотора и установка его в закрытое состояние
  barrierServo.attach(servoPin); 
  barrierServo.write(SERVO_CLOSED); 
  
  lcd.init(); 
  lcd.backlight(); 
  updateDisplay(); 
}

void loop() { 
  // Запрос текущих показаний с датчиков
  int distIn = getDistance(trigIn, echoIn); 
  int distOut = getDistance(trigOut, echoOut); 
  
  // УПРАВЛЯЮЩИЙ БЛОК ВЪЕЗДА (IN) 
  if (distIn < THRESHOLD_DIST && !isCarInZone) { 
    isCarInZone = true; // Активация триггерной блокировки въезда
    
    if (carCount < MAX_SPACES) { 
      carCount++; 
      updateDisplay(); 
      barrierServo.write(SERVO_OPEN); // ОТКРЫВАЕМ шлагбаум
    }
  } 
  else if (distIn >= THRESHOLD_DIST && isCarInZone) { 
    isCarInZone = false; // Снятие блокировки въезда
    
    // Проверяем, свободен ли выезд, чтобы не закрыть шлагбаум перед другой машиной
    if (distOut >= THRESHOLD_DIST) {
      delay(1500); // Ждем 1.5 секунды, пока машина проедет вглубь парковки
      barrierServo.write(SERVO_CLOSED); // ЗАКРЫВАЕМ шлагбаум
    }
  }

  // УПРАВЛЯЮЩИЙ БЛОК ВЫЕЗДА (OUT) 
  if (distOut < THRESHOLD_DIST && !isCarOutZone) { 
    isCarOutZone = true; // Активация триггерной блокировки выезда
    
    if (carCount > 0) { 
      carCount--; 
      updateDisplay(); 
      barrierServo.write(SERVO_OPEN); // ОТКРЫВАЕМ шлагбаум
    }
  } 
  else if (distOut >= THRESHOLD_DIST && isCarOutZone) { 
    isCarOutZone = false; // Снятие блокировки выезда
    
    // Проверяем, свободен ли въезд
    if (distIn >= THRESHOLD_DIST) {
      delay(1500); // Ждем 1.5 секунды, пока машина уедет за пределы парковки
      barrierServo.write(SERVO_CLOSED); // ЗАКРЫВАЕМ шлагбаум
    }
  }
  
  delay(50); // Защита от наложения ультразвуковых эхо-волн
}
