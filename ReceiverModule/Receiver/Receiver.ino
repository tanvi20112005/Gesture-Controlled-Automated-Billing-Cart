/*
----------------------------------------------------------
Gesture-Controlled Smart Cart

Module      : Wireless Receiver
Board       : Arduino Nano

Description :
Receives gesture data from the transmitter using
NRF24L01 and controls the cart motors through the
L298N motor driver.

Author      : Tanvi Nandkumar Shinde
----------------------------------------------------------
*/

#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

RF24 radio(7, 8);          // CE, CSN

const byte address[6] = "00001";

//--------------------------------------------------
// Structure received from transmitter
//--------------------------------------------------

struct Data
{
  int xAxis;
  int yAxis;
};

Data receive_data;

//--------------------------------------------------
// Motor Driver Pins
//--------------------------------------------------

#define ENA 10
#define IN1 6
#define IN2 5

#define ENB 9
#define IN3 4
#define IN4 3

//--------------------------------------------------

void setup()
{
  Serial.begin(9600);

  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  stopMotor();

  radio.begin();
  radio.openReadingPipe(0, address);
  radio.setPALevel(RF24_PA_MIN);
  radio.setDataRate(RF24_250KBPS);
  radio.startListening();

  Serial.println("Receiver Ready...");
}

//--------------------------------------------------

void loop()
{
  if (radio.available())
  {
    radio.read(&receive_data, sizeof(receive_data));

    Serial.print("X : ");
    Serial.print(receive_data.xAxis);

    Serial.print("   Y : ");
    Serial.println(receive_data.yAxis);

    if (receive_data.xAxis > 650)
    {
      forward();
    }
    else if (receive_data.xAxis < 350)
    {
      backward();
    }
    else if (receive_data.yAxis > 650)
    {
      right();
    }
    else if (receive_data.yAxis < 350)
    {
      left();
    }
    else
    {
      stopMotor();
    }
  }
}

//--------------------------------------------------

void forward()
{
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  analogWrite(ENA, 255);
  analogWrite(ENB, 255);
}

//--------------------------------------------------

void backward()
{
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

  analogWrite(ENA, 255);
  analogWrite(ENB, 255);
}

//--------------------------------------------------

void left()
{
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  analogWrite(ENA, 255);
  analogWrite(ENB, 255);
}

//--------------------------------------------------

void right()
{
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

  analogWrite(ENA, 255);
  analogWrite(ENB, 255);
}

//--------------------------------------------------

void stopMotor()
{
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}