#ifndef Timer_H
#define Timer_H

#include<virtuabotixRTC.h>//library to deal with RTC module
virtuabotixRTC myRTC(22, 21, 14);//set pins of RTC 

class Timer//class to calculate the time that pass
{
  private:
   unsigned long previousMillis= 0;
   unsigned long interval= 0;
  public:
   void setInterval(unsigned long ms)
   {
    interval=ms;
   }
   bool isReady()
   {
    unsigned long currentmillis = millis();//count the time since the program started 
    if(currentmillis - previousMillis>= interval)//determine if the required period has passed
    {
      previousMillis=currentmillis;
      return true;
    }
    return false; 
   }
  
};

bool CheckHourAndMonth()//function to determine the hour and month 
{
  myRTC.updateTime();
 if(myRTC.month== 6 ||myRTC.month== 7||myRTC.month== 8 ||myRTC.month== 9 ) //the best time for irrigation in the summer
 {
    if(myRTC.hours== 5||myRTC.hours== 6||myRTC.hours== 7 ||myRTC.hours== 8 ||myRTC.hours== 18 ||myRTC.hours== 19 ||myRTC.hours==20 )
    {
      Serial.println("It's good time to water the plants ");
      return true;
    }
    else
    {
       Serial.println("It's bad time to water the plants ");
      return false;
    }
 }
 else if(myRTC.month== 12 ||myRTC.month== 1 ||myRTC.month== 3 )//the best time for irrigation in the winter
 {
   if(myRTC.hours== 9 ||myRTC.hours== 10 ||myRTC.hours== 11 )
    {
      Serial.println("It's good time to water the plants ");
      return true;
    }
    else
    {
       Serial.println("It's bad time to water the plants ");
      return false;
    }
 }
 else //the best time for irrigation in the other seasons 
 {
   if(myRTC.hours== 6||myRTC.hours==7 ||myRTC.hours==8 ||myRTC.hours== 9)
    {
      Serial.println("It's good time to water the plants ");
      return true;
    }
    else
    {
       Serial.println("It's bad time to water the plants ");
       return false;
    }
 }
}

#endif