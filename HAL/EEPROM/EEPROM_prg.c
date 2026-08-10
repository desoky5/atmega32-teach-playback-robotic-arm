/*
 * EEPROM_prg.c
 *
 *  Created on: Aug 9, 2026
 *      Author: Omar Desoky
 */
#include "../../LIB/STD_TYPES.h"
#include "../../MCAL/DIO/DIO_int.h"
#include "../../MCAL/TWI/TWI_int.h"

#include <util/delay.h>

void HEEPROM_vWriteByte(u8 A_u8Byte,u8 A_u8SLAadd , u16 A_u16wordAdd)
{
	MTWIT_u8ReSendStartCondition();

	MTWI_u8SendSLA_RW(A_u8SLAadd,TWI_WRITE);

	MTWI_u8SendByte((u8) A_u16wordAdd);

	MTWI_u8SendByte(A_u8Byte);

	MTWIT_u8SendEndCondition();
	_delay_ms(1000);
}


u8 HEEPROM_u8ReadByte(u8 A_u8SLAadd , u16 A_u16wordAdd)

{
	u8 L_u8Data;
	MTWIT_u8ReSendStartCondition();

	MTWI_u8SendSLA_RW(A_u8SLAadd,TWI_WRITE);

	MTWI_u8SendByte((u8) A_u16wordAdd);

	MTWIT_u8ReSendStartCondition();


	MTWI_u8SendSLA_RW(A_u8SLAadd,TWI_READ);

	//Read  one Byte

	MTWI_u8RecieveByte(&L_u8Data,TWI_NACK);

	MTWIT_u8SendEndCondition();
	return L_u8Data;
}





