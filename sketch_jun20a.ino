const int IR_PIN = 2;   
const int LED_PIN = 13; 

const unsigned long LIGHT_ON_TIME = 5000; 
unsigned long lastMotionTime = 0; 
bool isLightOn = false;   

void setup() {
  pinMode(IR_PIN, INPUT);    
  pinMode(LED_PIN, OUTPUT);  
  digitalWrite(LED_PIN, LOW); 
  
  Serial.begin(9600); // Запускаем монитор порта для отладки
  Serial.println("Система запущена!");
}

void loop() {
  int sensorValue = digitalRead(IR_PIN);
  
  // Выводим значение датчика в компьютер, чтобы увидеть HIGH там или LOW
  Serial.print("Значение на пине 2: ");
  Serial.println(sensorValue);

  // Проверяем с учетом инверсии (LOW = машина тут)
  if (sensorValue == LOW) { 
    digitalWrite(LED_PIN, HIGH); 
    if (!isLightOn) {
      Serial.println("-> Машина ОБНАРУЖЕНА! Включаю свет.");
    }
    isLightOn = true;            
    lastMotionTime = millis();   
  } else {
    if (isLightOn && (millis() - lastMotionTime >= LIGHT_ON_TIME)) {
      digitalWrite(LED_PIN, LOW); 
      Serial.println("-> Время вышло. Выключаю свет.");
      isLightOn = false;          
    }
  }
  
  delay(200); // Небольшая задержка, чтобы текст в мониторе порта не бежал слишком быстро
}
