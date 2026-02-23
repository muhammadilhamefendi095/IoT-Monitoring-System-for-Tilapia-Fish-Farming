#include <LiquidCrystal_I2C.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <ESP32Servo.h>

// Pin konfigurasi
const int oneWireBus = 4;      // Pin data sensor suhu DS18B20
const int turbidityPin = 34;   // Pin analog sensor kekeruhan
const int trigPin = 13;        // Pin TRIG sensor HC-SR04
const int echoPin = 12;        // Pin ECHO sensor HC-SR04
const int phPin = 35;          // Pin digital sensor pH
const int servoPin1 = 14;      // Pin untuk servo 1 (misalnya untuk pH)
const int servoPin2 = 27;      // Pin untuk servo 2 (misalnya untuk aktuator lain)

// Inisialisasi OneWire, DallasTemperature, dan Servo
OneWire oneWire(oneWireBus);
DallasTemperature sensors(&oneWire);
LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo servo1;
Servo servo2;

void setup() {
  // Inisialisasi komunikasi serial
  Serial.begin(115200);

  // Inisialisasi sensor suhu
  sensors.begin();

  // Inisialisasi pin sensor ultrasonik
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  // Inisialisasi servomotor
  servo1.attach(servoPin1);
  servo2.attach(servoPin2);
}

void loop() {
  // Membaca suhu dari sensor DS18B20
  sensors.requestTemperatures();
  float temperature = sensors.getTempCByIndex(0);
  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" °C");

  // Membaca nilai kekeruhan dari sensor turbidity
  int turbidityValue = analogRead(turbidityPin);
  Serial.print("Turbidity Value: ");
  Serial.println(turbidityValue);

  // Membaca jarak dari sensor ultrasonik
  long duration, distance;
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  duration = pulseIn(echoPin, HIGH);
  distance = duration * 0.034 / 2;
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // Membaca nilai pH dari sensor pH
  int phValue = digitalRead(phPin); // Baca nilai digital dari sensor pH
  float ph = map(phValue, 0, 1023, 0, 14); // Konversi nilai digital ke rentang pH (0-14)
  Serial.print("pH Value: ");
  Serial.println(ph);

  // Kontrol servomotor berdasarkan nilai pH
  if (ph < 7.0) {
    servo1.write(180); // Putar servo1 ke posisi tertentu untuk menangani pH
  } else {
    servo1.write(0); // Putar servo1 ke posisi lain untuk menangani pH
  }

  // Kontrol aktuator berdasarkan ketinggian air (distance)
  if (distance < 10) {
    servo2.write(180); // Putar servo2 ke posisi tertentu jika ketinggian air terlalu rendah
  } else if (distance > 30) {
    servo2.write(0); // Putar servo2 ke posisi lain jika ketinggian air terlalu tinggi
  }

  // Tampilkan nilai yang dikirimkan ke servomotor
  Serial.print("Servo1 Position: ");
  Serial.println(servo1.read());
  Serial.print("Servo2 Position: ");
  Serial.println(servo2.read());

  // Penundaan sebelum pembacaan berikutnya
  delay(2000);
}
