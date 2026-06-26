/*
----------------------------------------------------------
Gesture-Controlled Smart Cart

Module      : Gesture Transmitter
Board       : Arduino Nano

Description :
Reads accelerometer values and wirelessly transmits
gesture data to the receiver using NRF24L01.

Author      : Tanvi Nandkumar Shinde
----------------------------------------------------------
*/

#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

const int x_out = A0;
const int y_out = A1;

RF24 radio(8,10);

const byte address[6] = "00001";

struct Data
{
    int xAxis;
    int yAxis;
};

Data send_data;

void setup()
{
    Serial.begin(9600);

    radio.begin();
    radio.openWritingPipe(address);
    radio.setPALevel(RF24_PA_MIN);
    radio.setDataRate(RF24_250KBPS);
    radio.stopListening();
}

void loop()
{
    send_data.xAxis = analogRead(x_out);
    send_data.yAxis = analogRead(y_out);

    radio.write(&send_data, sizeof(send_data));

    Serial.print("X : ");
    Serial.print(send_data.xAxis);

    Serial.print("   Y : ");
    Serial.println(send_data.yAxis);

    delay(100);
}