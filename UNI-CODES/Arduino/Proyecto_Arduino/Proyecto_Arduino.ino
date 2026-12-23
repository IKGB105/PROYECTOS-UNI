#include <LedControl.h>

int DIN = 12, CS =  11, CLK = 10;

LedControl lC = LedControl(DIN,CLK,CS,0);

void setup() {

lc.shutdown(0,false);       //The MAX72XX is in power-saving mode on startup
lc.setIntensity(0,15);       // Set the brightness to maximum value
lc.clearDisplay(0);          // and clear the display

}
void loop() {

byte a[8] = {0x41,0x82,0x84,0x88,0x90,0xA0,0xC0,0x80,};
printByte(a);
delay(1000);

}

void printByte(byte character []) {

int i = 0;
  for(i=0;i<8;i++)
  {
    lc.setRow(0,i,character[i]);
  }

}