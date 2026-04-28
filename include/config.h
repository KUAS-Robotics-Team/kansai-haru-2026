#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

#define canInt 35 // CAN INTERRUPT POIN
#define canCs 27 //CHIP SELECT FOR PURPLE PCB
#define buzzerPin 15 //BUZZER PIN FOR PURPLE PCB
#define maxSpeed 8000         //maximum is 16000, 

// servo outputs for Yagura lift
#define LEFT_SERVO_PIN 25
#define RIGHT_SERVO_PIN 33

const float kP = 0.5;  
const float kI = 0.01; 
const float kD = 0.05;  


#endif 
