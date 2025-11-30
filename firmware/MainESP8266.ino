  #define ESP8266 1

// Screen settings
#define SCREEN_WIDTH  128
#define SCREEN_HEIGHT 128
#define SCLK_PIN D5
#define MOSI_PIN D7
#define DC_PIN   D3
#define CS_PIN   D8
#define RST_PIN  D4

// Color definitions
#define BLACK           0x0000
#define BLUE            0x001F
#define RED             0xF800
#define GREEN           0x07E0
#define CYAN            0x07FF
#define MAGENTA         0xF81F
#define YELLOW          0xFFE0  
#define WHITE           0xFFFF

//DHT11
#define DHT_PIN D2
#define MEASURE_INTERVAL 10000

#include <Adafruit_GFX.h>
#include <Adafruit_SSD1351.h>
#include <SPI.h>
#include <DHTesp.h>
#include <TimeLib.h>
#include <SoftwareSerial.h>

const unsigned char myBitmap [] PROGMEM = {
  0xff, 0xff, 0xff, 0xfc, 0xff, 0xff, 0xff, 0xfc, 0xff, 0xff, 0xff, 0xfc, 0xff, 0xff, 0xff, 0xfc, 
  0xff, 0xff, 0xc1, 0xfc, 0xff, 0xff, 0xc1, 0xfc, 0xfc, 0x0f, 0xc7, 0xfc, 0xfc, 0x0f, 0xe7, 0xfc, 
  0xff, 0x3f, 0xe7, 0xfc, 0xff, 0x9f, 0xe3, 0xfc, 0xff, 0x8f, 0x83, 0xfc, 0xff, 0xcf, 0x13, 0xfc, 
  0xff, 0xe4, 0x39, 0xfc, 0xf0, 0xe0, 0xf8, 0x3c, 0xc0, 0x21, 0xf0, 0x0c, 0x8f, 0x07, 0xe0, 0xc4, 
  0x9f, 0x0f, 0xe4, 0xe4, 0x3c, 0x3f, 0xcc, 0x70, 0x38, 0x7f, 0xce, 0x70, 0x39, 0xff, 0xce, 0x70, 
  0x3f, 0xff, 0xcf, 0xf0, 0x9f, 0x80, 0xe7, 0xe4, 0x8f, 0x00, 0xe3, 0xc4, 0xc0, 0x07, 0xf0, 0x0c, 
  0xf0, 0x07, 0xfc, 0x3c, 0xff, 0x00, 0xff, 0xfc, 0xff, 0x80, 0xff, 0xfc, 0xff, 0xff, 0xff, 0xfc, 
  0xff, 0xff, 0xff, 0xfc, 0xff, 0xff, 0xff, 0xfc
};


#define MIDDLE_POINT 64
Adafruit_SSD1351 tft = Adafruit_SSD1351(SCREEN_WIDTH, SCREEN_HEIGHT, &SPI, CS_PIN, DC_PIN, RST_PIN);

DHTesp dht;
long lastDHTMeasurement;
TempAndHumidity lastDHTValues;
SoftwareSerial nanoSerial(D1, D6); // RX, TX

int lastSecond;
int lastMinute;
int lastHour;

float batteryVoltage;
unsigned const long batteryVoltageDisplayInterval = 2000;
unsigned long lastBatteryVoltageDisplayed;

float temperature;
float humidity;
float lastTemperature;
float lastHumidity;

float velocity;
float lastVelocity;

unsigned const long temperatureDisplayInterval = 5000;
unsigned long lastTemperatureDisplayed;

void setup(void) {
  Serial.begin(9600);
  nanoSerial.begin(9600);
  dht.setup(DHT_PIN, DHTesp::DHT11);
  tft.begin();
  tft.fillRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, BLACK);
  displayStaticFigures();
    //  tft.drawRGBBitmap(0,0,vak,128,128);
 // setTime(22,34,0,27,06,2020);
  //displayTemperatureAndHumidity();
  pinMode(D6,OUTPUT);
  delay(1000);
  nanoSerial.println("getTime");
}

void loop() {

  if(Serial.available()){
    nanoSerial.write(Serial.read());
  }
  
  readNanoSerial();
  //Measure battery voltage,
  float batteryVoltageIn = analogRead(A0) * (3.3 / 1023.0);
  batteryVoltage = batteryVoltageIn*3/2;
  displayBatteryVoltage();
  displayTemperature();
  displayTime();
  displayVelocity();
}

void displayStaticFigures(){
  displayTopBar();
}

void displayTopBar(){
  tft.setCursor(0,0);
  tft.setTextColor(WHITE);
  tft.setTextSize(1);
  tft.print("CBikeOS");
  tft.drawLine(0,10,128,10,WHITE);
}

const unsigned int velocityX = 50;
const unsigned int velocityY = 50;

unsigned const long velocityDisplayInterval = 500;
unsigned long lastVelocityDisplayed;

void displayVelocity(){

  if((millis()-lastVelocityDisplayed) > velocityDisplayInterval){
    tft.fillRect(velocityX,velocityY,75,60,BLACK);
    tft.setCursor(velocityX, velocityY);
    tft.setTextColor(WHITE);
    tft.setTextSize(6);
    char buffer[4];
    snprintf(buffer,sizeof(buffer), "%02d", random(0,35));    
    tft.println(buffer);
    lastVelocityDisplayed = millis();
  }
  
}

const unsigned int batteryVoltageX = 98;
const unsigned int batteryVoltageY = 0;

void displayBatteryVoltage(){

  if((millis()-lastBatteryVoltageDisplayed) > batteryVoltageDisplayInterval){
    tft.setCursor(batteryVoltageX,batteryVoltageY);
    tft.setTextColor(WHITE);
    tft.setTextSize(1);
    tft.fillRect(batteryVoltageX,batteryVoltageY,28,10,BLACK);
    tft.println(String(batteryVoltage) + "V");
    lastBatteryVoltageDisplayed = millis();
  }
  
}

const unsigned int temperatureX = 60;
const unsigned int temperatureY = 0;

void displayTemperature(){

  if((millis()-lastTemperatureDisplayed) > temperatureDisplayInterval){

    tft.setTextColor(WHITE);
    tft.setTextSize(1);
    
    if(lastTemperature != temperature){
      tft.fillRect(temperatureX,temperatureY,23,7,BLACK);
      tft.setCursor(temperatureX,temperatureY);
      char buffer[4];
      dtostrf(temperature,3, 1, buffer);
      tft.println(buffer);
      lastTemperature = temperature;
    }

    if(lastHumidity != humidity){
      
    }
        
    lastTemperatureDisplayed = millis();
    nanoSerial.println("getTemp");
  }
  
}

void displayTime(){

  if(lastSecond == second() && lastMinute == minute() && lastHour == hour()){
    return;
  }
  
  tft.setTextColor(WHITE);
  tft.setTextSize(2);
  
  if(lastHour != hour()){

    lastHour = hour();

    tft.setCursor(48,110);
    tft.fillRect(48,110,22,14,BLACK);

    char buffer[4];
    snprintf(buffer,sizeof(buffer), "%02d", lastHour);
    tft.println(buffer);
    
  }

  if(lastMinute != minute()){

    lastMinute = minute();

    tft.setCursor(75,110);
    tft.fillRect(75,110,22,14,BLACK);

    char buffer[4];
    snprintf(buffer,sizeof(buffer), "%02d", lastMinute);
    tft.println(buffer);
    
  }

  if(lastSecond != second()){

    lastSecond = second();

    tft.setCursor(102,110);
    tft.fillRect(102,110,22,14,BLACK);

    char buffer[4];
    snprintf(buffer,sizeof(buffer), "%02d", lastSecond);    
    tft.println(buffer);
    
  }
    
}

void readNanoSerial(){
  if(nanoSerial.available()){

    String cmd = softwareSerialReadStringUntil('\n');
    Serial.println(cmd);
    if(cmd.startsWith("returnTime")){
      applyTime(cmd);
    }

    if(cmd.startsWith("returnTemp")){
      decodeTempString(cmd);
    }
    
  }
}

void decodeTempString(String &cmd){
  
  char* chr = const_cast<char*>(cmd.c_str());
  int i = 0;
  char *pt;
  pt = strtok (chr,",");
  while (pt != NULL) {
    i++;
    if(i == 2){
      temperature = atof(pt);
    }else if(i == 3){
      humidity = atof(pt);
    }
    pt = strtok (NULL, ",");
   }
}

void applyTime(String &cmd){
  
  int ho;
  int mi;
  int se;
  int da;
  int mo;
  int ye;
     
  char* chr = const_cast<char*>(cmd.c_str());
  int i = 0;
  char *pt;
  pt = strtok (chr,",");
  while (pt != NULL) {
    i++;
    if(i == 2){
      ho = atoi(pt);
    }else if(i == 3){
      mi = atoi(pt);
    }else if(i == 4){
      se = atoi(pt);
    }else if(i == 5){
      da = atoi(pt);
    }else if(i == 6){
      mo = atoi(pt);
    }else if(i == 7){
      ye = atoi(pt);
    }
    
    pt = strtok (NULL, ",");
   }
   setTime(ho,mi,se,da,mo,ye);
}

void displayTemperatureAndHumidity(){
  tft.fillRect(0, 20, 60, 15, BLACK);
  tft.fillRect(0, 52, 60, 15, BLACK);
  tft.setCursor(0, 5);
  tft.setTextColor(WHITE);  
  tft.setTextSize(2);
  tft.println("Sicaklik");
  tft.setTextColor(BLUE);  
  tft.println(lastDHTValues.temperature);
  tft.setTextColor(WHITE);  
  tft.println("Nem");
  tft.setTextColor(BLUE);  
  tft.println(lastDHTValues.humidity);
}

unsigned long _timeout = 1000;      // number of milliseconds to wait for the next char before aborting timed read
unsigned long _startMillis;

int timedRead()
{
  int c;
  _startMillis = millis();
  do {
    c = nanoSerial.read();
    if (c >= 0) return c;
  } while(millis() - _startMillis < _timeout);
  return -1;     // -1 indicates timeout
}

String softwareSerialReadStringUntil(char terminator){
  
  String ret;
  int c = timedRead();
  while (c >= 0 && c != terminator)
  {
    ret += (char)c;
    c = timedRead();
  }
  return ret;
}
