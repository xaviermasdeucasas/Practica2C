#include <Arduino.h>

// Definición de pines
#define LED_PIN 2
#define BTN_SUBIR_FREC 16
#define BTN_BAJAR_FREC 17

// Variables volátiles (se modifican dentro de la interrupción)
volatile uint32_t contador_led = 0;
volatile uint32_t periodo_parpadeo = 500; // Milisegundos iniciales (500ms ON, 500ms OFF)

volatile uint32_t contador_btn_subir = 0;
volatile uint32_t contador_btn_bajar = 0;

const uint32_t TIEMPO_ANTI_REBOTE = 30; // 30 milisegundos para validar pulsación

hw_timer_t * temporizador = NULL;

// Rutina de Servicio de Interrupción (ISR) del Timer
void IRAM_ATTR onTimer() {
  
  // 1. CONTROL DEL LED
  contador_led++;
  if (contador_led >= periodo_parpadeo) {
    digitalWrite(LED_PIN, !digitalRead(LED_PIN)); // Cambia el estado del LED
    contador_led = 0; // Reiniciamos el contador
  }

  // 2. FILTRO ANTI-REBOTES (Debounce) Y CONTROL DE FRECUENCIA
  // Botón para subir la frecuencia (disminuir el periodo)
  if (digitalRead(BTN_SUBIR_FREC) == LOW) {
    contador_btn_subir++;
    // Solo actuamos cuando el contador llega exactamente al tiempo anti-rebote
    if (contador_btn_subir == TIEMPO_ANTI_REBOTE) {
      if (periodo_parpadeo > 50) { 
        periodo_parpadeo -= 50; // Hace que parpadee más rápido
      }
    }
  } else {
    contador_btn_subir = 0; // Si soltamos o hay un rebote, se reinicia el contador
  }

  // Botón para bajar la frecuencia (aumentar el periodo)
  if (digitalRead(BTN_BAJAR_FREC) == LOW) {
    contador_btn_bajar++;
    if (contador_btn_bajar == TIEMPO_ANTI_REBOTE) {
      if (periodo_parpadeo < 2000) {
        periodo_parpadeo += 50; // Hace que parpadee más lento
      }
    }
  } else {
    contador_btn_bajar = 0;
  }
}

void setup() {
  Serial.begin(115200);
  
  pinMode(LED_PIN, OUTPUT);
  pinMode(BTN_SUBIR_FREC, INPUT_PULLUP);
  pinMode(BTN_BAJAR_FREC, INPUT_PULLUP);

  // Configuración del Timer 0
  temporizador = timerBegin(0, 80, true);
  
  // Asociamos la función onTimer a la interrupción
  timerAttachInterrupt(temporizador, &onTimer, true);
  
  // Configuramos la alarma para que salte cada 1000 microsegundos (1 milisegundo)
  timerAlarmWrite(temporizador, 1000, true);
  
  // Habilitamos la alarma
  timerAlarmEnable(temporizador);
  
  Serial.println("Timer iniciado. Usa los botones para cambiar la frecuencia.");
}

void loop() {
  // El loop se queda totalmente vacío. Todo se maneja con el hardware timer.
}