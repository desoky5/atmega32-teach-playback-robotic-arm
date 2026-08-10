/*
 * EEPROM_int.h
 *
 *  Created on: Aug 9, 2026
 *      Author: Omar Desoky
 */

#ifndef HAL_EEPROM_EEPROM_INT_H_
#define HAL_EEPROM_EEPROM_INT_H_

#define EEPROM_OK     1
#define EEPROM_FAIL   0

/* Returns EEPROM_OK if every TWI step ACKed as expected, EEPROM_FAIL otherwise */
u8 HEEPROM_u8WriteByte(u8 A_u8Byte, u8 A_u8SLAadd, u16 A_u16wordAdd);

/* Data is written back through PtrData; return value is EEPROM_OK / EEPROM_FAIL */
u8 HEEPROM_u8ReadByte(u8 A_u8SLAadd, u16 A_u16wordAdd, u8* PtrData);

#endif /* HAL_EEPROM_EEPROM_INT_H_ */
