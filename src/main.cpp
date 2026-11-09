#include <Arduino.h>
#include <ESP32Servo.h>

// PINES
#define RED_LED     12
#define GREEN_LED   13
#define BLUE_LED    14
#define SERVO1_PIN  21
#define SERVO2_PIN  22

// TIEMPOS
#define TICK_ROJO      1000
#define TICK_VERDE     5000
#define TICK_BLUE      10000
#define TICK_SERVO     15

// 0 = vTaskDelay, 1 = vTaskDelayUntil
#define DELAY_TYPE 1

// Funcion para el tipo de delay, en caso de ser "Until" recibe el last time y el valor del delay y en caso de ser regular solo recibe el 
// tick del delay.
void espera(TickType_t &last, uint32_t ms)
{
  if(DELAY_TYPE == 0)
  {
    vTaskDelay(pdMS_TO_TICKS(ms));
  }
  if(DELAY_TYPE == 1)
  { // Si vTaskDelayUntil se atrasa no duerme y regresa pdFALSE lo que hace saltar al watchdog asi que se "forza" un delay de 1 segundo
    if((xTaskDelayUntil(&last, pdMS_TO_TICKS(ms))) == pdFALSE)
    {
      last = xTaskGetTickCount();
      vTaskDelay(1);
    }
  }
}
// Servos
Servo servo1, servo2;

// Estados de los leds
bool RED_STATE = false, GREEN_STATE = false, BLUE_STATE = false;

// Variables de posicion y direccion de los servos
int pos1 = 0, dir1 = 1;
int pos2 = 0, dir2 = 1;

// Control y escritura de leds
void control_led(uint32_t led, bool &state, const char *name)
{
  state = !state;
  digitalWrite(led, state);
  Serial.print(" LED ");
  Serial.print(name);
  Serial.println(state ? ": ON" : ": OFF");
}

// Control y escritura de servos
void control_servo(Servo &Serv, int &pos, int &dir, const char *name)
{
  if (pos == 0)
  {
    Serial.print(" Servo #");
    Serial.print(name);
    Serial.println(": 0 -> 180");
    dir = 1;
  }
  if (pos == 180)
  {
    Serial.print(" Servo #");
    Serial.print(name);
    Serial.println(": 180 -> 0");
    dir = -1;
  }
  Serv.write(pos);
  pos += dir;
}

// Tasks, dentro de cada una se llama la función que tienen asignada y la macro de espera para su delay
void task_red(void *pv)
{
  TickType_t last = xTaskGetTickCount();
  for (;;)
  {
    control_led(RED_LED, RED_STATE, "ROJO");
    espera(last, TICK_ROJO);
  }
}

void task_green(void *pv)
{
  TickType_t last = xTaskGetTickCount();
  for (;;)
  {
    control_led(GREEN_LED, GREEN_STATE, "VERDE");
    espera(last, TICK_VERDE);
  }
}

void task_blue(void *pv)
{
  TickType_t last = xTaskGetTickCount();
  for (;;)
  {
    control_led(BLUE_LED, BLUE_STATE, "BLUE");
    espera(last, TICK_BLUE);
  }
}

void task_servo1(void *pv)
{
  TickType_t last = xTaskGetTickCount();
  for (;;)
  {
    control_servo(servo1, pos1, dir1, "1");
    espera(last, TICK_SERVO);
  }
}

void task_servo2(void *pv)
{
  TickType_t last = xTaskGetTickCount();
  for (;;)
  {
    control_servo(servo2, pos2, dir2, "2");
    espera(last, TICK_SERVO);
  }
}

// Setup de pines, servos y creacion de tareas
void setup()
{
  Serial.begin(115200);

  pinMode(RED_LED, OUTPUT);
  digitalWrite(RED_LED, LOW);
  pinMode(GREEN_LED, OUTPUT);
  digitalWrite(GREEN_LED, LOW);
  pinMode(BLUE_LED, OUTPUT);
  digitalWrite(BLUE_LED, LOW);

  servo1.setPeriodHertz(50);
  servo1.attach(SERVO1_PIN, 500, 2400);
  servo2.setPeriodHertz(50);
  servo2.attach(SERVO2_PIN, 500, 2400);

  // xTaskCreate(funcion, nombre, tamano de stack, parametro, prioridad, handle)
  xTaskCreate(task_red,    "RED",    4096, NULL, 1, NULL);
  xTaskCreate(task_green,  "GREEN",  4096, NULL, 1, NULL);
  xTaskCreate(task_blue,   "BLUE",   4096, NULL, 1, NULL);
  xTaskCreate(task_servo1, "SERVO1", 4096, NULL, 1, NULL);
  xTaskCreate(task_servo2, "SERVO2", 4096, NULL, 1, NULL);
}

// Las tasks de RTOS realizan todo el funcionamiento asi que el loop no se utiliza
void loop()
{
  vTaskDelete(NULL);
}