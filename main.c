/*
 * KGDproto_CON_ver0.6
 *
 *  Created on: 2019/06/04
 *      Author: DokyunBlue owner
 *      perfect version
 */










#include <msp430.h> 
#include <msp430fr5969.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <KGDproto_CON_Function.h>
#include <CommonFunction.h>
#include "user_spi.h"
#include "adc128s102.h"
#include "dac121s101.h"

/**
 * main.c
 */
int main(void)
{
    WDTCTL = WDTPW | WDTHOLD;   // stop watchdog timer
    FRCTL0 = FRCTLPW | NWAITS_1;

    Init_GPIO();
    Init_ClkSys();
    Init_TimerA0();
    Init_TimerA1();
    Init_TimerB0();
    Init_UCA0();
    Init_UCA1();
    Init_DMA0();
    Init_DMA1();
    Init_hen();
    Init_LCarray();
    Init_LCinfo();
    Init_SendSeqCnt();



    __enable_interrupt();
    RcvCnt = 0;
    RejCnt = 0;
    ActCnt = 0;
    CRCErrCnt = 0;
    grbdist = 0;
    countg = 0;
    LC64msCnt = 0;
    LC1024msdst = 0;
    festatus = 0;
//    hkdebug = 0;
//    hkdebug1 = 0;
    CPUState = 0;

    for(;;){

        switch(MainProcFlag << 5){

            case MPF_64msProc_Shifted:
                MainProcFlag &= ~MPF_64msProc;
//                LCFE();
                break;

            case MPF_1sProc_Shifted:
                MainProcFlag &= ~MPF_1sProc;
//                LCFE();
                GetLocalTime();
                CollHK();
                EncHKLen = MakeComHK();
//                SendHKOBC(EncHKLen);
//                LCFE();
                break;

            case MPF_65sProc_Shifted:
                MainProcFlag &= ~MPF_65sProc;

                GetLocalTime();
                CollHK();
                EncHKLen = MakeComHK();
                CtrlHV();
                CtrlDiscThr();
//                LCFE();
                break;

            default:
                break;
        }
        SendDataOBC(EncDataLen);
        CommFE(RcvCmd,DataID,DataNum);
        ProcRcvCmd();
        SendHKOBC(EncHKLen);
        Decode_Slip();
    }
    return 0;
}



//-------------------------------------------------------------------------
// Timer A interrupt
//-------------------------------------------------------------------------
#pragma vector=TIMER0_A1_VECTOR
__interrupt void Timer_A (void){
    SecMaker++;
    TA0CCTL1 &= ~(CCIFG);



    switch(SecMaker){
//        case 0:
//            P4OUT |= BIT0;
//            break;
        case 1:
            P4OUT |=  BIT0;

            break;
        case 128:
            P3OUT |= BIT7;

            LC64msCnt = 15;
            if(((CPUState & CPUS_DAQ) > 0) && (!( CPUState & CPUS_Burst ))){
                LCFE();
            }
            SecMaker = 0;
            MinMaker++;
            MainProcFlag |= MPF_1sProc;
            SecMaker = 0;
            P4OUT &= ~BIT0;
            break;

        case 8:
            P3OUT &= ~BIT7;
            MainProcFlag |= MPF_64msProc;
            LC64msCnt = 0;
            if(((CPUState & CPUS_DAQ) > 0) && (!( CPUState & CPUS_Burst ))){
                LCFE();
            }
            break;

        case (8*2):
            P3OUT &= ~BIT7;
            MainProcFlag |= MPF_64msProc;
            LC64msCnt = 1;
            if(((CPUState & CPUS_DAQ) > 0) && (!( CPUState & CPUS_Burst ))){
                LCFE();
            }
            break;

        case (8*3):
            P3OUT &= ~BIT7;
            MainProcFlag |= MPF_64msProc;
            LC64msCnt = 2;
            if(((CPUState & CPUS_DAQ) > 0) && (!( CPUState & CPUS_Burst ))){
                LCFE();
            }
            break;

        case (8*4):
            P3OUT &= ~BIT7;
            MainProcFlag |= MPF_64msProc;
            LC64msCnt = 3;
            if(((CPUState & CPUS_DAQ) > 0) && (!( CPUState & CPUS_Burst ))){
                LCFE();
            }
            break;

        case (8*5):
            P3OUT &= ~BIT7;
            MainProcFlag |= MPF_64msProc;
            LC64msCnt = 4;
            if(((CPUState & CPUS_DAQ) > 0) && (!( CPUState & CPUS_Burst ))){
                LCFE();
            }
            break;


        case (8*6):
            P3OUT &= ~BIT7;
            MainProcFlag |= MPF_64msProc;
            LC64msCnt = 5;
            if(((CPUState & CPUS_DAQ) > 0) && (!( CPUState & CPUS_Burst ))){
                LCFE();
            }
            break;

        case (8*7):
            P3OUT &= ~BIT7;
            MainProcFlag |= MPF_64msProc;
            LC64msCnt = 6;
            if(((CPUState & CPUS_DAQ) > 0) && (!( CPUState & CPUS_Burst ))){
                LCFE();
            }
            break;

        case (8*8):
            P3OUT &= ~BIT7;
//            P4OUT ^=  BIT0;

            MainProcFlag |= MPF_64msProc;
            LC64msCnt = 7;
            if(((CPUState & CPUS_DAQ) > 0) && (!( CPUState & CPUS_Burst ))){
                LCFE();
            }
            break;
        case (8*9):
            P3OUT &= ~BIT7;
            MainProcFlag |= MPF_64msProc;
            LC64msCnt = 8;
            if(((CPUState & CPUS_DAQ) > 0) && (!( CPUState & CPUS_Burst ))){
                LCFE();
            }
            break;

        case (8*10):
            P3OUT &= ~BIT7;
            MainProcFlag |= MPF_64msProc;
            LC64msCnt = 9;
            if(((CPUState & CPUS_DAQ) > 0) && (!( CPUState & CPUS_Burst ))){
                LCFE();
            }
            break;
        case (8*11):
            P3OUT &= ~BIT7;
            MainProcFlag |= MPF_64msProc;
            LC64msCnt = 10;
            if(((CPUState & CPUS_DAQ) > 0) && (!( CPUState & CPUS_Burst ))){
                LCFE();
            }
            break;
        case (8*12):
            P3OUT &= ~BIT7;
            MainProcFlag |= MPF_64msProc;
            LC64msCnt = 11;
            if(((CPUState & CPUS_DAQ) > 0) && (!( CPUState & CPUS_Burst ))){
                LCFE();
            }
            break;
        case (8*13):
            P3OUT &= ~BIT7;
            MainProcFlag |= MPF_64msProc;
            LC64msCnt = 12;
            if(((CPUState & CPUS_DAQ) > 0) && (!( CPUState & CPUS_Burst ))){
                LCFE();
            }
            break;
        case (8*14):
            P3OUT &= ~BIT7;
            MainProcFlag |= MPF_64msProc;
            LC64msCnt = 13;
            if(((CPUState & CPUS_DAQ) > 0) && (!( CPUState & CPUS_Burst ))){
                LCFE();
            }
            break;

        case (8*15):
            P3OUT &= ~BIT7;

            MainProcFlag |= MPF_64msProc;
            LC64msCnt = 14;
            if(((CPUState & CPUS_DAQ) > 0) && (!( CPUState & CPUS_Burst ))){
                LCFE();
            }
            break;

        default:

            break;
    }
    if(MinMaker > 63){
        MainProcFlag |= MPF_65sProc;
        MinMaker = 0;
    }
}

//-------------------------------------------------------------------------
// UCA0 interrupt
//-------------------------------------------------------------------------
#pragma vector = USCI_A0_VECTOR
__interrupt void USCI_A0_ISR(void) {
    UCA0IFG &= ~UCRXIFG;
    RcvBuf[RcvWp] = UCA0RXBUF;
    if(RcvWp >= (RcvBufSize-1)){
        RcvWp = 0;
    }
    else{
        RcvWp++;
    }
}

//-------------------------------------------------------------------------
// DMA0 interrupt
//-------------------------------------------------------------------------
#pragma vector = DMA_VECTOR
__interrupt void DMA_ISR(void) {
    DMA1CTL &= ~DMAIFG;
    switch(SendOBCFlag){
        case SOF_Data:
            SendOBCFlag &= ~SOF_Data;
            break;

        case SOF_HK:
            SendOBCFlag &= ~SOF_HK;
            break;

        default:
            SendOBCFlag = 0x00;
            break;
    }
}
