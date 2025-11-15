#define POTENCIOMETRO A0
#define LED_ROJO 12
#define LED_VERDE 11
#define BUZZER 10
#define FCM long(1023) // Frecuencia Cardiaca Máxima (usada como umbral)

int valor;

void setup() {
  // Configuración de pines de salida y entrada
  pinMode(LED_ROJO, OUTPUT);
  pinMode(LED_VERDE, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(POTENCIOMETRO, INPUT);
  
  Serial.begin(9600);
}

void loop() {
  // Lectura del valor del potenciómetro (0 a 1023)
  valor = analogRead(POTENCIOMETRO);
  Serial.println(valor);

  if (valor >= 80 && valor <= 100) { // Nivel Óptimo: Luz verde constante
    digitalWrite(LED_VERDE, HIGH);
    digitalWrite(LED_ROJO, LOW);
    noTone(BUZZER);
  } else if (valor > 0 && valor < 80) { // Nivel Bajo: Luz roja parpadea y buzzer lento
    digitalWrite(LED_VERDE, LOW);
    digitalWrite(LED_ROJO, HIGH);
    // Tono por 500 ms. Se detiene automáticamente.
    tone(BUZZER, 440); 
    delay(500);
    
    digitalWrite(LED_ROJO, LOW);
    // noTone() no es necesario aquí, ya que la duración lo detiene.
    delay(500);
  } else if (valor > 100 && valor < FCM) { // Nivel Alto: Led rojo parpadea y buzzer rápido
    digitalWrite(LED_VERDE, LOW);
    digitalWrite(LED_ROJO, HIGH);
    // Tono por 200 ms (más rápido). Se detiene automáticamente.
    tone(BUZZER, 440); 
    delay(200);
    
    digitalWrite(LED_ROJO, LOW);
    // noTone() no es necesario aquí, ya que la duración lo detiene.
    delay(200);
  } else if (valor == 0) { // MUERTE CLINICA: Led rojo y buzzer de forma constante
    digitalWrite(LED_VERDE, LOW);
    digitalWrite(LED_ROJO, HIGH);
    // Tono constante (sin duración)
    tone(BUZZER, 440); 
  } else if (valor >= FCM) { // Nivel EXTREMO (Mayor o igual a FCM): Led rojo constante y buzzer de alta frecuencia
    digitalWrite(LED_VERDE, LOW);
    digitalWrite(LED_ROJO, HIGH);
    // Tono constante (sin duración) con frecuencia alta
    tone(BUZZER, 900); 
  }
}