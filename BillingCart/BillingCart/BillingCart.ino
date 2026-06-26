/*
==========================================================
 Project : Gesture-Controlled Smart Cart
 Module  : Automated Billing Cart
 Board   : Arduino Nano
 IDE     : Arduino IDE

 Components
 ----------
 Arduino Nano
 RC522 RFID Reader
 16x2 I2C LCD

 Author : Tanvi Nandkumar Shinde & Team
==========================================================
*/

#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

//--------------- RFID Pins ----------------//

#define SS_PIN 10
#define RST_PIN 9

MFRC522 rfid(SS_PIN, RST_PIN);

//--------------- LCD ----------------------//

LiquidCrystal_I2C lcd(0x27,16,2);

//------------------------------------------//
// Product Database
//------------------------------------------//

struct Product
{
    byte uid[4];
    String name;
    int price;
};

// Sample RFID UIDs
// Replace these later if actual RFID cards are available.

Product products[] =
{
    {{0x11,0x22,0x33,0x44},"Milk",60},
    {{0xAA,0xBB,0xCC,0xDD},"Bread",35},
    {{0x12,0x34,0x56,0x78},"Rice",120},
    {{0x45,0x56,0x67,0x78},"Soap",40},
    {{0x90,0x91,0x92,0x93},"Biscuit",20}
};

const int PRODUCT_COUNT = sizeof(products)/sizeof(products[0]);

//------------------------------------------//
// Cart Variables
//------------------------------------------//

bool added[PRODUCT_COUNT];

int totalBill = 0;

//---------------------------------------------------------
// Check whether scanned UID matches a product
//---------------------------------------------------------

int findProduct(byte uid[])
{
    for(int i = 0; i < PRODUCT_COUNT; i++)
    {
        bool match = true;

        for(int j = 0; j < 4; j++)
        {
            if(products[i].uid[j] != uid[j])
            {
                match = false;
                break;
            }
        }

        if(match)
            return i;
    }

    return -1;
}

//---------------------------------------------------------
// LCD Display
//---------------------------------------------------------

void displayProduct(String name, int price)
{
    lcd.clear();

    lcd.setCursor(0,0);
    lcd.print(name);

    lcd.setCursor(0,1);
    lcd.print("Rs:");
    lcd.print(price);

    delay(1500);
}

void displayTotal()
{
    lcd.clear();

    lcd.setCursor(0,0);
    lcd.print("Total Bill");

    lcd.setCursor(0,1);
    lcd.print("Rs:");
    lcd.print(totalBill);

    delay(1500);

    lcd.clear();

    lcd.print("Scan Product");
}

//---------------------------------------------------------
// Print Complete Bill
//---------------------------------------------------------

void printBill()
{
    Serial.println();
    Serial.println("=================================");
    Serial.println("        SMART CART BILL");
    Serial.println("=================================");
    Serial.println();

    Serial.println("Items in Cart");

    for(int i=0;i<PRODUCT_COUNT;i++)
    {
        if(added[i])
        {
            Serial.print(products[i].name);
            Serial.print("    Rs.");
            Serial.println(products[i].price);
        }
    }

    Serial.println("---------------------------------");

    Serial.print("TOTAL : Rs.");
    Serial.println(totalBill);

    Serial.println("=================================");
    Serial.println();
}

//------------------------------------------//

void setup()
{
    Serial.begin(9600);

    SPI.begin();

    rfid.PCD_Init();

    lcd.init();

    lcd.backlight();

    lcd.clear();

    lcd.setCursor(0,0);
    lcd.print("SMART CART");

    lcd.setCursor(0,1);
    lcd.print("Initializing");

    delay(2000);

    lcd.clear();

    lcd.print("Scan Product");

    Serial.println("--------------------------------");
    Serial.println(" SMART CART BILLING SYSTEM");
    Serial.println("--------------------------------");
}

void loop()
{
    // Wait for RFID card
    if (!rfid.PICC_IsNewCardPresent())
        return;

    if (!rfid.PICC_ReadCardSerial())
        return;

    int productIndex = findProduct(rfid.uid.uidByte);

    if(productIndex == -1)
    {
        lcd.clear();
        lcd.print("Unknown Tag");

        Serial.println("Unknown RFID Tag");

        delay(1500);

        lcd.clear();
        lcd.print("Scan Product");

        rfid.PICC_HaltA();
        return;
    }

    if(!added[productIndex])
    {
        added[productIndex] = true;

        totalBill += products[productIndex].price;

        Serial.print("Added : ");
        Serial.print(products[productIndex].name);
        Serial.print("  Rs.");
        Serial.println(products[productIndex].price);

        lcd.clear();

        lcd.print("Added");

        lcd.setCursor(0,1);
        lcd.print(products[productIndex].name);

        delay(1500);

        displayProduct(products[productIndex].name,
        products[productIndex].price);
    }
    else
    {
        added[productIndex] = false;

        totalBill -= products[productIndex].price;

        Serial.print("Removed : ");
        Serial.print(products[productIndex].name);
        Serial.print("  Rs.");
        Serial.println(products[productIndex].price);

        lcd.clear();

        lcd.print("Removed");

        lcd.setCursor(0,1);
        lcd.print(products[productIndex].name);

        delay(1500);
    }

    printBill();

    displayTotal();

    rfid.PICC_HaltA();
}