/*
 * adc128s102.c
 *
 *  Created on: 2018/10/09
 *      Author: DokyunBlue owner
 */

#include <msp430.h>
#include <msp430fr5969.h>
#include "user_spi.h"

//-----------------------------------------------------------
unsigned short int adc128s102(unsigned char ch)
//-----------------------------------------------------------
{
	unsigned short int ret = 0;
	CS0_DOWN;
	SCLK_DOWN;
	SCLK_UP;
	SCLK_DOWN;
	SCLK_UP;
	SCLK_DOWN;
	( (ch >> 2) & 0x01 ) ? (MOSI_UP) : (MOSI_DOWN);
	SCLK_UP;
	SCLK_DOWN;
	( (ch >> 1) & 0x01 ) ? (MOSI_UP) : (MOSI_DOWN);
	SCLK_UP;
	SCLK_DOWN;
	( (ch >> 0) & 0x01 ) ? (MOSI_UP) : (MOSI_DOWN);
	SCLK_UP;
	MISO_LATCH(ret, 11);
	SCLK_DOWN;
	SCLK_UP;
	MISO_LATCH(ret, 10);
	SCLK_DOWN;
	SCLK_UP;
	MISO_LATCH(ret, 9);
	SCLK_DOWN;
	SCLK_UP;
	MISO_LATCH(ret, 8);
	SCLK_DOWN;
	SCLK_UP;
	MISO_LATCH(ret, 7);
	SCLK_DOWN;
	SCLK_UP;
	MISO_LATCH(ret, 6);
	SCLK_DOWN;
	SCLK_UP;
	MISO_LATCH(ret, 5);
	SCLK_DOWN;
	SCLK_UP;
	MISO_LATCH(ret, 4);
	SCLK_DOWN;
	SCLK_UP;
	MISO_LATCH(ret, 3);
	SCLK_DOWN;
	SCLK_UP;
	MISO_LATCH(ret, 2);
	SCLK_DOWN;
	SCLK_UP;
	MISO_LATCH(ret, 1);
	SCLK_DOWN;
	SCLK_UP;
	MISO_LATCH(ret, 0);
	CS0_UP;
	return ret;
}

