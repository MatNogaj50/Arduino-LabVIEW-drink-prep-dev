// Biblioteki do sondy
#include <OneWire.h>
#include <DallasTemperature.h>

// Porty i zmienne
#define ONE_WIRE_BUS 13
const int Woda = 2;
const int Cytryna = 3;
const int Ciecz3 = 4;
const int Odlew = 5;
const int Chlodzenie = 6;

float tryb = 0;
float tempC;

//do histerezy potrzebne czy napój jest schłodzony i czy chłodzenie było włączone
bool schlodzone = false;
bool Chlodzenie_ON = false;


// Sonda
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);




void setup(void)
{
  pinMode(Woda, OUTPUT);
  pinMode(Cytryna, OUTPUT);
  pinMode(Ciecz3, OUTPUT);
  pinMode(Odlew, OUTPUT);
  pinMode(Chlodzenie, OUTPUT);

  // wyłączenie wszystkiego na start
  digitalWrite(Woda, HIGH);
  digitalWrite(Cytryna, HIGH);
  digitalWrite(Ciecz3, HIGH);
  digitalWrite(Odlew, HIGH);
  digitalWrite(Chlodzenie, HIGH);
  // włącza port szeregowy
  Serial.begin(9600);

  // Uruchamia sondę
  sensors.begin();
}








void loop(void)
{

if(tryb == 0){
  //bierny
  digitalWrite(Woda, HIGH);
  digitalWrite(Cytryna, HIGH);
  digitalWrite(Ciecz3, HIGH);
  digitalWrite(Odlew, HIGH);
  digitalWrite(Chlodzenie, HIGH);

  pomiarT();
  delay(50);

  //do histerezy
  if(Chlodzenie_ON){
    Chlodzenie_ON = false;
    schlodzone = true;
  }
}

if(tryb == 1){
//leje wodę
  digitalWrite(Woda, LOW);
  delay(1250);
  digitalWrite(Woda, HIGH);
  delay(1500);
  //zmiana opóźnień wpływa na dokładność i czas nalewania
}

if(tryb == 2){
//leje cytrynę
  digitalWrite(Cytryna, LOW);
  delay(1250);
  digitalWrite(Cytryna, HIGH);
  delay(1500);
  //zmiana opóźnień wpływa na dokładność i czas nalewania
}

if(tryb == 3){
//leje ciecz nr 3
  digitalWrite(Ciecz3, LOW);
  delay(1250);
  digitalWrite(Ciecz3, HIGH);
  delay(1500);
  //zmiana opóźnień wpływa na dokładność i czas nalewania
}



if(tryb == 4){
//Chlodzenie

//Pomiar T
Chlodzenie_ON = true;
pomiarT();
delay(50);

  if(schlodzone){
    //histereza
    for(int i = 0; i < 2; i++){
      pomiarT();
      delay(1000);
      //opóźnienie ale z pomiarem
    }
    schlodzone = false;
  }

  else{
      digitalWrite(Chlodzenie, LOW);
      //chłodzenie włączone
  }
}



if(tryb == 5){
//wylewa
  digitalWrite(Odlew, LOW);
  delay(2500);
  //zmiana opóźnień wpływa na dokładność i czas odlewania
  digitalWrite(Odlew, HIGH);
}
}







void serialEvent()
{
  if(Serial.available())
  {
    tryb = Serial.readStringUntil('\n').toInt();
  }
  czyscbufor();
  //funkcja czyta tylko 1 wiadomość i czyści cały bufor, który się szybko zapełnia
}


void czyscbufor()
{
while(Serial.available())
  Serial.read();
}




void pomiarT()
{
  sensors.requestTemperatures();
  tempC = sensors.getTempCByIndex(0);

  // Check if reading was successful
  if (tempC != DEVICE_DISCONNECTED_C)
  {
    Serial.println(tempC);
  }
  else
  {
	  // jak nie diała to wysyła T=0
    Serial.println(0);
  }
}





