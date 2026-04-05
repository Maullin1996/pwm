#include <Arduino.h>


const int IN1 = 13;
const int IN2 = 12;
const int IN3 = 11;
const int IN4 = 10;
const int ENA = 9;
const int ENB = 6;
const int POT_PIN = A0;

bool motorEncendido = false;

const int encender = 8;
const int apagar = 7;

const int giroIzq = 5;
const int girodere = 4;
bool giroDere = true;

unsigned long ahora = 0;

unsigned long ultimoTiempo[4] = {0,0,0,0};

int debounce = 200;

void setup() {
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(giroIzq, INPUT_PULLUP);
  pinMode(girodere, INPUT_PULLUP);

  pinMode(encender, INPUT_PULLUP);
  pinMode(apagar, INPUT_PULLUP);

  Serial.begin(9600);

  apagarMotores();
}

void loop() {
  ahora = millis();


  if(estadoPin(encender, 0, ahora)){
    Serial.println("Motor encendido");
    motorEncendido=true;
  }

  if(estadoPin(apagar, 1, ahora)){
    Serial.println("Motor apagado");
    motorEncendido=false;
    apagarMotores();
  }
  
  if(estadoPin(giroIzq, 2, ahora)){
    Serial.println("Giro hacia la izquierda");
    giroDere=false;
  }

  if(estadoPin(girodere, 3, ahora)){
    Serial.println("Giro hacia la derecha");
    giroDere=true;
  }

  int rawPwm = analogRead(POT_PIN);
  int velocidad = map(rawPwm, 0, 1023, 0, 255);

  if(motorEncendido){
    if(giroDere){
      digitalWrite(IN1, HIGH);
      digitalWrite(IN2, LOW);
      digitalWrite(IN3, HIGH);
      digitalWrite(IN4, LOW);
    }else{
      digitalWrite(IN1, LOW);
      digitalWrite(IN2, HIGH);
      digitalWrite(IN3, LOW);
      digitalWrite(IN4, HIGH);
    }
    analogWrite(ENA, velocidad);
    analogWrite(ENB, velocidad);
  } else {
    analogWrite(ENA, 0);
    analogWrite(ENB, 0);
  }
}

void apagarMotores(){
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}


bool estadoPin(int pin, int idx, unsigned long ahora){
  if(!digitalRead(pin)){
    if(ahora-ultimoTiempo[idx]>debounce){
      ultimoTiempo[idx] = ahora;
      return true;
    }
  }
  return false;
}