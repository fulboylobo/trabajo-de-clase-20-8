#include <Arduino.h>
#define led 3
int t_previo1=0, t_delay1=500;
int t_previo2=0, t_delay2=2000;
void setup() {
pinMode (led,OUTPUT) ;
}
void loop() {
    int t_actual= millis();
if (t_actual-t_previo1>= t_delay1){
   digitalWrite(led,HIGH);
   t_previo1=t_actual;
}  
if (t_actual-t_previo2>= t_delay2){
   digitalWrite(led,HIGH);
   t_previo2=t_actual;
}
}
