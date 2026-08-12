#ifndef Set_Pump_H
#define Set_Pump_H

#include "VariablesAndPins.h"

void setPump(bool turnOn)// the value of sensors will make a decision to turn on or turn off
{
   if(turnOn == true )
  {
     digitalWrite(PumpPin, HIGH);
    }
  else
  {
      digitalWrite(PumpPin, LOW);
  }
}

#endif 