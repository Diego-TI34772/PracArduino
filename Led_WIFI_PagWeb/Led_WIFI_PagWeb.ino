#include <ESP8266WiFi.h>
#define pinLed D0
  String ssid ="AAA";
  String password = "3G8ZE7Bq";
  WiFiServer server(80);
  int estado = 0;

void setup() {
  // Inicia Serial
  Serial.begin(115200); //Recuerda que la ventana del puerto serie debe tener los mismo baudios
  Serial.println("\n");

  pinMode(pinLed, OUTPUT);
  //Conexion WiFi
  WiFi.begin(ssid, password);
  
  // CONEXION WIFI
  while(WiFi.status() != WL_CONNECTED){
    delay(500); // cada 0.5 segundos
    Serial.print("*"); // aumentara un asterisco para marcar los intentos realiazados
    }
      
    Serial.println("------------------------------------------------------------");
    Serial.print("Conectado a la red WiFi: ");
    Serial.println(WiFi.SSID());
    Serial.print("IP: ");
    Serial.println(WiFi.localIP());
    Serial.print("macAddress: ");
    Serial.println(WiFi.macAddress());
    Serial.println("------------------------------------------------------------");
 server.begin(); //levanta servidor
 digitalWrite(pinLed, 0);
}

void loop() {
  WiFiClient client =  server.available(); //objeto de la clase WiFiClient
  //avaible() detecta un cliente nuevo del objeto en la clase WiFiClient

    if(!client){
      return;
    }
    
  Serial.println("Nuevo cliente conectado...");
  while(!client.available()){
    delay(1); //espera un cliente disponible
  }
  String peticion = client.readStringUntil('\r'); // lee la peticion del cliente
  Serial.println(peticion);
  client.flush(); //limpia la peticion del cliente
  
  if(peticion.indexOf('LED=ON') != -1)
    estado = 1;
  if(peticion.indexOf('LED=OFF') != -1)
    estado = 0;
    

    digitalWrite(pinLed, estado);

  client.println("HTTP/1.1 200 OK");
  client.println("");
  client.println("");
  client.println("");
  client.println("");
  //INICIA LA PAGINA
  client.println("<!DOCTYPE html><html><head><meta charset='utf-8'>");
  client.println("<meta name='viewport' content='width=device-width, initial-scale=1'><title>INDEX</title></head>");
  client.println("<body><div><h1>Prueba</h1>");
  client.println("<h2>El led esta encendido </h2>");
  client.println("<button type='button' onclick=location.href='/LED=OFF'> apagar </button>");
  client.println("<button type='button' onclick=location.href='/LED=ON'> encender</button>");
  client.println("</div></body></html>");
//FIN DE LA PAGINA
    delay(10);
    Serial.println("peticion finalizada");
    Serial.println("");

    

  
}
