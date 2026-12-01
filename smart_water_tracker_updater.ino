#include <HCSR04.h>
#include <LiquidCrystal.h>
#include <SoftwareSerial.h>

SoftwareSerial xiaoSerial(2, 7); // RX, TX

/* Function Prototype*/
void displayIntakeLCD(float distance);


// Create a code for driving the display.
LiquidCrystal lcd(6, 8, 9, 10, 11 , 12);
HCSR04 hc(3, 5); //initialisation class HCSR04 (trig pin , echo pin)

/* Global Variables */
float benchmark_distance = 0.0;
float daily_intake_cm = 84.0; // 125.0 oz / (21 cm/32 oz*height of nalgene/capacity of nalgene*) =~ 84.0

void setup()
{

    Serial.begin(9600);
    xiaoSerial.begin(9600);

    benchmark_distance  = hc.dist();
    delay(600);                 // we suggest to use over 60ms measurement cycle, in order to prevent trigger signal to the echo signal.


    lcd.begin(16, 2);
    lcd.clear();

    // Print for the new screen of the system preference.
    lcd.setCursor(0, 0);
    lcd.print("Intake Progress:");   
    lcd.setCursor(0, 1);
    lcd.print(0.00);
    lcd.print("%");
    delay(1000);


}

void loop()
{

    float current_distance = hc.dist();
    delay(4000);

    // This means there has been a refilling of the water bottle
    if((current_distance - benchmark_distance) < 0)
    {
        benchmark_distance = current_distance; // reset benchmark to current distance

    }
    // This means there has been some water drank
    else if((current_distance - benchmark_distance) > 0) 
    {

        float diffy = current_distance - benchmark_distance;

        // precision adjustment 
        if(diffy <= 0.4 && diffy >= 0.0)
        {
            // do nothing;
        }else{
        benchmark_distance = current_distance; // reset benchmark to current distance
        daily_intake_cm = daily_intake_cm - diffy; // updating our progress
        displayIntakeLCD(daily_intake_cm);
        }



    }


}



void displayIntakeLCD(float distance)
{

    lcd.begin(16, 2);
    lcd.clear();

    /* Calculate total progress so far */
    float total_prog = ((84.0 - distance) / 84.0) * 100.0;

    if(total_prog >= 100.0)
    {
    // Print for the new screen of the system preference.
    lcd.setCursor(0, 0);
    lcd.print("Intake Progress:");   
    lcd.setCursor(0, 1);
    lcd.print(100);
    lcd.print("%");
    delay(1500);
    xiaoSerial.print("100% Hydration");
        
    }else

    {// Print for the new screen of the system preference.
    lcd.setCursor(0, 0);
    lcd.print("Intake Progress:");   
    lcd.setCursor(0, 1);
    lcd.print(total_prog);
    lcd.print("%");
    delay(1500);
    xiaoSerial.print("Daily Hydration: ");
    xiaoSerial.print((int)total_prog);
    xiaoSerial.println("%");
    delay(250);
    }

}