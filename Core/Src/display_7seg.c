/*
 * led_traffic.c
 *
 *  Created on: Oct 26, 2025
 *      Author: Acer
 */

#include "display_7seg.h"

#include "main.h"


const uint8_t digit_patterns[10] = {
    0x3F, // 0: a,b,c,d,e,f
    0x06, // 1: b,c
    0x5B, // 2: a,b,g,e,d
    0x4F, // 3: a,b,g,c,d
    0x66, // 4: f,g,b,c
    0x6D, // 5: a,f,g,c,d
    0x7D, // 6: a,f,g,e,d,c
    0x07, // 7: a,b,c
    0x7F, // 8: all segments
    0x6F  // 9: a,b,c,d,f,g
};



void display7SEG1(int num) {
    if (num < 0 || num > 9) num = 0;  
    uint8_t pattern = digit_patterns[num];
    HAL_GPIO_WritePin(a1_GPIO_Port, a1_Pin, (pattern & 0x01) ? GPIO_PIN_RESET : GPIO_PIN_SET);
    HAL_GPIO_WritePin(b1_GPIO_Port, b1_Pin, (pattern & 0x02) ? GPIO_PIN_RESET : GPIO_PIN_SET);
    HAL_GPIO_WritePin(c1_GPIO_Port, c1_Pin, (pattern & 0x04) ? GPIO_PIN_RESET : GPIO_PIN_SET);
    HAL_GPIO_WritePin(d1_GPIO_Port, d1_Pin, (pattern & 0x08) ? GPIO_PIN_RESET : GPIO_PIN_SET);
    HAL_GPIO_WritePin(e1_GPIO_Port, e1_Pin, (pattern & 0x10) ? GPIO_PIN_RESET : GPIO_PIN_SET);
    HAL_GPIO_WritePin(f1_GPIO_Port, f1_Pin, (pattern & 0x20) ? GPIO_PIN_RESET : GPIO_PIN_SET);
    HAL_GPIO_WritePin(g1_GPIO_Port, g1_Pin, (pattern & 0x40) ? GPIO_PIN_RESET : GPIO_PIN_SET);
}

void display7SEG2(int num) {
    if (num < 0 || num > 9) num = 0;  
    uint8_t pattern = digit_patterns[num];
    HAL_GPIO_WritePin(a_GPIO_Port, a_Pin, (pattern & 0x01) ? GPIO_PIN_RESET : GPIO_PIN_SET);
    HAL_GPIO_WritePin(b_GPIO_Port, b_Pin, (pattern & 0x02) ? GPIO_PIN_RESET : GPIO_PIN_SET);
    HAL_GPIO_WritePin(c_GPIO_Port, c_Pin, (pattern & 0x04) ? GPIO_PIN_RESET : GPIO_PIN_SET);
    HAL_GPIO_WritePin(d_GPIO_Port, d_Pin, (pattern & 0x08) ? GPIO_PIN_RESET : GPIO_PIN_SET);
    HAL_GPIO_WritePin(e_GPIO_Port, e_Pin, (pattern & 0x10) ? GPIO_PIN_RESET : GPIO_PIN_SET);
    HAL_GPIO_WritePin(f_GPIO_Port, f_Pin, (pattern & 0x20) ? GPIO_PIN_RESET : GPIO_PIN_SET);
    HAL_GPIO_WritePin(g_GPIO_Port, g_Pin, (pattern & 0x40) ? GPIO_PIN_RESET : GPIO_PIN_SET);
}
const int MAX_LED = 2;

int index_led_1 = 0;
int led_buffer1[2] = {0, 0};

void update7SEG1(int index){
    HAL_GPIO_WritePin(EN0_GPIO_Port, EN0_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(EN1_GPIO_Port, EN1_Pin, GPIO_PIN_SET);
    
    if(index == 0){
        display7SEG1(led_buffer1[0]);
        HAL_GPIO_WritePin(EN0_GPIO_Port, EN0_Pin, GPIO_PIN_RESET);
    }
    else if(index == 1){
        display7SEG1(led_buffer1[1]);
        HAL_GPIO_WritePin(EN1_GPIO_Port, EN1_Pin, GPIO_PIN_RESET);
    }
}

void updateClockBuffer1(int second1){
    led_buffer1[0] = second1 / 10;
    led_buffer1[1] = second1 % 10;
}

int index_led_2 = 0;
int led_buffer2[2] = {0, 0};

void update7SEG2(int index){
    HAL_GPIO_WritePin(EN2_GPIO_Port, EN2_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(EN3_GPIO_Port, EN3_Pin, GPIO_PIN_SET);
    
    if(index == 0){
        display7SEG2(led_buffer2[0]);
        HAL_GPIO_WritePin(EN2_GPIO_Port, EN2_Pin, GPIO_PIN_RESET);
    }
    else if(index == 1){
        display7SEG2(led_buffer2[1]);
        HAL_GPIO_WritePin(EN3_GPIO_Port, EN3_Pin, GPIO_PIN_RESET);
    }
}

void updateClockBuffer2(int second2){
    led_buffer2[0] = second2 / 10;
    led_buffer2[1] = second2 % 10;
}

