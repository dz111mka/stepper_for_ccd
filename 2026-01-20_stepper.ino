const int dirPin = 3;
const int stepPin = 2;
const int dirPin2 = 4;
const int stepPin2 = 5;

const int stepsPerRevolution = 200;
const float degreesPerStep = 1.8;
const float stepsPerDegree = 200.0 / 360.0;

long currentSteps1 = 0;
long currentSteps2 = 0;

// Скорость вращения (микросекунды)
const int stepDelay = 1000;  // Регулируйте скорость здесь

void setup() {
  pinMode(stepPin, OUTPUT);
  pinMode(dirPin, OUTPUT);
  pinMode(stepPin2, OUTPUT);
  pinMode(dirPin2, OUTPUT);
  
  Serial.begin(9600);
  Serial.println("=== Система управления шаговыми двигателями ===");
  
  delay(1000);
  goToReflectionPosition();
}

void loop() {
  if (Serial.available() > 0) {
    String input = Serial.readStringUntil('\n');
    input.trim();
    if (input.length() > 0) {
      int value = input.toInt();
      if (value != 0 || input == "0") {
        moveRelative(value);
      } else {
        Serial.println("Ошибка: введите целое число");
      }
    }
  }
}

void goToReflectionPosition() {
  Serial.println("→ Установка начального положения");
  
  int targetDeg1 = 90;
  int targetDeg2 = 135;

  long steps1 = round(targetDeg1 * stepsPerDegree);
  long steps2 = round(targetDeg2 * stepsPerDegree);

  rotateMotorsSteps(steps1, steps2);

  currentSteps1 = 0;
  currentSteps2 = 0;

  Serial.println("Готово: система готова к работе");
}

void moveRelative(int n) {
  float deg1 = 2.0 * n;
  float deg2 = 1.0 * n;

  long steps1 = round(deg1 * stepsPerDegree);
  long steps2 = round(deg2 * stepsPerDegree);

  Serial.print("→ Перемещение: N=");
  Serial.print(n);
  Serial.print(" → М1: ");
  Serial.print(deg1);
  Serial.print("°, М2: ");
  Serial.print(deg2);
  Serial.println("°");

  rotateMotorsSteps(steps1, steps2);

  currentSteps1 += steps1;
  currentSteps2 += steps2;

  Serial.println("Готово");
}

// ПРОСТАЯ функция вращения с постоянной скоростью
void rotateMotorsSteps(long steps1, long steps2) {
  long totalSteps = max(abs(steps1), abs(steps2));
  if (totalSteps == 0) return;

  // Установка направления
  digitalWrite(dirPin, steps1 >= 0 ? HIGH : LOW);
  digitalWrite(dirPin2, steps2 >= 0 ? HIGH : LOW);

  steps1 = abs(steps1);
  steps2 = abs(steps2);

  // Простое вращение с постоянной скоростью
  for (long i = 0; i < totalSteps; i++) {
    // Выполняем шаг
    if (i < steps1) digitalWrite(stepPin, HIGH);
    if (i < steps2) digitalWrite(stepPin2, HIGH);
    
    delayMicroseconds(stepDelay);
    
    if (i < steps1) digitalWrite(stepPin, LOW);
    if (i < steps2) digitalWrite(stepPin2, LOW);
    
    delayMicroseconds(stepDelay);
  }
}
