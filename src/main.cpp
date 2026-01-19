#include <Arduino.h>
// --- BAGIAN CONFIG REMOTEXY (JANGAN DIUBAH) ---
// you can enable debug logging to Serial at 115200
//#define REMOTEXY__DEBUGLOG    

// RemoteXY select connection mode and include library 
#define REMOTEXY_MODE__WIFI_POINT

#include <ESP8266WiFi.h>
#include <Servo.h> // Menambahkan Library Servo

// RemoteXY connection settings 
#define REMOTEXY_WIFI_SSID "arm"
#define REMOTEXY_WIFI_PASSWORD "12345678"
#define REMOTEXY_SERVER_PORT 6377


#include <RemoteXY.h>

// RemoteXY GUI configuration  
#pragma pack(push, 1)  
uint8_t const PROGMEM RemoteXY_CONF_PROGMEM[] =   // 74 bytes V19 
  { 255,6,0,0,0,67,0,19,0,0,0,0,78,2,106,200,200,84,1,1,
  4,0,5,208,45,143,143,17,32,48,48,32,2,26,190,5,13,55,143,143,
  136,32,49,49,32,2,26,31,1,249,12,57,57,26,4,24,24,0,1,31,
  0,1,57,10,57,57,148,4,24,24,0,134,31,0 };
  
// this structure defines all the variables and events of your control interface 
struct {

    // input variables
  int8_t joystick_kiri_x; // from -100 to 100
  int8_t joystick_kiri_y; // from -100 to 100
  int8_t joystick_kanan_x; // from -100 to 100
  int8_t joystick_kanan_y; // from -100 to 100
  uint8_t capit; // =1 if button pressed, else =0, from 0 to 1
  uint8_t lepas; // =1 if button pressed, else =0, from 0 to 1

    // other variable
  uint8_t connect_flag;  // =1 if wire connected, else =0

} RemoteXY;   
#pragma pack(pop)
 
/////////////////////////////////////////////
//           END RemoteXY include          //
/////////////////////////////////////////////

// --- DEFINISI PIN DAN SERVO ---
#define PIN_YAW   D1  // Servo Putar Kanan-Kiri
#define PIN_PITCH D2  // Servo Angguk Atas-Bawah
#define PIN_GRIP  D5  // Servo Pencapit

Servo servoYaw;
Servo servoPitch;
Servo servoGrip;

// Variabel untuk menyimpan posisi sudut
int angleYaw = 90;
int anglePitch = 90;
int angleGrip = 90;

void setup() 
{
  RemoteXY_Init (); 
  
  // Attach Servo ke Pin yang ditentukan
  servoYaw.attach(PIN_YAW);
  servoPitch.attach(PIN_PITCH);
  servoGrip.attach(PIN_GRIP);

  // Set posisi awal (Parkir di tengah)
  servoYaw.write(90);
  servoPitch.write(90);
  servoGrip.write(90); // Posisi capit terbuka (sesuaikan nanti)
}

void loop() 
{ 
  RemoteXY_Handler (); // Memproses data dari HP
   
  // --- 1. KONTROL YAW (Joystick Kanan X) ---
  // RemoteXY mengirim nilai -100 s/d 100. Kita map ke 0 s/d 180 derajat.
  // Rumus: map(nilai, min_input, max_input, min_output, max_output)
  angleYaw = map(RemoteXY.joystick_kanan_x, -100, 100, 0, 180);
  
  // Batasi agar servo tidak rusak (Safety)
  angleYaw = constrain(angleYaw, 0, 180);
  servoYaw.write(angleYaw);


  // --- 2. KONTROL PITCH (Joystick Kiri Y) ---
  // Perhatikan: Joystick Y biasanya terbalik (Atas positif, Bawah negatif)
  // Kita map -100 s/d 100 ke 0 s/d 180
  anglePitch = map(RemoteXY.joystick_kiri_y, -100, 100, 0, 180);
  
  // Batasi Pitch agar tidak menabrak lantai/body robot
  anglePitch = constrain(anglePitch, 10, 170); 
  servoPitch.write(anglePitch);


  // --- 3. KONTROL CAPIT (Button) ---
  if (RemoteXY.capit != 0) {
    // Tombol CAPIT ditekan -> Menutup
    // Ubah nilai '10' jika capit terlalu rapat atau kurang rapat
    servoGrip.write(10); 
  }
  else if (RemoteXY.lepas != 0) {
    // Tombol LEPAS ditekan -> Membuka
    // Ubah nilai '90' sesuai bukaan maksimal capit anda
    servoGrip.write(90); 
  }
  
  // Delay kecil agar servo tidak 'jitter' (bergetar)
  // Jangan pakai delay() biasa, gunakan delay dari library jika perlu, 
  // tapi untuk servo delay(10) standar biasanya aman di loop.
  delay(10); 
}