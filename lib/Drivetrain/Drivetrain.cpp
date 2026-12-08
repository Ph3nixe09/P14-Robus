#include <LibRobus.h>
#include <Arduino.h>

// Global variables
int last_left = 0;
int last_right = 0; 

// Pins
extern const int GREEN_DETECT_PIN = 48;
extern const int RED_DETECT_PIN = 49;
extern const int U1_PIN = A7;//A7  
extern const int U2_PIN = A8;//A8 
extern const int U3_PIN = A9;//A9 

const int U1_Left_PIN = A4;//A4
const int U2_Left_PIN = A5;//A5
const int U3_Left_PIN = A6;//A6

const int U1_Right_PIN = A10;//A10
const int U2_Right_PIN = A11;//A11
const int U3_Right_PIN = A12;//A12
//U1 = fil vert
//U2 = fil blanc
//U3 = fil gris 
//left captor = tape vert
//mid captor = tape bleu
//right captor = tape jaune

// Timer
long drive_start_time;
long drive_timer_duration;

void startDriveTimer(long duration = 200) { // temps en millis
    drive_start_time = millis();
    drive_timer_duration = duration;
}

// Buzzer
void beep(int count){
  for(int i=0;i<count;i++){
    AX_BuzzerON();
    delay(100);
    AX_BuzzerOFF();
    delay(100);  
  }
  delay(400);
}

// Bumbers
bool getBumberRear() {
  return ROBUS_IsBumper(3);
}

bool getBumberFront() {
  return ROBUS_IsBumper(2);
}

bool getBumberLeft() {
  return ROBUS_IsBumper(0);
}

bool getBumberRight() {
  return ROBUS_IsBumper(1);
}

bool getBumberAny() {
  return getBumberRear() || getBumberFront() || getBumberLeft() || getBumberRight();
}


// Motors
bool stop() { // MUST TEST
  MOTOR_SetSpeed(RIGHT, 0);
  MOTOR_SetSpeed(LEFT, 0);

  long delta = millis() - drive_start_time;

  if (delta > drive_timer_duration) {
      return true; // retourne True si le temps est atteint
  } else {
      return false;
  }
};

// Meme vitesse pour les deux moteurs
void move(float speed, bool backwards = false) { // Ajouter True si en arrière
  if (backwards) {
    speed*=-1;
  };
  MOTOR_SetSpeed(RIGHT, speed);
  MOTOR_SetSpeed(LEFT, speed);
};

void spinRight(float speed) {
  MOTOR_SetSpeed(RIGHT, -speed);
  MOTOR_SetSpeed(LEFT, speed);
};

void spinLeft(float speed) {
  MOTOR_SetSpeed(RIGHT, speed);
  MOTOR_SetSpeed(LEFT, -speed);
};

void moveIndependant(float speed_left, float speed_right) {
  MOTOR_SetSpeed(LEFT, speed_left);
  MOTOR_SetSpeed(RIGHT, speed_right);
}

// Encoders
// Les encodeurs retourne 64 pulses par tours
// Reducteur de 50:1, donc 3200 pulses par tours
// Les roues ont une circonference de 3 pouces
int getEncoderLeft() {
  return ENCODER_Read(0);
}

int 
getEncoderRight() {
  return ENCODER_Read(1);
}

int getResetEncoderLeft() {
  return ENCODER_ReadReset(0);
}

int getResetEncoderRight() {
  return ENCODER_ReadReset(1);
}

void resetEncoderLeft() {
  ENCODER_Reset(0);
}

void resetEncoderRight() {
  ENCODER_Reset(1);
}

void ResetEncoderAll() {
  ENCODER_Reset(0);
  ENCODER_Reset(1);
  last_right = 0;
  last_left = 0;
}

// objectDetection
//Pin 0
int getIRFront() {
  return ROBUS_ReadIR(0);
}
//Pin 1
int getIRRight() {
  return ROBUS_ReadIR(1);
}

bool detectWallFront(int distance = 275) {
    Serial.println(getIRFront());
  return getIRFront() > distance;
}

bool detectWallRight() {
    Serial.println(getIRFront());
  return getIRRight() > 300;
}

// line follower
//les fonctions retournent true si une ligne noir est détectée

//CENTRAL LINE FOLLOWER
bool getLineRight() {
  int read = analogRead(U1_PIN);
  //Serial.println(read);
  if (read >= 750){ //seuil pour local 4ieme : 800
    return true;}
  else {
    return false;}
}

bool getLineMid() {
  int read = analogRead(U2_PIN);
  //Serial.println(read);
  if (read >= 600){//seuil pour local 4ieme : 850
    return true;}
  else {
    return false;}
}

bool getLineLeft() {
  int read = analogRead(U3_PIN);
  //Serial.println(read);
  if (read >= 750){ //seuil pour local 4ieme : 850
    return true;}
  else {
    return false;}
}
//LEFT LINE FOLLOWER
bool getLineRight_R() {
  int read = analogRead(U1_Left_PIN);
  //Serial.println(read);
  if (read >= 700){//seuil pour local 4ieme : 800
    return true;}
  else {
    return false;}
}

bool getLineMid_R() {
  int read = analogRead(U2_Left_PIN);
  //Serial.println(read);
  if (read >= 635){//seuil pour local 4ieme : 820
    return true;}
  else {
    return false;}
}

bool getLineLeft_R() {
  int read = analogRead(U3_Left_PIN);
  //Serial.println(read);
  if (read >= 650){//seuil pour local 4ieme : 800
    return true;}
  else {
    return false;}
}

//RIGHT LINE FOLLOWER
bool getLineRight_L() {
  int read = analogRead(U1_Right_PIN);
  //Serial.println(read);
  if (read >= 800){//seuil pour local 4ieme : 800
    return true;}
  else {
    return false;}
}

bool getLineMid_L() {
  int read = analogRead(U2_Right_PIN);
  //Serial.println(read);
  if (read >= 800){//seuil pour local 4ieme : 450
    return true;}
  else {
    return false;}
}

bool getLineLeft_L() {
  int read = analogRead(U3_Right_PIN);
  //Serial.println(read);
  if (read >= 730){//seuil pour local 4ieme : 570
    return true;}
  else {
    return false;}
}

/*void testLineSensor() {
   Serial.print("Left :");
   Serial.println(getLineLeft());
   Serial.print("Middle :");
   Serial.println(getLineMid());
   Serial.print("Right :");
   Serial.println(getLineRight());

    Serial.print("L Left :");
    Serial.println(getLineLeft_L()); 
    Serial.print("L Middle :");
    Serial.println(getLineMid_L());
    Serial.print("L Right :");
    Serial.println(getLineRight_L()); 

    Serial.print("R Left :");
    Serial.println(getLineLeft_R());
    Serial.print("R Middle :");
    Serial.println(getLineMid_R());
    Serial.print("R Right :");
    Serial.println(getLineRight_R());
  delay(1000);
}
*/

// Init
void drivetrainInit() {
  pinMode(GREEN_DETECT_PIN, INPUT);
  pinMode(RED_DETECT_PIN, INPUT);
  pinMode(U1_PIN, INPUT);
  pinMode(U2_PIN, INPUT);
  pinMode(U3_PIN, INPUT);
  pinMode(U1_Left_PIN, INPUT);
  pinMode(U2_Left_PIN, INPUT);
  pinMode(U3_Left_PIN, INPUT);
  pinMode(U1_Right_PIN, INPUT);
  pinMode(U2_Right_PIN, INPUT);
  pinMode(U3_Right_PIN, INPUT);
}

