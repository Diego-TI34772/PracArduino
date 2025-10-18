#define PIN_TRIGGER D1
#define PIN_ECHO D2
float tiempo;
float distancia;
void setup() {
  Serial.begin(9600);
  pinMode(PIN_TRIGGER, OUTPUT);
  pinMode(PIN_ECHO, INPUT);
  

}

void loop() {
  digitalWrite(PIN_TRIGGER, LOW);
  delayMicroseconds(4);
  digitalWrite(PIN_TRIGGER, HIGH); //esto es para generar un pulso
  delayMicroseconds(10);
  digitalWrite(PIN_TRIGGER, LOW); //generamos Trigger(disparo) de 10ms

  tiempo = pulseIn(PIN_ECHO, HIGH);
  distancia = tiempo/58.3;
  Serial.println(distancia);

  delay(1000);
}
