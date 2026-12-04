#include <HCSR04.h>
#include <LiquidCrystal.h>
#include <SoftwareSerial.h>

SoftwareSerial xiaoSerial(2, 7); // RX, TX

/* Function Prototype*/
void displayIntakeLCD(float distance);
void sendHydrationUpdate(int percent);

/* Macros */
const int greenLed = 13;
const int yellowLed = A5;
const int redLed = A4;
int greenState = 0;
int yellowState = 0;
int redState = 0;
const unsigned long interval = 60000UL; // 1 minute
unsigned long currentMillis = 0;
unsigned long previousMillis = 0;
const int buttonPin = A2;
const bool previousButtonState = LOW;
const bool currentButtonState = LOW;





// Create a code for driving the display.
LiquidCrystal lcd(6, 8, 9, 10, 11 , 12);
HCSR04 hc(3, 5); //initialisation class HCSR04 (trig pin , echo pin)

/* Global Variables */
float benchmark_distance = 0.0;
float daily_intake_cm = 84.0; // 125.0 oz / (21 cm/32 oz*height of nalgene/capacity of nalgene*) =~ 84.0

void setup()
{

    /* Set Pins */
    pinMode(redLed, OUTPUT);
    pinMode(greenLed, OUTPUT);
    pinMode(yellowLed, OUTPUT);
    pinMode(A0, INPUT);
    pinMode(buttonPin, INPUT); 

    /* Begin Serial communication */
    Serial.begin(9600);
    xiaoSerial.begin(9600);

    benchmark_distance  = hc.dist();
    delay(600);                 // we suggest to use over 60ms measurement cycle, in order to prevent trigger signal to the echo signal.

    // clear and set lcd screen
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

    // get current distance
    float current_distance = hc.dist();
    delay(600);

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
        }else
        {
            benchmark_distance = current_distance; // reset benchmark to current distance
            daily_intake_cm = daily_intake_cm - diffy; // updating our progress
            displayIntakeLCD(daily_intake_cm);
        }
    }

    float totalProg =
        ((84.0 - daily_intake_cm) / 84.0) * 100.0;

    int percent =
        constrain((int)round(totalProg), 0, 100);

    currentMillis = millis();

    bool timerDue =
        currentMillis - previousMillis >= interval;

    static bool previousButtonState = LOW;
    bool currentButtonState = digitalRead(buttonPin);

    // Send only once when the button is initially pressed.
    bool buttonPressed =
        currentButtonState == HIGH &&
        previousButtonState == LOW;

    if (timerDue || buttonPressed)
    {
        sendHydrationUpdate(percent);

        if (timerDue)
        {
            previousMillis = currentMillis;
        }
    }

    previousButtonState = currentButtonState;
}


void displayIntakeLCD(float distance)
{
    float totalProg = ((84.0 - distance) / 84.0) * 100.0;
    int percent = constrain((int)round(totalProg), 0, 100);

    if (digitalRead(buttonPin) == HIGH) {
        if (percent >= 100) {
            xiaoSerial.println("100% Hydration");
        } else {
            xiaoSerial.print("Daily Hydration: ");
            xiaoSerial.print(percent);
            xiaoSerial.println("%");
        }
    }

    // Set LED states
    if (percent >= 100)
    {
        redState = 0;
        yellowState = 0;
        greenState = 1;
    }
    else if (percent <= 45)
    {
        redState = 1;
        yellowState = 0;
        greenState = 0;
    }
    else
    {
        redState = 0;
        yellowState = 1;
        greenState = 0;
    }

    digitalWrite(redLed, redState);
    digitalWrite(yellowLed, yellowState);
    digitalWrite(greenLed, greenState);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Intake Progress:");
    lcd.setCursor(0, 1);
    lcd.print(percent);
    lcd.print("%");

}

void sendHydrationUpdate(int percent)
{
    if (percent >= 100)
    {
        xiaoSerial.println("100% Hydration");
    }
    else
    {
        xiaoSerial.print("Daily Hydration: ");
        xiaoSerial.print(percent);
        xiaoSerial.println("%");
    }
}
