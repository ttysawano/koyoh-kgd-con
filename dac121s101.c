/*
 * user_spi.h
 *
 *  Created on: 2018/08/28
 *      Author: DokyunBlue owner
 */

#include <msp430.h>
#include <msp430fr5969.h>
#include "user_spi.h"

//-------------------------------------
void DAC121S101(unsigned char CSnumber, unsigned char data_H, unsigned char data_L)
//-------------------------------------
{
	SCLK_DOWN;
	switch(CSnumber){
	    case 0:
	        CS0_DOWN;
	        break;
	    case 1:
	        CS1_DOWN;
	        break;
        case 2:
            CS2_DOWN;
            break;
        case 3:
            CS3_DOWN;
            break;
        case 4:
            CS4_DOWN;
            break;
	}
	SCLK_UP;
	( (data_H >> 7) & 0x01 ) ? (MOSI_UP) : (MOSI_DOWN);
	SCLK_DOWN;
	SCLK_UP;
	( (data_H >> 6) & 0x01 ) ? (MOSI_UP) : (MOSI_DOWN);
	SCLK_DOWN;
	SCLK_UP;
	( (data_H >> 5) & 0x01 ) ? (MOSI_UP) : (MOSI_DOWN);
	SCLK_DOWN;
	SCLK_UP;
	( (data_H >> 4) & 0x01 ) ? (MOSI_UP) : (MOSI_DOWN);
	SCLK_DOWN;
	SCLK_UP;
	( (data_H >> 3) & 0x01 ) ? (MOSI_UP) : (MOSI_DOWN);
	SCLK_DOWN;
	SCLK_UP;
	( (data_H >> 2) & 0x01 ) ? (MOSI_UP) : (MOSI_DOWN);
	SCLK_DOWN;
	SCLK_UP;
	( (data_H >> 1) & 0x01 ) ? (MOSI_UP) : (MOSI_DOWN);
	SCLK_DOWN;
	SCLK_UP;
	( (data_H >> 0) & 0x01 ) ? (MOSI_UP) : (MOSI_DOWN);
	SCLK_DOWN;
	SCLK_UP;
	( (data_L >> 7) & 0x01 ) ? (MOSI_UP) : (MOSI_DOWN);
	SCLK_DOWN;
	SCLK_UP;
	( (data_L >> 6) & 0x01 ) ? (MOSI_UP) : (MOSI_DOWN);
	SCLK_DOWN;
	SCLK_UP;
	( (data_L >> 5) & 0x01 ) ? (MOSI_UP) : (MOSI_DOWN);
	SCLK_DOWN;
	SCLK_UP;
	( (data_L >> 4) & 0x01 ) ? (MOSI_UP) : (MOSI_DOWN);
	SCLK_DOWN;
	SCLK_UP;
	( (data_L >> 3) & 0x01 ) ? (MOSI_UP) : (MOSI_DOWN);
	SCLK_DOWN;
	SCLK_UP;
	( (data_L >> 2) & 0x01 ) ? (MOSI_UP) : (MOSI_DOWN);
	SCLK_DOWN;
	SCLK_UP;
	( (data_L >> 1) & 0x01 ) ? (MOSI_UP) : (MOSI_DOWN);
	SCLK_DOWN;
	SCLK_UP;
	( (data_L >> 0) & 0x01 ) ? (MOSI_UP) : (MOSI_DOWN);
	SCLK_DOWN;
    switch(CSnumber){
        case 0:
            CS0_UP;
            break;
        case 1:
            CS1_UP;
            break;
        case 2:
            CS2_UP;
            break;
        case 3:
            CS3_UP;
            break;
        case 4:
            CS4_UP;
            break;
    }
	SCLK_UP;
}

