#include <Arduino.h>
#include <Wire.h>
#include <U8g2lib.h>

U8G2_SH1106_128X64_VCOMH0_F_HW_I2C oled(
    U8G2_R0,
    U8X8_PIN_NONE
);

const int SCREEN_OFFSET_X = 2;

bool blinkState = false;
unsigned long lastBlink = 0;

// -----------------------------------
// FACE DRAWING
// -----------------------------------

void drawOpenEyes(int eyeYOffset = 0)
{
    oled.drawRBox(
        18 + SCREEN_OFFSET_X,
        12 + eyeYOffset,
        32,
        24,
        8
    );

    oled.drawRBox(
        78 + SCREEN_OFFSET_X,
        12 + eyeYOffset,
        32,
        24,
        8
    );
}

void drawClosedEyes(int eyeYOffset = 0)
{
    oled.drawRBox(
        18 + SCREEN_OFFSET_X,
        24 + eyeYOffset,
        32,
        4,
        2
    );

    oled.drawRBox(
        78 + SCREEN_OFFSET_X,
        24 + eyeYOffset,
        32,
        4,
        2
    );
}

void drawCuteMouth(int mouthYOffset = 0)
{
    oled.drawArc(
        64 + SCREEN_OFFSET_X,
        50 + mouthYOffset,
        8,
        128,
        0
    );

    oled.drawArc(
        64 + SCREEN_OFFSET_X,
        49 + mouthYOffset,
        8,
        128,
        0
    );
}

// -----------------------------------
// NEW BOOT ANIMATION
// -----------------------------------

void showBootAnimation()
{
    // -----------------------------------
    // FLOATING SLEEP
    // -----------------------------------

    for (int i = 0; i < 3; i++)
    {
        // Float up

        oled.clearBuffer();

        drawClosedEyes(-1);

        oled.setFont(u8g2_font_5x8_tr);

        oled.drawStr(48, 54, "zzz");

        oled.sendBuffer();

        delay(280);

        // Float down

        oled.clearBuffer();

        drawClosedEyes(1);

        oled.setFont(u8g2_font_5x8_tr);

        oled.drawStr(48, 56, "zzz");

        oled.sendBuffer();

        delay(280);
    }

    // -----------------------------------
    // WAKEUP STRETCH
    // -----------------------------------

    for (int h = 4; h <= 24; h += 4)
    {
        oled.clearBuffer();

        oled.drawRBox(
            18 + SCREEN_OFFSET_X,
            24 - h / 2,
            32,
            h,
            8
        );

        oled.drawRBox(
            78 + SCREEN_OFFSET_X,
            24 - h / 2,
            32,
            h,
            8
        );

        drawCuteMouth();

        oled.sendBuffer();

        delay(70);
    }

    // -----------------------------------
    // QUICK WINK
    // -----------------------------------

    oled.clearBuffer();

    // Left closed
    drawClosedEyes();

    // Right open
    oled.drawRBox(
        78 + SCREEN_OFFSET_X,
        12,
        32,
        24,
        8
    );

    drawCuteMouth();

    oled.sendBuffer();

    delay(180);

    // -----------------------------------
    // NORMAL FACE
    // -----------------------------------

    oled.clearBuffer();

    drawOpenEyes();

    drawCuteMouth();

    oled.sendBuffer();

    delay(400);
}

// -----------------------------------
// SETUP
// -----------------------------------

void setup()
{
    Serial.begin(115200);

    Wire.begin(8, 9);

    oled.begin();

    oled.setContrast(255);

    showBootAnimation();
}

// -----------------------------------
// MAIN LOOP
// -----------------------------------

void loop()
{
    if (millis() - lastBlink > 4000)
    {
        blinkState = true;
    }

    oled.clearBuffer();

    oled.setClipWindow(2, 0, 127, 63);

    if (blinkState)
    {
        drawClosedEyes();
    }
    else
    {
        drawOpenEyes();
    }

    drawCuteMouth();

    oled.sendBuffer();

    oled.setMaxClipWindow();

    if (blinkState)
    {
        delay(140);

        blinkState = false;

        lastBlink = millis();
    }

    delay(20);
}