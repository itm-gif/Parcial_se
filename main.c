#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"

#define LED_VERDE 15
#define LED_AMARILLO 12
#define LED_ROJO 16

#define BOTON 34

volatile int boton_presionado = 0; // Guarda el valor del botón presionado, empieza en 0, se modifica con interrupciones, se usa en el main también.

void IRAM_ATTR boton_isr(void* arg){ // Interrupción que se ejecuta cuando se presiona S1.
    boton_presionado = 1; // El peatón pidió cruzar.
}

void set_leds(int verde, int amarillo, int rojo){ // Controla los leds.

    gpio_set_level(LED_VERDE, verde);
    gpio_set_level(LED_AMARILLO, amarillo);
    gpio_set_level(LED_ROJO, rojo);

}

void app_main(){

gpio_set_direction(LED_VERDE, GPIO_MODE_OUTPUT);
gpio_set_direction(LED_AMARILLO, GPIO_MODE_OUTPUT);
gpio_set_direction(LED_ROJO, GPIO_MODE_OUTPUT);

gpio_set_direction(BOTON, GPIO_MODE_INPUT);
gpio_set_pull_mode(BOTON, GPIO_PULLUP_ONLY);

gpio_set_intr_type(BOTON, GPIO_INTR_NEGEDGE);

gpio_install_isr_service(0);
gpio_isr_handler_add(BOTON, boton_isr, NULL);

while(1){

// VERDE
set_leds(1,0,0);

for(int i=0;i<5;i++){

    if(boton_presionado){
        vTaskDelay(pdMS_TO_TICKS(1000));
        boton_presionado = 0;
        break;
    }

    vTaskDelay(pdMS_TO_TICKS(1000));
}

// AMARILLO
set_leds(0,1,0);
vTaskDelay(pdMS_TO_TICKS(2000));

// ROJO
set_leds(0,0,1);
vTaskDelay(pdMS_TO_TICKS(5000));

}

}
