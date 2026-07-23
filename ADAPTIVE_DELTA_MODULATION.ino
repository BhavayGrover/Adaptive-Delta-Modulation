#include <avr/io.h>
#include <avr/interrupt.h>

volatile int targetSample = 128; 
float currentEstimate = 128.0; 
float stepSize = 1.0;          
bool lastBit = 0;              

const float MIN_STEP = 0.2;    
const float MAX_STEP = 25.0;   
const float P_FACTOR = 1.35;    
const float Q_FACTOR = 0.45;   

void setup() {
  pinMode(3, OUTPUT);
  pinMode(A0, INPUT);
  
  // Clean, mid-speed ADC tracking
  ADCSRA |= (1 << ADPS2) | (1 << ADPS1);
  ADCSRA &= ~(1 << ADPS0);

  // --- TIMER 1 SETUP FOR A ROCK-STEADY 16 kHz COMPRESSION LOOP ---
  cli();           
  TCCR1A = 0;      
  TCCR1B = 0;
  TCNT1  = 0;      
  OCR1A = 999; 
  TCCR1B |= (1 << WGM12);  
  TCCR1B |= (1 << CS10);   
  TIMSK1 |= (1 << OCIE1A); 
  sei();           
}

ISR(TIMER1_COMPA_vect) {
  // Software Noise Gate: mutes breadboard idle hum
  if (targetSample > 124 && targetSample < 132) {
    PORTD &= B11110111; 
    currentEstimate = 128.0;
    stepSize = MIN_STEP;
    return;
  }

  bool currentBit;
  if (targetSample >= (int)currentEstimate) {
    currentBit = 1;  
    PORTD |= B00001000;  // D3 HIGH
  } else {
    currentBit = 0;  
    PORTD &= B11110111;  // D3 LOW
  }
  
  if (currentBit == lastBit) {
    stepSize = stepSize * P_FACTOR; 
    if (stepSize > MAX_STEP) stepSize = MAX_STEP;
  } else {
    stepSize = stepSize * Q_FACTOR; 
    if (stepSize < MIN_STEP) stepSize = MIN_STEP;
  }
  
  if (currentBit == 1) currentEstimate += stepSize;
  else currentEstimate -= stepSize;
  
  if (currentEstimate > 240.0) currentEstimate = 240.0;
  if (currentEstimate < 15.0)  currentEstimate = 15.0;
  
  lastBit = currentBit;
}

void loop() {
  targetSample = analogRead(A0) >> 2; 
}