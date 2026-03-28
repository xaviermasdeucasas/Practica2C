# Práctica 2C - Control de LED y Pulsadores con Hardware Timer

## Objetivo
Desarrollar un programa para ESP32 en PlatformIO que controle el parpadeo de un LED y lea dos pulsadores utilizando exclusivamente las interrupciones de un Hardware Timer, implementando un filtro anti-rebotes por software.

## Funcionamiento del Código
* **Hardware Timer:** Se configura el Timer 0 del ESP32 con un preescalador que genera interrupciones exactamente cada 1 milisegundo.
* **Filtro Anti-rebotes (Debounce):** La ISR (Rutina de Servicio de Interrupción) evalúa el estado de los botones cada milisegundo. Solo si la señal se mantiene estable durante 30ms consecutivos, se valida la pulsación, ignorando el ruido eléctrico y los rebotes mecánicos.
* **Control de Frecuencia:** Un botón reduce el periodo de parpadeo (aumenta la frecuencia) y el otro lo incrementa (reduce la frecuencia) en tramos de 50ms.
* **Eficiencia:** El `loop()` principal está completamente vacío, demostrando que todo el control se realiza en segundo plano de forma no bloqueante mediante el hardware del microcontrolador.