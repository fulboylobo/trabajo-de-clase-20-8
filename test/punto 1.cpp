/*1. En una fábrica se diseña en una línea de montaje un sistema de seguimiento el cual cuenta con 4 sensores ubicados en las distintas 
partes por las que el producto pasa y hace su proceso de producción. Tener en cuenta que cuando arribe recién va a estar en la parte 1.
 Cada sensor (cuando sense) enviará un 1 por su salida y un 0 cuando no se sense. 
 Se requiere hacer una solución programable para realizar el seguimiento del producto y mostrar por cual etapa va mediante un 7 segmentos.
  Cuando el producto terminé (10 segundos luego de que pase por la cuarta estación) deberá mostrarse una C de completado y titilando cada medio segundo.
  Cuando el personal detecte que el producto terminó el proceso, presionará un botón para sacar el estado de terminado y dejando un guión medio hasta que 
  se sense que un producto empezó de nuevo la cadena de producción.*/
#include <Arduino.h>

const int sensor1 = 1, sensor2= 2,  sensor3=3, sensor4=4;
volatile int etapa = 0;
volatile bool flag = false;
volatile bool button = false;
volatile bool e4_termino = false;
int segpines[7] = {6, 7, 8, 9, 10, 11, 12};
int seg7[6][7]{
//a, b, c, d, e, f, g
{ 0, 1, 1, 0, 0, 0, 0}, //1
{ 1, 1, 0, 1, 1, 0, 0}, //2
{ 1, 1, 1, 1, 0, 0, 1}, //3
{ 0, 1, 1, 0, 0, 1, 1}, //4
{ 1, 1, 1, 1, 0, 0, 0}, //C
{ 0, 0, 0, 0, 0, 0, 1} //-
};
unsigned long t_previo=0, t_delay=10000, t_tprevio=0, t_tdelay=500;
const int pul=13;
unsigned int cont=0,seg=10;
bool guion=false;

void IRAM_ATTR sen1(){
  etapa = 1;
  flag = true;
}
void IRAM_ATTR sen2(){
  etapa = 2;
  flag = true;
}
void IRAM_ATTR sen3(){
  etapa = 3;
  flag = true;
}
void IRAM_ATTR sen4(){
  etapa = 4;
  flag = true;
}
void IRAM_ATTR boton(){
  etapa =0;
  button = true;
  e4_termino=false;
}
void segmentos(int indice){
  for(int i=0;i<7;i++){
    digitalWrite(segpines[i], seg7[indice][i]);
  }
}
void apagar(){
  for(int i=0;i<7;i++){
    digitalWrite(segpines[i], LOW);
  }
}

void setup(){
  for(int i=0;i<7;i++){
    pinMode(segpines[i], OUTPUT);
  }
  pinMode(sensor1, INPUT);
  attachInterrupt(digitalPinToInterrupt(sensor1), sen1, RISING);
  pinMode(sensor2, INPUT);
  attachInterrupt(digitalPinToInterrupt(sensor2), sen2, RISING);
  pinMode(sensor3, INPUT);
  attachInterrupt(digitalPinToInterrupt(sensor3), sen3, RISING);
  pinMode(sensor4, INPUT);
  attachInterrupt(digitalPinToInterrupt(sensor3), sen4, RISING);
  pinMode(pul, INPUT);
  attachInterrupt(digitalPinToInterrupt(pul), boton, RISING);
}

void loop(){

  if(flag){
  flag=false;
  switch(etapa){
    case 1:
      segmentos(1);
    break;
    case 2:
    segmentos(2);
    break;
    case 3:
    segmentos(3);
    break;
    case 4:
    segmentos(4);
      if(e4_termino==false){
        t_previo=millis();
      do{long  t_act=millis(); 
          if(t_act - t_previo >= t_delay){
            t_previo=t_act;
            cont++;
          }} while (cont <= seg);
          e4_termino=true;
      }else{
        long t_tact=millis();
          if(t_tact - t_previo >= t_tdelay){
            t_previo=t_tact;
            guion=!guion;
              if(guion){
                segmentos(5);
              } else{
                apagar();
              }
          }
        }
    break;
  }

  }
    if(button){
      button=false;
      segmentos(6);
    }



}
