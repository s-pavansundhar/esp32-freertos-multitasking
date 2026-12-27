#include <Arduino.h>

#define LED1_PIN 2   // Fast blinking LED
#define LED2_PIN 4   // Slow blinking LED

TaskHandle_t Task1Handle = NULL;
TaskHandle_t Task2Handle = NULL;
TaskHandle_t Task3Handle = NULL;

// Task 1: toggle LED 1 every 500 ms
void vTaskLED1(void *pvParameters) {
  pinMode(LED1_PIN, OUTPUT);
  for (;;) {
    digitalWrite(LED1_PIN, !digitalRead(LED1_PIN));
    vTaskDelay(pdMS_TO_TICKS(500));
  }
}

// Task 2: toggle LED 2 every 1000 ms
void vTaskLED2(void *pvParameters) {
  pinMode(LED2_PIN, OUTPUT);
  for (;;) {
    digitalWrite(LED2_PIN, !digitalRead(LED2_PIN));
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

// Task 3: print status every 2000 ms
void vTaskMonitor(void *pvParameters) {
  uint32_t counter = 1;
  for (;;) {
    Serial.print("Task 3: System is running | Count: ");
    Serial.println(counter++);
    vTaskDelay(pdMS_TO_TICKS(2000));
  }
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  xTaskCreate(vTaskLED1,    "LED1_Task",    1024, NULL, 2, &Task1Handle);
  xTaskCreate(vTaskLED2,    "LED2_Task",    1024, NULL, 2, &Task2Handle);
  xTaskCreate(vTaskMonitor, "Monitor_Task", 2048, NULL, 1, &Task3Handle);
}

void loop() {
  // Empty: the FreeRTOS scheduler runs the tasks
}
