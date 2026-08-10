/*
 * EEPROM_prg.c
 *
 *  Created on: Aug 9, 2026
 *      Author: Omar Desoky
 */
#include "../../LIB/STD_TYPES.h"
#include "../../MCAL/DIO/DIO_int.h"
#include "../../MCAL/TWI/TWI_int.h"
#include "EEPROM_int.h"

#include <util/delay.h>

/* Expected TWI status codes (ATmega32 datasheet, TWI Status Register table) */
#define TWI_START_SENT          0x08
#define TWI_REP_START_SENT      0x10
#define TWI_MTX_SLAW_ACK        0x18   /* SLA+W sent, ACK received   */
#define TWI_MTX_DATA_ACK        0x28   /* Data byte sent, ACK received */
#define TWI_MRX_SLAR_ACK        0x40   /* SLA+R sent, ACK received   */
#define TWI_MRX_DATA_NACK       0x58   /* Data byte received, NACK returned (last/only byte) */

u8 HEEPROM_u8WriteByte(u8 A_u8Byte, u8 A_u8SLAadd, u16 A_u16wordAdd)
{
	u8 L_u8Status;

	L_u8Status = MTWIT_u8ReSendStartCondition();
	if (L_u8Status != TWI_START_SENT && L_u8Status != TWI_REP_START_SENT)
	{
		return EEPROM_FAIL;
	}

	L_u8Status = MTWI_u8SendSLA_RW(A_u8SLAadd, TWI_WRITE);
	if (L_u8Status != TWI_MTX_SLAW_ACK)
	{
		MTWIT_u8SendEndCondition();
		return EEPROM_FAIL;
	}

	L_u8Status = MTWI_u8SendByte((u8) A_u16wordAdd);
	if (L_u8Status != TWI_MTX_DATA_ACK)
	{
		MTWIT_u8SendEndCondition();
		return EEPROM_FAIL;
	}

	L_u8Status = MTWI_u8SendByte(A_u8Byte);
	if (L_u8Status != TWI_MTX_DATA_ACK)
	{
		MTWIT_u8SendEndCondition();
		return EEPROM_FAIL;
	}

	MTWIT_u8SendEndCondition();
	_delay_ms(10);   /* AT24C08 write-cycle time; 10ms is a safe margin over its ~5ms typical spec */

	return EEPROM_OK;
}


u8 HEEPROM_u8ReadByte(u8 A_u8SLAadd, u16 A_u16wordAdd, u8* PtrData)
{
	u8 L_u8Status;

	L_u8Status = MTWIT_u8ReSendStartCondition();
	if (L_u8Status != TWI_START_SENT && L_u8Status != TWI_REP_START_SENT)
	{
		return EEPROM_FAIL;
	}

	L_u8Status = MTWI_u8SendSLA_RW(A_u8SLAadd, TWI_WRITE);
	if (L_u8Status != TWI_MTX_SLAW_ACK)
	{
		MTWIT_u8SendEndCondition();
		return EEPROM_FAIL;
	}

	L_u8Status = MTWI_u8SendByte((u8) A_u16wordAdd);
	if (L_u8Status != TWI_MTX_DATA_ACK)
	{
		MTWIT_u8SendEndCondition();
		return EEPROM_FAIL;
	}

	L_u8Status = MTWIT_u8ReSendStartCondition();
	if (L_u8Status != TWI_REP_START_SENT)
	{
		MTWIT_u8SendEndCondition();
		return EEPROM_FAIL;
	}

	L_u8Status = MTWI_u8SendSLA_RW(A_u8SLAadd, TWI_READ);
	if (L_u8Status != TWI_MRX_SLAR_ACK)
	{
		MTWIT_u8SendEndCondition();
		return EEPROM_FAIL;
	}

	/* Read one byte, NACK it since it's the only/last byte we want */
	L_u8Status = MTWI_u8RecieveByte(PtrData, TWI_NACK);
	if (L_u8Status != TWI_MRX_DATA_NACK)
	{
		MTWIT_u8SendEndCondition();
		return EEPROM_FAIL;
	}

	MTWIT_u8SendEndCondition();
	return EEPROM_OK;
}
