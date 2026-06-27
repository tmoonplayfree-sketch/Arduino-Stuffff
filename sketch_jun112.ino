#include <Servo.h>

const int trigPin = 9;
const int echoPin = 10;
const int servoPin = 11;

Servo barrierServo; 

long duration;
int distance;

const int closeAngle = 0;   
const int openAngle = 90;   
const int targetDistance = 15; 

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  barrierServo.attach(servoPin);
  barrierServo.write(closeAngle);
  Serial.begin(9600);
  
}

void loop() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  // Добавили таймаут 25000 мкс (ограничение расстояния примерно до 4 метров)
  duration = pulseIn(echoPin, HIGH, 25000); 
  
  distance = duration * 0.034 / 2;
  
  // Выводим информацию в Монитор порта
  if (distance == 0) {
    Serial.println("Error: Echo lost (0 cm)");
  } else {
    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println(" cm");
  }
  
  // ИСПРАВЛЕННОЕ УСЛОВИЕ: Шлагбаум откроется ТОЛЬКО если расстояние БОЛЬШЕ 0 и МЕНЬШЕ 15.
  // Теперь случайный ноль (ошибка) не вызовет ложного открытия!
  if (distance > 0 && distance <= targetDistance) {
    barrierServo.write(openAngle); 
    delay(3000); // Держим открытым
  } else {
    barrierServo.write(closeAngle); 
  }
  
  delay(250); // Увеличили паузу между опросами для стабильности
  }
