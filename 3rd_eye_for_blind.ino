#include <SoftwareSerial.h>
#include <DFRobotDFPlayerMini.h>

// Pin Configurations
const int trigPin = 2;
const int echoPin = 3;
const int rxPin = 10; // Connect to TX of DFPlayer (with 1k resistor)
const int txPin = 11; // Connect to RX of DFPlayer (with 1k resistor)

// System Variables & Thresholds
const int alertDistance = 40;  // 40 cm par alert play hoga
const int resetDistance = 50;  // 50 cm par wapis safe state jayega (Hysteresis)

SoftwareSerial mySoftwareSerial(rxPin, txPin);
DFRobotDFPlayerMini myDFPlayer;

// State Machine Flags
bool isAlerting = false;
unsigned long lastCheckTime = 0;
const int checkInterval = 100; // Sensor reading interval (100 milliseconds)

void setup() {
  Serial.begin(9600);
  mySoftwareSerial.begin(9600);
  
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  Serial.println("System Initializing...");

  // DFPlayer Mini initialization
  if (!myDFPlayer.begin(mySoftwareSerial)) {
    Serial.println("ERROR: DFPlayer not found. Check TX/RX wiring or SD Card.");
    while (true); // System hold ho jayega agar module connect nahi hua
  }
  
  // WARNING: Volume ko 20 se uper mat le jana warna 9V battery drop mar jayegi
  myDFPlayer.volume(30); 
  Serial.println("DFPlayer Ready.");
}

void loop() {
  // Non-blocking timer: Arduino ko freez hone se bachaane ke liye
  if (millis() - lastCheckTime >= checkInterval) {
    lastCheckTime = millis();
    
    long duration, distance;
    
    // Sensor Trigger
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);
    
    // Timeout set karna zaroori hai (30000 = 30ms). 
    // Iske bina agar saamne koi obstacle nahi hoga, to system 1 second ke liye hang ho jayega.
    duration = pulseIn(echoPin, HIGH, 30000); 
    
    // Distance calculation
    distance = duration * 0.034 / 2;

    // Agar sensor out of range ho ya timeout ho
    if (distance == 0) {
      return; 
    }

    Serial.print("Distance: ");
    Serial.println(distance);

    // STATE MACHINE LOGIC: 
    // Alert sirf tab chalega jab obstacle 40cm se kam ho aur pehle se alert na chal raha ho
    if (distance <= alertDistance && !isAlerting) {
      isAlerting = true;
      myDFPlayer.play(1); // SD Card ke track 0001.mp3 ko play karega
      Serial.println("Obstacle Detected - Playing Audio");
    } 
    // Hysteresis: Jab distance 90cm se zyada ho jaye, tab system reset hoga
    else if (distance > resetDistance && isAlerting) {
      isAlerting = false;
      Serial.println("Path Clear - Resetting State");
    }
  }
}