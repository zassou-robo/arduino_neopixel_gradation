#include <Adafruit_NeoPixel.h>
#ifdef __AVR__
 #include <avr/power.h> // Required for 16 MHz Adafruit Trinket
#endif
#define PIN        7 // On Trinket or Gemma, suggest changing this to 1
int NUMPIXELS = 30; // Popular NeoPixel ring size
Adafruit_NeoPixel pixels(NUMPIXELS, PIN, NEO_GRB + NEO_KHZ800);

int i = 0;
bool j = 0;

void setup() {
  #if defined(__AVR_ATtiny85__) && (F_CPU == 16000000)
    clock_prescale_set(clock_div_1);
  #endif
    pixels.begin();
}

void loop() {
  auto now  = millis();
  static auto pre = now;
  if(now - pre > 10){
    if(j){
      pixels.setPixelColor(i,255,i * 8,255 - i * 8);
      pixels.show();
      i++;
      j = 0;
    }else{
      j = 1;
    }
    // if(i > NUMPIXELS - 1){
    //   NUMPIXELS -= 1;
    //   i = 0;
    // }
    if(i > NUMPIXELS){
      NUMPIXELS -= 1;
      i = 0;
      if(NUMPIXELS == 0){
        NUMPIXELS = 30;
      }
      for(int k = 0;k < NUMPIXELS;k ++){
        pixels.setPixelColor(k,0,0,0);
      }
      pixels.show();
    }
    pre = now;
  }
}
