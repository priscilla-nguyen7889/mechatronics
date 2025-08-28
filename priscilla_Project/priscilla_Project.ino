/*
 * Author: PRISCILLA
 * Source: 
 *      - Lesson24LCD1602, lesson8ActiveBuzzer,Kevin's Lectures
 *      - https://create.arduino.cc/projecthub/nikolastziolas2009/water-sensor-and-lcd-59ff63, https://www.youtube.com/watch?v=n7WRi5U5lQk, 
 *      https://www.youtube.com/watch?v=AURxODjCcoo, https://www.youtube.com/watch?v=IYYOoyjQS-8, https://www.youtube.com/watch?v=3jeSfsnQOWk
 *     
 */
// initialize the library with the numbers of the interface pins
#include <LiquidCrystal.h>

#include <IRremote.h>
LiquidCrystal lcd(12, 11, 5, 4, 3, 2); 
 
int resval = 0;  // holds the value
int respin = A5; // sensor pin used

//Leds and buzzer
int red=7;
int yellow=8;
int green=9;
int blue=10;
int buzzer=13;

//IR remote
//button * to turn on the buzzer
#define Button_1 0xFF6897
//button # to turn off the buzzer
#define Button_2 0xFFB04F
int receiver = 6; //initialize pin 13 as recevier pin.
uint32_t Previous; 
IRrecv irrecv(receiver); //create a new instance of receiver
decode_results results;

void setup() { 
 
  // set up the LCD's number of columns and rows: 
  lcd.begin(16, 2); 
  
  // Print a message to the LCD. 
  lcd.print("WATER LEVEL: "); 

  //set up leds and buzzer
  pinMode(red,OUTPUT);
  pinMode(yellow,OUTPUT);
  pinMode(green,OUTPUT);
  pinMode(blue,OUTPUT);
  pinMode(buzzer,OUTPUT);

 Serial.begin(9600);
 irrecv.enableIRIn(); //start the receiver
 
} 
  
void loop() { 
  // set the cursor to column 0, line 1 
  lcd.setCursor(0, 1); 
    
  resval = analogRead(respin); //Read data from analog pin and store it to resval variable
   
  if (resval<=100){ //This is the EMPTY level. Blue Led will turn on
    lcd.println("Empty ");
    digitalWrite(red,LOW);
    digitalWrite(yellow,LOW);
    digitalWrite(green,LOW);
    digitalWrite(blue,HIGH);
     Serial.println (resval);
    delay(100);
    }
  else if (resval>100 && resval<=300){//This is the LOW level. Green Led will turn on
    lcd.println("Low ");
    digitalWrite(red,LOW);
    digitalWrite(yellow,LOW);
    digitalWrite(green,HIGH);
    digitalWrite(blue,LOW);
     Serial.println (resval);
    delay(100);
    }
  else if (resval>300 && resval<=630){//This is the MEDIUM level. Yellow Led will turn on
    lcd.println("Medium ");
    digitalWrite(red,LOW);
    digitalWrite(yellow,HIGH);
    digitalWrite(green,LOW);
    digitalWrite(blue,LOW);
     Serial.println (resval);
    delay(100);
    }
  else if (resval>630){ //This is the HIGH - dangerous level. Buzzer will generate the sound. Red Led will turn on
    lcd.println("High    ");
    digitalWrite(red,HIGH);
    digitalWrite(yellow,LOW);
    digitalWrite(green,LOW);
    digitalWrite(blue,LOW);
    digitalWrite(buzzer,HIGH);
     Serial.println (resval);
     delay(3000);
    //Use remote control to turn on/off the buzzer if water in in the dangerous level
    if (irrecv.decode(&results)) { //if we have received an IR signal
          if (results.value==0xFFFFFFFF) { 
            results.value=Previous;
            }
          switch(results.value) {
               case Button_1 : digitalWrite(buzzer, HIGH); break;
               case Button_2 : digitalWrite(buzzer, LOW); break; 
            } 

        irrecv.resume(); //next value
        delay(1000);
         
    }
  delay(2000);
 
  }
  delay(1000); 
  //Use remote control to turn on/off the buzzer if sensor is not working right or system is broken or administrator want to control the buzzer
       if (irrecv.decode(&results)) { //if we have received an IR signal
          if (results.value==0xFFFFFFFF) { 
            results.value=Previous;
            }
          switch(results.value) {
               case Button_1 : digitalWrite(buzzer, HIGH); break;
               case Button_2 : digitalWrite(buzzer, LOW); break; 
            } 
     
        irrecv.resume(); //next value
    }

}
