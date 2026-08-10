/*
 * main.c
 *
 *  Created on: Aug 8, 2026
 *      Author: Omar Desoky
 *
 *  Teach-and-playback robotic arm - TEACH MODE (single axis prototype)
 *  Servo1 is simulated with an LED on PORTA PIN0.
 *  PORTA PIN1 = Write-Fail flag LED (toggles on every failed EEPROM write)
 *  PORTA PIN2 = Read-Fail flag LED  (toggles on every failed EEPROM read)
 */
#define F_CPU 8000000UL
#include "../LIB/STD_TYPES.h"
#include "../LIB/BIT_MATH.h"
#include "../MCAL/DIO/DIO_int.h"
#include "../MCAL/EXTI/EXTI_int.h"
#include "../MCAL/GIE/GIE_int.h"
#include "../MCAL/TWI/TWI_int.h"
#include "../HAL/EEPROM/EEPROM_int.h"
#include "../HAL/KPD/KPD_int.h"
#include <util/delay.h>

/* ---------------- Keypad legend ----------------
 * '1' = increment Servo1 angle (held to ramp up)
 * '*' = save current angle as a waypoint (single press, edge-detected)
 * '#' = playback all saved waypoints in order (single press, edge-detected)
 * ------------------------------------------------ */
const u8 KeyMap[KPD_ROWS][KPD_COLS] =
{
    {'1','2','3','A'},
    {'4','5','6','B'},
    {'7','8','9','C'},
    {'*','0','#','D'}
};

/* ---------------- Servo / angle config ---------------- */
#define MAX_ANGLE            180

/* ---------------- Waypoint / EEPROM config ---------------- */
#define BYTES_PER_WAYPOINT   1          /* 1 byte = Servo1 angle only, for now */
#define MAX_WAYPOINTS        256        /* staying within a single 8-bit word address (0-255) */
#define EEPROM_SLA           0x50       /* raw 7-bit address 1010 000; use 0x54 if A2 is tied to VCC */

/* ---------------- Fail-flag LED pins ---------------- */
#define WRITE_FAIL_LED_PIN   DIO_PIN1
#define READ_FAIL_LED_PIN    DIO_PIN2

/* ---------------- Playback timing ---------------- */
#define MS_PER_DEGREE        10         /* how long the LED stays "on" per degree of angle, simulating move time */
#define GAP_BETWEEN_WAYPOINTS_MS 500     /* pause between waypoints so each step is visibly distinct */

int main()
{
    u8  Pressedkey;
    u8  PrevKey       = 0;      /* previous loop's key, used for edge detection on '*' and '#' */
    u8  Servo1_Angle  = 0;      /* current simulated servo angle, 0-180 */
    u8  WaypointCount = 0;      /* how many waypoints saved so far */
    u16 WordAddress;
    u8  WaypointIndex;          /* loop counter for playback */
    u8  PlaybackAngle;          /* angle read back from EEPROM during playback */
    u8  DelayCount;             /* loop counter to build a variable-length delay from a fixed-ms step */
    u8  OpStatus;                /* EEPROM_OK / EEPROM_FAIL from the last write or read */

    MDIO_vInit();
    HKPD_vInit();
    MTWI_vInit();
    MDIO_vSetPortDir(DIO_PORTA, DIO_PORT_OUTPUT);

    while (1)
    {
        Pressedkey = HKPD_u8GetPressedKey(KeyMap);

        switch (Pressedkey)
        {
            case '1':
                /* LED on = simulating "servo1 active" while held */
                MDIO_vSetPinVal(DIO_PORTA, DIO_PIN0, DIO_HIGH);
                if (Servo1_Angle < MAX_ANGLE)
                {
                    Servo1_Angle++;
                }
                _delay_ms(50);   /* paces the ramp so it's readable instead of instantly maxing out */
                break;

            case '*':
                /* Only act on the transition into '*', not every pass while held */
                if (PrevKey != '*' && WaypointCount < MAX_WAYPOINTS)
                {
                    WordAddress = WaypointCount * BYTES_PER_WAYPOINT;

                    OpStatus = HEEPROM_u8WriteByte(Servo1_Angle, EEPROM_SLA, WordAddress);

                    if (OpStatus == EEPROM_FAIL)
                    {
                        MDIO_vTogPinVal(DIO_PORTA, WRITE_FAIL_LED_PIN);
                    }
                    else
                    {
                        WaypointCount++;
                    }
                }
                break;

            case '#':
                /* Only act on the transition into '#', not every pass while held */
                if (PrevKey != '#' && WaypointCount > 0)
                {
                    /* Only play back the most recently saved waypoint */
                    WaypointIndex = WaypointCount - 1;
                    WordAddress   = WaypointIndex * BYTES_PER_WAYPOINT;

                    OpStatus = HEEPROM_u8ReadByte(EEPROM_SLA, WordAddress, &PlaybackAngle);

                    if (OpStatus == EEPROM_FAIL)
                    {
                        MDIO_vTogPinVal(DIO_PORTA, READ_FAIL_LED_PIN);
                    }
                    else
                    {
                        /* "move" to this waypoint: LED on for a duration proportional to angle */
                        MDIO_vSetPinVal(DIO_PORTA, DIO_PIN0, DIO_HIGH);
                        for (DelayCount = 0; DelayCount < PlaybackAngle; DelayCount++)
                        {
                            _delay_ms(MS_PER_DEGREE);
                        }

                        MDIO_vSetPinVal(DIO_PORTA, DIO_PIN0, DIO_LOW);
                    }
                }
                break;

            default:
                MDIO_vSetPinVal(DIO_PORTA, DIO_PIN0, DIO_LOW);
                break;
        }

        PrevKey = Pressedkey;   /* remember this pass's key for next iteration's edge check */
    }

    return 0;
}
