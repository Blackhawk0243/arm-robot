#include <Arduino.h>

#define REMOTEXY_MODE__WIFI_POINT

#include <ESP8266WiFi.h>
#include <Servo.h>

#define REMOTEXY_WIFI_SSID "arm"
#define REMOTEXY_WIFI_PASSWORD "12345678"
#define REMOTEXY_SERVER_PORT 6377


#include <RemoteXY.h>

#pragma pack(push, 1)  
uint8_t const PROGMEM RemoteXY_CONF_PROGMEM[] =
  { 255,6,0,0,0,67,0,19,0,0,0,0,78,2,106,200,200,84,1,1,
  4,0,5,208,45,143,143,17,32,48,48,32,2,26,190,5,13,55,143,143,
  136,32,49,49,32,2,26,31,1,249,12,57,57,26,4,24,24,0,1,31,
  0,1,57,10,57,57,148,4,24,24,0,134,31,0 };
  
struct {

  int8_t joystick_kiri_x;
  int8_t joystick_kiri_y;
  int8_t joystick_kanan_x;
  int8_t joystick_kanan_y;
  uint8_t capit;
  uint8_t lepas;

  uint8_t connect_flag;

} RemoteXY;   
#pragma pack(pop)
 
#define PIN_YAW   D1
#define PIN_PITCH D2
#define PIN_GRIP  D5

Servo servoYaw;
Servo servoPitch;
Servo servoGrip;

int angleYaw = 90;
int anglePitch = 90;
int angleGrip = 90;

void setup() 
{
  RemoteXY_Init (); 
  
  servoYaw.attach(PIN_YAW);
  servoPitch.attach(PIN_PITCH);
  servoGrip.attach(PIN_GRIP);

  servoYaw.write(90);
  servoPitch.write(90);
  servoGrip.write(90);
}

void loop() 
{ 
  RemoteXY_Handler ();
   
  angleYaw = map(RemoteXY.joystick_kanan_x, -100, 100, 0, 180);
  
  angleYaw = constrain(angleYaw, 0, 180);
  servoYaw.write(angleYaw);

  anglePitch = map(RemoteXY.joystick_kiri_y, -100, 100, 0, 180);
  
  anglePitch = constrain(anglePitch, 10, 170); 
  servoPitch.write(anglePitch);

  if (RemoteXY.capit != 0) {
    servoGrip.write(10); 
  }
  else if (RemoteXY.lepas != 0) {
    servoGrip.write(90); 
  }
  
  delay(10); 
}