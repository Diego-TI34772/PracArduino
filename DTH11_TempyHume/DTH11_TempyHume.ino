#include <DHT_U.h>
#include <DHT.h>
// creamos la variable

DHT dht(D1, DHT11);
float temp, hume, temp_f, st;


void setup() {
  /*inicializamos*/
  Serial.begin(9600);
  dht.begin();

}

void loop() {
  /*  */

  hume = dht.readHumidity();
  temp = dht.readTemperature();
  temp_f=dht.readTemperature(true);
  st =dht.computeHeatIndex(temp,hume);

  
  Serial.println("temperatura: " + String(temp)+"°c");
  Serial.println("temperatura fahrenheit: " + String(temp_f) +"°F");
  Serial.println("Humedad: " + String(hume)+ "hr");
  Serial.println("Sensacion Termica: " + String(st) +"~" + "\n\n");

  delay(5000);
}
