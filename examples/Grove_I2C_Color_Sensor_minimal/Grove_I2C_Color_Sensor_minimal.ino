// minimal Beispiel für den Farb Sensor.
// für eine Anleitung schaue in die readme.md Datei.

#include <Wire.h>
#include "Adafruit_TCS34725.h"

// PWM Ausgänge für eine RGB LED, beim UNO passen diese drei gut
// Vorwiderstände: ca. 560 Ohm für Rot und Blau, ca. 1k für Grün (ist heller)
#define redpin 3
#define greenpin 5
#define bluepin 6
// LED mit gemeinsamer Anode: gemeinsamen Pin an +5V
// LED mit gemeinsamer Kathode: gemeinsamen Pin an GND

// bei gemeinsamer Kathode auf false setzen
#define commonAnode true

// Tabelle zur Anpassung der Farben an unser Auge (Gamma Korrektur)
byte gammatable[256];

Adafruit_TCS34725 tcs = Adafruit_TCS34725(TCS34725_INTEGRATIONTIME_50MS, TCS34725_GAIN_4X);

void setup() {
    Serial.begin(115200);
    Serial.println("Color View Test!");

    if (tcs.begin()) {
        Serial.println("Found sensor");
    } else {
        Serial.println("No TCS34725 found ... check your connections");
        // hier geht es nicht weiter
        while (1)
            ;
    }

    // diese drei Pins steuern die LED
    pinMode(redpin, OUTPUT);
    pinMode(greenpin, OUTPUT);
    pinMode(bluepin, OUTPUT);

    // Danke an PhilB für diese Gamma Tabelle!
    // sie passt die RGB Werte daran an, wie Menschen Farben sehen
    for (int i = 0; i < 256; i++) {
        float x = i;
        x /= 255;
        x = pow(x, 2.5);
        x *= 255;

        if (commonAnode) {
            gammatable[i] = 255 - x;
        } else {
            gammatable[i] = x;
        }
        //Serial.println(gammatable[i]);
    }
}

void loop() {
    uint16_t clear, red, green, blue;

    // LED des Sensors einschalten
    tcs.setInterrupt(false);

    // die Messung dauert 50ms
    delay(60);

    tcs.getRawData(&red, &green, &blue, &clear);

    // LED des Sensors ausschalten
    tcs.setInterrupt(true);

    Serial.print("C:\t");
    Serial.print(clear);
    Serial.print("\tR:\t");
    Serial.print(red);
    Serial.print("\tG:\t");
    Serial.print(green);
    Serial.print("\tB:\t");
    Serial.print(blue);

    // Farbe als einfachen Hex Code berechnen
    uint32_t sum = clear;
    float r, g, b;
    r = red;
    r /= sum;
    g = green;
    g /= sum;
    b = blue;
    b /= sum;
    r *= 256;
    g *= 256;
    b *= 256;
    Serial.print("\t");
    Serial.print((int)r, HEX);
    Serial.print((int)g, HEX);
    Serial.print((int)b, HEX);
    Serial.println();

    //Serial.print((int)r ); Serial.print(" "); Serial.print((int)g);Serial.print(" ");  Serial.println((int)b );

    analogWrite(redpin, gammatable[(int)r]);
    analogWrite(greenpin, gammatable[(int)g]);
    analogWrite(bluepin, gammatable[(int)b]);
}
