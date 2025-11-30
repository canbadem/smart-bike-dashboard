#include <DHT.h>
#include <DS1302.h>
#include <SoftwareSerial.h>

DHT dht(7, DHT11);
DS1302 rtc(2, 3, 4);
SoftwareSerial nanoSerial(5, 6); // RX, TX

Time t;

void setup()
{
  Serial.begin(9600);
  nanoSerial.begin(9600);
  dht.begin();
  pinMode(LED_BUILTIN, OUTPUT);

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


void loop()
{
  
  if(nanoSerial.available()){
    String cmd = softwareSerialReadStringUntil('\n');

    if(cmd.startsWith("getTemp")){
      float temp = dht.readTemperature();
      float humidity = dht.readHumidity();
      String toSend = "returnTemp," + String(temp) + "," + String(humidity);
      Serial.println(toSend);
      nanoSerial.println(toSend);
    }
    
    if(cmd.startsWith("getTime")){
      t = rtc.getTime();
      String toSend = "returnTime," + String(t.hour) +","+ String(t.min) +","+ String(t.sec) +","+ String(t.date) +","+ String(t.mon) +","+ String(t.year);
      nanoSerial.println(toSend);
    }

    if(cmd.startsWith("setTime")){//"setTime,12,38,41,19,08,20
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

      rtc.halt(false);
      rtc.writeProtect(false);
  
      rtc.setDOW(FRIDAY);        // Set Day-of-Week to FRIDAY
      rtc.setTime(ho, mi, se);     // Set the time to 12:00:00 (24hr format)
      rtc.setDate(da, mo, ye);   // Set the
      
      rtc.writeProtect(true);
    }
    
  }
}
