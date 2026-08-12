#ifndef VariablesAndPin_H
#define VariablesAndPin_H
#include <LiquidCrystal_I2C.h>//library to deal with lcd
#include <DHT.h>//library to deal with dht sensor
#include "timer.h"

//pins
#define PumpPin 27 
#define soilMoisturPin 35
#define dhtPin 23
#define SensorsPowerPin 19 
#define I2C_SDA 16
#define I2C_SCL 17
DHT dht(dhtPin,DHT11);
LiquidCrystal_I2C lcd(0x27, 16, 2);


//sensors reading variables
float Temperature;
int  soilMoisturePercent;

//control variables
bool enablePump= false;

//Timers
Timer ReadSensorsDelay;
Timer ReadtimeDelay;
bool is_System_StartTime;

#endif