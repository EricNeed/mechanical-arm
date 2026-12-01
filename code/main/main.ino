// #include "screen.h"
#include <ESP32Servo.h>

#ifdef U8X8_HAVE_HW_SPI
#include <SPI.h>
#endif
#include <Wire.h>

//Brown: Ground, Red: Vcc, Yellow: pin 4
Servo myservo;
constexpr uint8_t SERVO_PIN = 4;

constexpr uint8_t I2C_SDA = 1;
constexpr uint8_t I2C_SCL = 2;

void setup(void) {
  Wire.begin(I2C_SDA, I2C_SCL);

  //Servo initialization
  ESP32PWM::allocateTimer(0);
  myservo.setPeriodHertz(50);// Standard 50hz servo
  myservo.attach(SERVO_PIN);

  //button:
  pinMode(5, INPUT_PULLUP);

  //outpu initial
  Serial.begin(9800);

  //turn on u8g2 if used
#ifdef USE_U8G2
  u8g2.begin();
#endif
}

constexpr uint8_t maxAngle = 180;
constexpr uint8_t minAngle = 0;
uint8_t rotation = 0;
bool isClockwise = true;

bool rotate = true;
bool is_pressed = false;

void loop(void) {
  //tick u8g2
#ifdef USE_U8G2
  tickU8G2(rotation);
#endif

  if(!digitalRead(5) && !is_pressed){
    is_pressed = true;
    rotate = !rotate;
  }else{
    is_pressed = false;
  }

  Serial.println("is_pressed" + is_pressed);

  

  rotation += isClockwise? 1:-1;
  if(rotation >= maxAngle || rotation <= minAngle){
    isClockwise = !isClockwise;
  }

  if(!rotate){
    rotation = 0;
    return;
  }
  
  myservo.write(rotation);
  Serial.println(rotation);
  delay(10);  
}
