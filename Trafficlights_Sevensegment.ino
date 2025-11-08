#include <Servo.h>

// Pin setup
#define TRIG 5
#define ECHO 6

#define RED 2
#define YELLOW 3
#define GREEN 4
#define BUZZER 7

#define SERVO_PIN 9

// 7-segment segments: a,b,c,d,e,f,g
int segPins[7] = {8, 10, 11, 12, 13, A0, A1};

// Common cathode digits for 0–9
int digits[10][7] = {
  {1,1,1,1,1,1,0}, // 0
  {0,1,1,0,0,0,0}, // 1
  {1,1,0,1,1,0,1}, // 2
  {1,1,1,1,0,0,1}, // 3
  {0,1,1,0,0,1,1}, // 4
  {1,0,1,1,0,1,1}, // 5
  {1,0,1,1,1,1,1}, // 6
  {1,1,1,0,0,0,0}, // 7
  {1,1,1,1,1,1,1}, // 8
  {1,1,1,1,0,1,1}  // 9
};

Servo gate;

// Function to display digit on 7-segment
void showDigit(int n) {
  for (int i = 0; i < 7; i++)
    digitalWrite(segPins[i], digits[n][i]);
}

// Distance function
long readDistance() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long duration = pulseIn(ECHO, HIGH);
  return duration * 0.034 / 2;
}

void setup() {
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  
  pinMode(RED, OUTPUT);
  pinMode(YELLOW, OUTPUT);
  pinMode(GREEN, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  for (int i = 0; i < 7; i++)
    pinMode(segPins[i], OUTPUT);

  gate.attach(SERVO_PIN);
  gate.write(90); // open position

  Serial.begin(9600);
}

void loop() {
  long dist = readDistance();
  Serial.print("Distance: ");
  Serial.println(dist);

  // Normal: Green ON
  digitalWrite(GREEN, HIGH);
  digitalWrite(RED, LOW);
  digitalWrite(YELLOW, LOW);
  gate.write(90); // open
  delay(500);

  if (dist < 20) { // pedestrian detected
    digitalWrite(GREEN, LOW);
    digitalWrite(YELLOW, HIGH);
    delay(5000);

    digitalWrite(YELLOW, LOW);
    digitalWrite(RED, HIGH);
    gate.write(0); // close gate

    // Countdown (e.g. 9 to 0)
    for (int i = 9; i >= 0; i--) {
      showDigit(i);
      tone(BUZZER, 1000, 300);
      delay(1000);
    }

    // End of pedestrian phase
    noTone(BUZZER);
    digitalWrite(RED, LOW);
    gate.write(90); // reopen
    digitalWrite(GREEN, HIGH);
  }
}
