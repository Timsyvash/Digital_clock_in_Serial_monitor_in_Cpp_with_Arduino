#include <Arduino.h>
#include <ThreeWire.h>
#include <RtcDS1302.h>

// НАЛАШТУВАННЯ МОДУЛЯ ЧАСУ (DAT -> 4, CLK -> 5, RST -> 3)
ThreeWire myWire(4, 5, 3);
RtcDS1302<ThreeWire> Rtc(myWire);

unsigned long last_time = 0;

void setup()
{
    Serial.begin(9600);

    Rtc.Begin();

    RtcDateTime compiled = RtcDateTime(__DATE__, __TIME__);

    if (!Rtc.IsDateTimeValid())
    {
        Serial.println("RTC invalid! Writing a new time");
        Rtc.SetDateTime(compiled);
    }

    if (Rtc.GetIsWriteProtected())
    {
        Rtc.SetIsWriteProtected(false);
    }

    if (!Rtc.GetIsRunning())
    {
        Rtc.SetIsRunning(true);
    }
}

void loop()
{
    if (millis() - last_time >= 1000)
    {
        last_time = millis();

        RtcDateTime now = Rtc.GetDateTime();

        if (now.IsValid())
        {
            // 2. Збільшено буфер до 10 байт (достатньо для "HH:MM:SS\0")
            char timeBuffer[10];
            snprintf(timeBuffer, sizeof(timeBuffer), "%02d:%02d:%02d", now.Hour(), now.Minute(), now.Second());

            Serial.print("Time: ");
            Serial.println(timeBuffer);
        }
        else
        {
            Serial.println("Error time");
        }
    }
}
