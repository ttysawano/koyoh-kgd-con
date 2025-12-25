/*
 * user_spi.h
 *
 *  Created on: 2018/08/28
 *      Author: DokyunBlue owner
 */

#ifndef USER_SPI_H_
#define USER_SPI_H_

// P1.7, input,  user SPI MISO
// P1.6, output, user SPI MOSI
// P4.6, output, user SPI SCLK
// P3.4, output,  user SPI CS0 for ADC
// P1.5, output,  user SPI CS1 for Thershold_low dac
// P3.1, output,  user SPI CS2 for Thershold_mid dac
// P4.7, output,  user SPI CS3 for Thershold_up dac
// P3.0, output,  user SPI CS4 for HV_control dac
// CSはアイドル時HIGH
// 今回の設定ではSCLKはアイドル時HIGH
#define SCLK_DOWN (P4OUT &=  ~BIT6)
#define SCLK_UP   (P4OUT |=   BIT6)
#define MOSI_DOWN (P1OUT &=  ~BIT6)
#define MOSI_UP   (P1OUT |=   BIT6)
char Buf1,Buf2,Buf3;
#define MISO_LATCH(x, bit) \
    Buf1 = ( (P1IN >> 7 ) & 0x01);\
    Buf2 = ( (P1IN >> 7 ) & 0x01);\
    Buf3 = ( (P1IN >> 7 ) & 0x01);\
    x |= ( (Buf1 & Buf2 || Buf2 & Buf3 || Buf3 & Buf1) << (bit) );
#define CS0_DOWN  (P3OUT &=  ~BIT4)
#define CS0_UP    (P3OUT |=   BIT4)
#define CS1_DOWN  (P1OUT &=  ~BIT5)
#define CS1_UP    (P1OUT |=   BIT5)
#define CS2_DOWN  (P3OUT &=  ~BIT1)
#define CS2_UP    (P3OUT |=   BIT1)
#define CS3_DOWN  (P4OUT &=  ~BIT7)
#define CS3_UP    (P4OUT |=   BIT7)
#define CS4_DOWN  (P3OUT &=  ~BIT0)
#define CS4_UP    (P3OUT |=   BIT0)
#define USER_SPI_INIT \
    P1DIR &= ~BIT7; \
    P1DIR |=  BIT6; \
    P4DIR |=  BIT6; \
    P3DIR |=  BIT4; \
    P3OUT |=  BIT4; \
    P1DIR |=  BIT5; \
    P1OUT |=  BIT5; \
    P3DIR |=  BIT1; \
    P3OUT |=  BIT1; \
    P4DIR |=  BIT7; \
    P4OUT |=  BIT7; \
    P3DIR |=  BIT0; \
    P3OUT |=  BIT0;

#endif /* USER_SPI_H_ */
