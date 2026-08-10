/*
 * EEPROM_int.h
 *
 *  Created on: Aug 9, 2026
 *      Author: Omar Desoky
 */

#ifndef HAL_EEPROM_EEPROM_INT_H_
#define HAL_EEPROM_EEPROM_INT_H_

void HEEPROM_vWriteByte(u8 A_u8Byte,u8 A_u8SLAadd , u16 A_u16wordAdd);
u8 HEEPROM_u8ReadByte(u8 A_u8SLAadd , u16 A_u16wordAdd);
#endif /* HAL_EEPROM_EEPROM_INT_H_ */
