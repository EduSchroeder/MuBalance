#pragma once
const int OUTPUT=1;
void pinMode(int,int){}
int pins[8];
void analogWrite(int pin,int value){ pins[pin]=value; }
