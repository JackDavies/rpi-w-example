#include <stdio.h>
#include "pico/stdlib.h"
#include "../utils/src/button.h"
#include "../utils/src/device.h"
#include "../utils/src/macros.h"
#include "defs.h"

int taskId;
int taskCounter = 0;

void task(){
    if (taskCounter <= 2000){
        gpio_put(TASK_LED_PIN, 1);
    }else{
        gpio_put(TASK_LED_PIN, 0);
    }
    
    if (taskCounter > 5000){
        taskCounter = 0;
        device_end_current_task();
    }
    taskCounter++;
}

void button_down(){
    gpio_put(LED_PIN, 1);    
}

void button_up(){
    gpio_put(LED_PIN, 0);    
}

void button_click(){
    device_start_task(taskId);
}

int main(){
    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);
    gpio_init(TASK_LED_PIN);
    gpio_set_dir(TASK_LED_PIN, GPIO_OUT);

    device_init();
    device.sleepTime = 200;

    struct Button button;
    button.pin = BUTTON_PIN;
    button.on_down = button_down;
    button.on_up = button_up;
    button.on_click = button_click;
    button.pull = PULL_DOWN;
    device.buttons[0] = button;
    
    device_startup();
    
    taskId = device_add_task(task, true);
    
    device_run();    
}
