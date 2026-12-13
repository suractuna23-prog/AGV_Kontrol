// Pin tanımlamaları
const int enA = 9;       // L293D Enable 1,2 (PWM hız pini)
const int in1 = 7;       // L293D Input 1
const int in2 = 8;       // L293D Input 2
const int startPin = 2;  // Başlat butonu
const int estopPin = 3;  // Acil Durdur butonu (Interrupt pini)
const int potPin = A0;   // Potansiyometre (Analog giriş)

// Motorun durumunu tutan değişken
volatile bool motorCalisiyor = false;

// Acil Durdur butonuna basıldığı anda çalışacak kesme (Interrupt) fonksiyonu
void acilDurdur() {
  motorCalisiyor = false;
  analogWrite(enA, 0);   // Motor gücünü anında kes
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
}

void setup() {
  pinMode(enA, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);

  pinMode(startPin, INPUT_PULLUP);
  pinMode(estopPin, INPUT_PULLUP);

  attachInterrupt(digitalPinToInterrupt(estopPin), acilDurdur, FALLING);

  acilDurdur();
}

void loop() {
  // Acil durdurma basılı tutuluyorsa motor başlamasın
  if (digitalRead(estopPin) == LOW) {
    motorCalisiyor = false;
  } 
  else if (digitalRead(startPin) == LOW) {
    motorCalisiyor = true;
  }

  // Duruma göre motoru sür veya durdur
  if (motorCalisiyor) {
    int potDegeri = analogRead(potPin);            // 0 - 1023 arası oku
    int motorHizi = map(potDegeri, 0, 1023, 0, 255); // 0 - 255 PWM'e çevir

    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);
    analogWrite(enA, motorHizi); // Ayarlanan hızda çalıştır
  } else {
    analogWrite(enA, 0);
    digitalWrite(in1, LOW);
    digitalWrite(in2, LOW);
  }
}
