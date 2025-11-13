/*
 * display_7seg.h
 *
 *  Created on: Oct 26, 2025
 *      Author: Acer
 */

#ifndef INC_DISPLAY_7SEG_H_
#define INC_DISPLAY_7SEG_H_

void display7SEG1(int num);
void display7SEG2(int num);
void update();
void updateClockBuffer1(int second1);
void updateClockBuffer2(int second2);

void updateModeDisplay(int mode_number);
void updateValueDisplay(int value);

#endif /* INC_DISPLAY_7SEG_H_ */
