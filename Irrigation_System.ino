#include <DHT.h>//library to deal with dht sensor
#include <Wire.h>//library allows to the board to communicate with devices operating on the I2C protocol

#include "VariablesAndPins.h" //the header file that contains all the definitions of variables and pins
#include "checkSensors.h"//the header file that contains function check the sensors
#include "setPump.h"//the header file that contains function control the pump
#include "time.h"//the header file that contains timer class and function checks time to

void setup() {
pinMode(PumpPin, OUTPUT);
digitalWrite(PumpPin, LOW);//turn off the pump at takeoff the program 
pinMode(SensorsPowerPin,  OUTPUT);// to turn on or turn off the sensors so save the power 
dht.begin();
ReadSensorsDelay.setInterval(60000);//Setting a time period for reading the sensor and turn on or turn off the pump
ReadtimeDelay.setInterval(1000);//Setting a time period for checking if the time is right for watering 

Wire.begin(I2C_SDA, I2C_SCL);
lcd.init();
lcd.backlight();// turn on the backlight of lcd 

Serial.begin(115200);
}

void loop() {
if(ReadtimeDelay.isReady())//to read time per second
{ 
   is_System_StartTime=CheckHourAndMonth(); //determine if time is suitable for watering 
   if(is_System_StartTime)
    {
      digitalWrite(SensorsPowerPin, HIGH);//turn on the sensors only during the watering period 
       //print the temperture and soil moisture percent in lcd
        lcd.setCursor(0,0); 
        lcd.print("Temp.: ");
        lcd.print(Temperature);
        lcd.setCursor(0,1);
        lcd.print("SMC%: ");
        lcd.print(soilMoisturePercent);
        if(ReadSensorsDelay.isReady())//read sensors and turn on or turn off the pump per minute
        { 
           enablePump = checkSensors();
           setPump( enablePump );
          }
    }
    else
    {
      digitalWrite(SensorsPowerPin, LOW);//turn off the sonsors outside of the appropriate watering time 
    }
} 
}



