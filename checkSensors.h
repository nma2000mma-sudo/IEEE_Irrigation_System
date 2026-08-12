#ifndef Check_Sensor_H
#define Check_Sensor_H

#include <DHT.h> 
#include "VariablesAndPins.h"

bool checkSensors(){
Temperature= dht.readTemperature(); //firstly read the tumperture from dht sensor 
Serial.print("Temperature : ");
Serial.println(Temperature);

    if(isnan(Temperature)) //if the board can't read the sensor, send an error message to the serial monitor
      {
        Serial.println("The temperture can't be determined ! ");
         return false; }
   else if(Temperature>35 || Temperature<10)// if the weather too hot or too cold, don't read the soil moisture or turn on pump 
      {
        Serial.println("The temperture is not suitable to turn on the pump. ");
         return false;}
   else{ 
         soilMoisturePercent = map(analogRead(35),3500,1500,0,100 ); //else read the soil moisture as a percentage and make a decision 
         soilMoisturePercent= constrain( soilMoisturePercent, 0, 100);// to make sure the soil moisture read is percentage
         Serial.print(" Soil moisture percent:");
         Serial.println( soilMoisturePercent );
            if(soilMoisturePercent<50) //if the soil moisture less than 50% turn on the pump 
              {
                 Serial.println("Temperature and soil moisture are suitable ");
                 Serial.println("System will turn on the pump. ");
                 return true;} 
            else//if the soil moisture greater than 50% turn off the pump 
              {
                 Serial.println("Soil moisture aren't suitable ");
                 Serial.println("System will turn off the pump. ");
                 return false;}
                                 }
}

#endif