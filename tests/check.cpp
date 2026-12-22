#include "moteur.cpp"
#include <cassert>
#include <cstdio>
int main(){
moteurSetup();
for(int v=-300;v<=300;++v){
 controleMoteur(1,v);controleMoteur(2,v);
 for(int m=0;m<2;++m){
 int a=m?7:4,b=m?6:5;
 int z=m?(v>0?45:30):(v>0?55:37);
 int mag=v<0?-v:v;
 if(mag>255)mag=255;
 int p=z+(255-z)*mag/255;
 assert(pins[a]==(v>0?p:v<0?0:1));
 assert(pins[b]==(v<0?p:v>0?0:1));
 }
 printf("%d %d %d\n",v,pins[4]-pins[5],pins[7]-pins[6]);
}}
