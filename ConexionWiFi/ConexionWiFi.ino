
#include <ESP8266WiFi.h>
#include <Ticker.h>

#define ledWifi D0

  String ssid ="AAA";
  String password = "";
  byte cont = 0;
  byte max_intentos = 50;

  Ticker tic_WifiLed;

//Usar un led para indicar que esta conectado
void parpadeoLedWifi(){
  byte estado = digitalRead(ledWifi);
  digitalWrite(ledWifi, !estado);
}


void setup() {
  // Inicia Serial
  pinMode(ledWifi, OUTPUT);
  Serial.begin(115200); //Recuerda que la ventana del puerto serie debe tener los mismo baudios
  Serial.println("\n");
  
  //Conexion WiFi
  WiFi.begin(ssid, password);
  // Mientras el estado sea diferente de conectado o menor a maximos intentos
  
  while(WiFi.status() != WL_CONNECTED and cont < max_intentos){
    cont ++; // suma un intento
    delay(500); // cada 0.5 segundos
    Serial.print("*"); // aumentara un asterisco para marcar los intentos realiazados
    }

    Serial.println("");
    // Si el contador es menor a los maximos intentos requeridos y se conecta imprime valores de coneccion
  tic_WifiLed.attach(0.2, parpadeoLedWifi);
  
  if(cont < max_intentos){
    
    
    Serial.println("------------------------------------------------------------");
    Serial.print("Conectado a la red WiFi: ");
    Serial.println(WiFi.SSID());
    Serial.print("IP: ");
    Serial.println(WiFi.localIP());
    Serial.print("macAddress: ");
    Serial.println(WiFi.macAddress());
    Serial.println("------------------------------------------------------------");
  }
  // Caso contrario imprime menseje de error
  else{
    Serial.println("=====================================================");
    Serial.println("ERROR EN LA CONEXION");
    Serial.println("=====================================================");
    
    }
    tic_WifiLed.detach();
    digitalWrite(ledWifi, HIGH);
}

void loop() {
  

}
