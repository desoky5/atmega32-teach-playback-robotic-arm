/*
 * Stepper_int.h
 *
 *  Created on: Aug 3, 2026
 *      Author: Omar Desoky
 */
#ifndef HAL_STEPPER_STEPPER_INT_H_
#define HAL_STEPPER_STEPPER_INT_H_
//the four pins used to control stepper direction are divided into two ports two pins each
#define STEPPER_PORT1 DIO_PORTD
#define STEPPER_PORT2 DIO_PORTC

#define STEPPER_PINK DIO_PIN1
#define STEPPER_BLUE DIO_PIN0
#define STEPPER_YELLOW DIO_PIN2
#define STEPPER_ORANGE DIO_PIN3


void HSTEPPER_vInit();

void HSTEPPER_vRotateCW(f64 A_f64StepDelay);
void HSTEPPER_vRotateCCW(f64 A_f64StepDelay);


void HSTEPPER_vStop();
#endif /* HAL_STEPPER_STEPPER_INT_H_ */
