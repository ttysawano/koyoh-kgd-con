/*
 * KGDproto_CON_Function.c
 *
 *  Created on: 2019/06/04
 *      Author: owner
 *      seperate req command
 */

#include <msp430.h>
#include <msp430fr5969.h>
#include <stdio.h>
#include <KGDproto_CON_Function.h>
#include <CommonFunction.h>
#include "user_spi.h"
#include "adc128s102.h"
#include "dac121s101.h"

// ====================================================================================

// ====================================================================================
#pragma PERSISTENT(SecMaker)
unsigned char SecMaker = 0;
#pragma PERSISTENT(MinMaker)
unsigned char MinMaker = 0;

// ====================================================================================

// ====================================================================================
#pragma PERSISTENT(MainProcFlag)
unsigned char  MainProcFlag = 0;  

// ====================================================================================

// ====================================================================================
#pragma PERSISTENT(PPSperS)
unsigned short PPSperS = 0;  
#pragma PERSISTENT(LFXTperPPS)
unsigned short LFXTperPPS = 0;  
#pragma PERSISTENT(LFXTperS)
unsigned short LFXTperS = 0;  
#pragma PERSISTENT(PPSperS_OF)
unsigned short PPSperS_OF = 0;  
#pragma PERSISTENT(LFXTperPPS_OF)
unsigned long LFXTperPPS_OF = 0; 
#pragma PERSISTENT(LFXTperS_OF)
unsigned long LFXTperS_OF = 0; 

// ====================================================================================

// ====================================================================================
#pragma PERSISTENT(PreEncBuf)
unsigned char PreEncBuf[PreEncBufSize] = {0};  
#pragma PERSISTENT(EncDataBuf)
unsigned char EncDataBuf[EncDataBufSize] = {0};    
#pragma PERSISTENT(EncHKBuf)
unsigned char EncHKBuf[EncHKBufSize] = {0};    

// ====================================================================================

// ====================================================================================

#pragma PERSISTENT(RcvBuf)
unsigned char RcvBuf[RcvBufSize] = {0};  
#pragma PERSISTENT(DecBuf)
unsigned char DecBuf[DecBufSize] = {0};    

// ====================================================================================

// ====================================================================================

//#pragma PERSISTENT(LC64msLow)

#pragma PERSISTENT(LC64msLow)
unsigned char LC64msLow[LCBufSize] = {0};  
#pragma PERSISTENT(LC64msMid)
unsigned short LC64msMid[LCBufSize] = {0};  
#pragma PERSISTENT(LC64msUp)
unsigned short LC64msUp[LCBufSize] = {0};  


// ====================================================================================

// ====================================================================================
#pragma PERSISTENT(RcvWp)
unsigned char RcvWp = 0;

// ====================================================================================

// ====================================================================================
//unsigned char  Send_cat = 0;
#pragma PERSISTENT(SendPktCnt)
unsigned char  SendPktCnt = 0;
//unsigned int   Send_pkt_time = 0;
//unsigned short Send_pkt_len = 0;
#pragma PERSISTENT(SendSeqCnt_RetPkt)
unsigned char  SendSeqCnt_RetPkt = 0;
#pragma PERSISTENT(SendSeqCnt_ComHK)
unsigned char  SendSeqCnt_ComHK = 0;
#pragma PERSISTENT(SendSeqCnt_GndHK)
unsigned char  SendSeqCnt_GndHK = 0;
#pragma PERSISTENT(SendSeqCnt_Echo)
unsigned char  SendSeqCnt_Echo = 0;
#pragma PERSISTENT(SendSeqCnt_LC1s)
unsigned char  SendSeqCnt_LC1s = 0;
#pragma PERSISTENT(SendSeqCnt_LC64ms)
unsigned char  SendSeqCnt_LC64ms = 0;
#pragma PERSISTENT(SendSeqCnt_LC8ms)
unsigned char  SendSeqCnt_LC8ms = 0;
#pragma PERSISTENT(SendSeqCnt_LCsigma)
unsigned char  SendSeqCnt_LCsigma = 0;
#pragma PERSISTENT(SendSeqCnt_Iri)
unsigned char  SendSeqCnt_Iri = 0;
#pragma PERSISTENT(SendSeqCnt_SpectrBurst)
unsigned char  SendSeqCnt_SpectrBurst = 0;
#pragma PERSISTENT(SendSeqCnt_SpectrCal)
unsigned char  SendSeqCnt_SpectrCal = 0;


//unsigned char  Send_adu_seg_flg = 0;
#pragma PERSISTENT(SendAduSegCnt)
unsigned short SendAduSegCnt = 0;

// ====================================================================================

// ====================================================================================
//static unsigned char  Recieve_sender = 0;
#pragma PERSISTENT(RcvCat)
unsigned char  RcvCat = 0;
//unsigned char  Recieve_pkt_cnt = 0;
//unsigned int   Recieve_pkt_time = 0;
//unsigned short Recieve_pkt_len = 0;
#pragma PERSISTENT(RcvSeqCnt)
unsigned char  RcvSeqCnt = 0;
//unsigned char  Recieve_adu_seg_flg = 0;
#pragma PERSISTENT(RcvAduSegCnt)
unsigned short RcvAduSegCnt = 0;

// ====================================================================================

// ====================================================================================
#pragma PERSISTENT(DecState)
char DecState = 0;
#pragma PERSISTENT(DecSrcRp)
unsigned char DecSrcRp = 0;
#pragma PERSISTENT(DecDstWp)
unsigned char DecDstWp = 0;
#pragma PERSISTENT(RcvCmd)
unsigned char RcvCmd = 0;
#pragma PERSISTENT(RcvArg)
unsigned char RcvArg[8] = {0};

// ====================================================================================

// ====================================================================================
#pragma PERSISTENT(DataID)
char DataID = 0;

// ====================================================================================

// ====================================================================================
#pragma PERSISTENT(RcvCnt)
unsigned char RcvCnt = 0; 
#pragma PERSISTENT(RejCnt)
unsigned char RejCnt = 0; 
#pragma PERSISTENT(ActCnt)
unsigned char ActCnt = 0; 
#pragma PERSISTENT(CRCErrCnt)
unsigned char CRCErrCnt = 0; 
//#pragma PERSISTENT(fedata)

#pragma PERSISTENT(SB_time)
unsigned char SB_time = 0; 
// ====================================================================================

// ====================================================================================
#pragma PERSISTENT(LC64msLowCON)
unsigned short LC64msLowCON = 0; 
//#pragma PERSISTENT(LC64msLowCON)

//#pragma PERSISTENT(LC64msLowCONOF)

//#pragma PERSISTENT(LC64msMidCON)

//#pragma PERSISTENT(LC64msMidCONOF)

//#pragma PERSISTENT(LC64msUpCON)

//#pragma PERSISTENT(LC64msUpCONOF)


#pragma PERSISTENT(LC64msMidCON)
unsigned short LC64msMidCON = 0; 
#pragma PERSISTENT(LC64msUpCON)
unsigned short LC64msUpCON = 0; 

#pragma PERSISTENT(LC1024msUp)
unsigned short LC1024msUp = 0; 
#pragma PERSISTENT(LC1024msMid)
unsigned short LC1024msMid = 0; 
#pragma PERSISTENT(LC1024msLow)
unsigned short LC1024msLow = 0; 

#pragma PERSISTENT(LC1024msLowBuf)
unsigned short LC1024msLowBuf[grbsize] = {0};  
#pragma PERSISTENT(LC1024msMidBuf)
unsigned short LC1024msMidBuf[grbsize] = {0};  
#pragma PERSISTENT(LC1024msUpBuf)
unsigned short LC1024msUpBuf[grbsize] = {0};  

#pragma PERSISTENT(grbavrdata)
unsigned short grbavrdata = 0; 
#pragma PERSISTENT(grbdist)
unsigned char grbdist = 0; 
#pragma PERSISTENT(grbsumLow)
unsigned short grbsumLow = 0; 
#pragma PERSISTENT(grbsumMid)
unsigned short grbsumMid = 0; 
#pragma PERSISTENT(grbsumUp)
unsigned short grbsumUp = 0; 
#pragma PERSISTENT(grbavrLow)
float grbavrLow = 0; 
#pragma PERSISTENT(grbavrMid)
float grbavrMid = 0; 
#pragma PERSISTENT(grbavrUp)
float grbavrUp = 0; 
#pragma PERSISTENT(grbavrLow64ms)
float grbavrLow64ms = 0; 
#pragma PERSISTENT(grbavrMid64ms)
float grbavrMid64ms = 0; 
#pragma PERSISTENT(grbavrUp64ms)
float grbavrUp64ms = 0; 

#pragma PERSISTENT(A64sigma)
short A64sigma = 0; //64ms sigma
#pragma PERSISTENT(B64sigma)
short B64sigma = 0; //64ms sigma
#pragma PERSISTENT(C64sigma)
short C64sigma = 0; //64ms sigma
#pragma PERSISTENT(D64sigma)
short D64sigma = 0; //64ms sigma
#pragma PERSISTENT(E64sigma)
short E64sigma = 0; //64ms sigma
#pragma PERSISTENT(F64sigma)
short F64sigma = 0; //64ms sigma
#pragma PERSISTENT(G64sigma)
short G64sigma = 0; //64ms sigma
#pragma PERSISTENT(H64sigma)
short H64sigma = 0; //64ms sigma
#pragma PERSISTENT(I64sigma)
short I64sigma = 0; //64ms sigma
#pragma PERSISTENT(J64sigma)
short J64sigma = 0; //64ms sigma
#pragma PERSISTENT(K64sigma)
short K64sigma = 0; //64ms sigma
#pragma PERSISTENT(L64sigma)
short L64sigma = 0; //64ms sigma
#pragma PERSISTENT(M64sigma)
short M64sigma = 0; //64ms sigma
#pragma PERSISTENT(N64sigma)
short N64sigma = 0; //64ms sigma
#pragma PERSISTENT(O64sigma)
short O64sigma = 0; //64ms sigma
#pragma PERSISTENT(P64sigma)
short P64sigma = 0; //64ms sigma
#pragma PERSISTENT(A1sigma)
short A1sigma = 0; //1s sigma


#pragma PERSISTENT(grbsqrtLow)
unsigned short grbsqrtLow = 0; 
#pragma PERSISTENT(grbsqrtMid)
unsigned short grbsqrtMid = 0; 
#pragma PERSISTENT(grbsqrtUp)
unsigned short grbsqrtUp = 0; 
#pragma PERSISTENT(grb64sqrtLow)
unsigned short grb64sqrtLow = 0; 
#pragma PERSISTENT(grb64sqrtMid)
unsigned short grb64sqrtMid = 0; 
#pragma PERSISTENT(grb64sqrtUp)
unsigned short grb64sqrtUp = 0; 
#pragma PERSISTENT(countg)
unsigned char countg = 0; 
#pragma PERSISTENT(sfmsbin)
unsigned char sfmsbin = 0; //64ms bin
// ====================================================================================

// ====================================================================================
#pragma PERSISTENT(LC64msCnt)
unsigned char LC64msCnt = 0; 
#pragma PERSISTENT(LC1024msdst)
unsigned char LC1024msdst = 0; 

// ====================================================================================

// ====================================================================================
#pragma PERSISTENT(SRT_Thr)
unsigned char SRT_Thr = 0; 
#pragma PERSISTENT(LRT_Thr)
unsigned char LRT_Thr = 0; 
#pragma PERSISTENT(LRT_BinWidth)
unsigned char LRT_BinWidth = 0; 
#pragma PERSISTENT(LRT_FitBins)
unsigned char LRT_FitBins = 0; 
#pragma PERSISTENT(EnblBurstTrig)
unsigned char EnblBurstTrig = 0; 

// ====================================================================================
//LC64 SAVE low
// ====================================================================================
#pragma PERSISTENT(LC64msLowA)
unsigned char LC64msLowA = 0;
#pragma PERSISTENT(LC64msLowAOF)
unsigned char LC64msLowAOF = 0;
#pragma PERSISTENT(LC64msLowB)
unsigned char LC64msLowB = 0;
#pragma PERSISTENT(LC64msLowBOF)
unsigned char LC64msLowBOF = 0;
#pragma PERSISTENT(LC64msLowC)
unsigned char LC64msLowC = 0;
#pragma PERSISTENT(LC64msLowCOF)
unsigned char LC64msLowCOF = 0;
#pragma PERSISTENT(LC64msLowD)
unsigned char LC64msLowD = 0;
#pragma PERSISTENT(LC64msLowDOF)
unsigned char LC64msLowDOF = 0;
#pragma PERSISTENT(LC64msLowE)
unsigned char LC64msLowE = 0;
#pragma PERSISTENT(LC64msLowEOF)
unsigned char LC64msLowEOF = 0;
#pragma PERSISTENT(LC64msLowF)
unsigned char LC64msLowF = 0;
#pragma PERSISTENT(LC64msLowFOF)
unsigned char LC64msLowFOF = 0;
#pragma PERSISTENT(LC64msLowG)
unsigned char LC64msLowG = 0;
#pragma PERSISTENT(LC64msLowGOF)
unsigned char LC64msLowGOF = 0;
#pragma PERSISTENT(LC64msLowH)
unsigned char LC64msLowH = 0;
#pragma PERSISTENT(LC64msLowHOF)
unsigned char LC64msLowHOF = 0;
#pragma PERSISTENT(LC64msLowI)
unsigned char LC64msLowI = 0;
#pragma PERSISTENT(LC64msLowIOF)
unsigned char LC64msLowIOF = 0;
#pragma PERSISTENT(LC64msLowJ)
unsigned char LC64msLowJ = 0;
#pragma PERSISTENT(LC64msLowJOF)
unsigned char LC64msLowJOF = 0;
#pragma PERSISTENT(LC64msLowK)
unsigned char LC64msLowK = 0;
#pragma PERSISTENT(LC64msLowKOF)
unsigned char LC64msLowKOF = 0;
#pragma PERSISTENT(LC64msLowL)
unsigned char LC64msLowL = 0;
#pragma PERSISTENT(LC64msLowLOF)
unsigned char LC64msLowLOF = 0;
#pragma PERSISTENT(LC64msLowM)
unsigned char LC64msLowM = 0;
#pragma PERSISTENT(LC64msLowMOF)
unsigned char LC64msLowMOF = 0;
#pragma PERSISTENT(LC64msLowN)
unsigned char LC64msLowN = 0;
#pragma PERSISTENT(LC64msLowNOF)
unsigned char LC64msLowNOF = 0;
#pragma PERSISTENT(LC64msLowO)
unsigned char LC64msLowO = 0;
#pragma PERSISTENT(LC64msLowOOF)
unsigned char LC64msLowOOF = 0;
#pragma PERSISTENT(LC64msLowP)
unsigned char LC64msLowP = 0;
#pragma PERSISTENT(LC64msLowPOF)
unsigned char LC64msLowPOF = 0;


#pragma PERSISTENT(L64msLowA)
unsigned short L64msLowA = 0;
#pragma PERSISTENT(L64msLowB)
unsigned short L64msLowB = 0;
#pragma PERSISTENT(L64msLowC)
unsigned short L64msLowC = 0;
#pragma PERSISTENT(L64msLowD)
unsigned short L64msLowD = 0;
#pragma PERSISTENT(L64msLowE)
unsigned short L64msLowE = 0;
#pragma PERSISTENT(L64msLowF)
unsigned short L64msLowF = 0;
#pragma PERSISTENT(L64msLowG)
unsigned short L64msLowG = 0;
#pragma PERSISTENT(L64msLowH)
unsigned short L64msLowH = 0;
#pragma PERSISTENT(L64msLowI)
unsigned short L64msLowI = 0;
#pragma PERSISTENT(L64msLowJ)
unsigned short L64msLowJ = 0;
#pragma PERSISTENT(L64msLowK)
unsigned short L64msLowK = 0;
#pragma PERSISTENT(L64msLowL)
unsigned short L64msLowL = 0;
#pragma PERSISTENT(L64msLowM)
unsigned short L64msLowM = 0;
#pragma PERSISTENT(L64msLowN)
unsigned short L64msLowN = 0;
#pragma PERSISTENT(L64msLowO)
unsigned short L64msLowO = 0;
#pragma PERSISTENT(L64msLowP)
unsigned short L64msLowP = 0;
// ====================================================================================
//LC64 SAVE mid
// ====================================================================================
#pragma PERSISTENT(LC64msMidA)
unsigned char LC64msMidA = 0;
#pragma PERSISTENT(LC64msMidAOF)
unsigned char LC64msMidAOF = 0;
#pragma PERSISTENT(LC64msMidB)
unsigned char LC64msMidB = 0;
#pragma PERSISTENT(LC64msMidBOF)
unsigned char LC64msMidBOF = 0;
#pragma PERSISTENT(LC64msMidC)
unsigned char LC64msMidC = 0;
#pragma PERSISTENT(LC64msMidCOF)
unsigned char LC64msMidCOF = 0;
#pragma PERSISTENT(LC64msMidD)
unsigned char LC64msMidD = 0;
#pragma PERSISTENT(LC64msMidDOF)
unsigned char LC64msMidDOF = 0;
#pragma PERSISTENT(LC64msMidE)
unsigned char LC64msMidE = 0;
#pragma PERSISTENT(LC64msMidEOF)
unsigned char LC64msMidEOF = 0;
#pragma PERSISTENT(LC64msMidF)
unsigned char LC64msMidF = 0;
#pragma PERSISTENT(LC64msMidFOF)
unsigned char LC64msMidFOF = 0;
#pragma PERSISTENT(LC64msMidG)
unsigned char LC64msMidG = 0;
#pragma PERSISTENT(LC64msMidGOF)
unsigned char LC64msMidGOF = 0;
#pragma PERSISTENT(LC64msMidH)
unsigned char LC64msMidH = 0;
#pragma PERSISTENT(LC64msMidHOF)
unsigned char LC64msMidHOF = 0;
#pragma PERSISTENT(LC64msMidI)
unsigned char LC64msMidI = 0;
#pragma PERSISTENT(LC64msMidIOF)
unsigned char LC64msMidIOF = 0;
#pragma PERSISTENT(LC64msMidJ)
unsigned char LC64msMidJ = 0;
#pragma PERSISTENT(LC64msMidJOF)
unsigned char LC64msMidJOF = 0;
#pragma PERSISTENT(LC64msMidK)
unsigned char LC64msMidK = 0;
#pragma PERSISTENT(LC64msMidKOF)
unsigned char LC64msMidKOF = 0;
#pragma PERSISTENT(LC64msMidL)
unsigned char LC64msMidL = 0;
#pragma PERSISTENT(LC64msMidLOF)
unsigned char LC64msMidLOF = 0;
#pragma PERSISTENT(LC64msMidM)
unsigned char LC64msMidM = 0;
#pragma PERSISTENT(LC64msMidMOF)
unsigned char LC64msMidMOF = 0;
#pragma PERSISTENT(LC64msMidN)
unsigned char LC64msMidN = 0;
#pragma PERSISTENT(LC64msMidNOF)
unsigned char LC64msMidNOF = 0;
#pragma PERSISTENT(LC64msMidO)
unsigned char LC64msMidO = 0;
#pragma PERSISTENT(LC64msMidOOF)
unsigned char LC64msMidOOF = 0;
#pragma PERSISTENT(LC64msMidP)
unsigned char LC64msMidP = 0;
#pragma PERSISTENT(LC64msMidPOF)
unsigned char LC64msMidPOF = 0;

#pragma PERSISTENT(L64msMidA)
unsigned short L64msMidA = 0;
#pragma PERSISTENT(L64msMidB)
unsigned short L64msMidB = 0;
#pragma PERSISTENT(L64msMidC)
unsigned short L64msMidC = 0;
#pragma PERSISTENT(L64msMidD)
unsigned short L64msMidD = 0;
#pragma PERSISTENT(L64msMidE)
unsigned short L64msMidE = 0;
#pragma PERSISTENT(L64msMidF)
unsigned short L64msMidF = 0;
#pragma PERSISTENT(L64msMidG)
unsigned short L64msMidG = 0;
#pragma PERSISTENT(L64msMidH)
unsigned short L64msMidH = 0;
#pragma PERSISTENT(L64msMidI)
unsigned short L64msMidI = 0;
#pragma PERSISTENT(L64msMidJ)
unsigned short L64msMidJ = 0;
#pragma PERSISTENT(L64msMidK)
unsigned short L64msMidK = 0;
#pragma PERSISTENT(L64msMidL)
unsigned short L64msMidL = 0;
#pragma PERSISTENT(L64msMidM)
unsigned short L64msMidM = 0;
#pragma PERSISTENT(L64msMidN)
unsigned short L64msMidN = 0;
#pragma PERSISTENT(L64msMidO)
unsigned short L64msMidO = 0;
#pragma PERSISTENT(L64msMidP)
unsigned short L64msMidP = 0;
// ====================================================================================
//LC64 SAVE up
// ====================================================================================
#pragma PERSISTENT(LC64msUpA)
unsigned char LC64msUpA = 0;
#pragma PERSISTENT(LC64msUpAOF)
unsigned char LC64msUpAOF = 0;
#pragma PERSISTENT(LC64msUpB)
unsigned char LC64msUpB = 0;
#pragma PERSISTENT(LC64msUpBOF)
unsigned char LC64msUpBOF = 0;
#pragma PERSISTENT(LC64msUpC)
unsigned char LC64msUpC = 0;
#pragma PERSISTENT(LC64msUpCOF)
unsigned char LC64msUpCOF = 0;
#pragma PERSISTENT(LC64msUpD)
unsigned char LC64msUpD = 0;
#pragma PERSISTENT(LC64msUpDOF)
unsigned char LC64msUpDOF = 0;
#pragma PERSISTENT(LC64msUpE)
unsigned char LC64msUpE = 0;
#pragma PERSISTENT(LC64msUpEOF)
unsigned char LC64msUpEOF = 0;
#pragma PERSISTENT(LC64msUpF)
unsigned char LC64msUpF = 0;
#pragma PERSISTENT(LC64msUpFOF)
unsigned char LC64msUpFOF = 0;
#pragma PERSISTENT(LC64msUpG)
unsigned char LC64msUpG = 0;
#pragma PERSISTENT(LC64msUpGOF)
unsigned char LC64msUpGOF = 0;
#pragma PERSISTENT(LC64msUpH)
unsigned char LC64msUpH = 0;
#pragma PERSISTENT(LC64msUpHOF)
unsigned char LC64msUpHOF = 0;
#pragma PERSISTENT(LC64msUpI)
unsigned char LC64msUpI = 0;
#pragma PERSISTENT(LC64msUpIOF)
unsigned char LC64msUpIOF = 0;
#pragma PERSISTENT(LC64msUpJ)
unsigned char LC64msUpJ = 0;
#pragma PERSISTENT(LC64msUpJOF)
unsigned char LC64msUpJOF = 0;
#pragma PERSISTENT(LC64msUpK)
unsigned char LC64msUpK = 0;
#pragma PERSISTENT(LC64msUpKOF)
unsigned char LC64msUpKOF = 0;
#pragma PERSISTENT(LC64msUpL)
unsigned char LC64msUpL = 0;
#pragma PERSISTENT(LC64msUpLOF)
unsigned char LC64msUpLOF = 0;
#pragma PERSISTENT(LC64msUpM)
unsigned char LC64msUpM = 0;
#pragma PERSISTENT(LC64msUpMOF)
unsigned char LC64msUpMOF = 0;
#pragma PERSISTENT(LC64msUpN)
unsigned char LC64msUpN = 0;
#pragma PERSISTENT(LC64msUpNOF)
unsigned char LC64msUpNOF = 0;
#pragma PERSISTENT(LC64msUpO)
unsigned char LC64msUpO = 0;
#pragma PERSISTENT(LC64msUpOOF)
unsigned char LC64msUpOOF = 0;
#pragma PERSISTENT(LC64msUpP)
unsigned char LC64msUpP = 0;
#pragma PERSISTENT(LC64msUpPOF)
unsigned char LC64msUpPOF = 0;

#pragma PERSISTENT(L64msUpA)
unsigned short L64msUpA = 0;
#pragma PERSISTENT(L64msUpB)
unsigned short L64msUpB = 0;
#pragma PERSISTENT(L64msUpC)
unsigned short L64msUpC = 0;
#pragma PERSISTENT(L64msUpD)
unsigned short L64msUpD = 0;
#pragma PERSISTENT(L64msUpE)
unsigned short L64msUpE = 0;
#pragma PERSISTENT(L64msUpF)
unsigned short L64msUpF = 0;
#pragma PERSISTENT(L64msUpG)
unsigned short L64msUpG = 0;
#pragma PERSISTENT(L64msUpH)
unsigned short L64msUpH = 0;
#pragma PERSISTENT(L64msUpI)
unsigned short L64msUpI = 0;
#pragma PERSISTENT(L64msUpJ)
unsigned short L64msUpJ = 0;
#pragma PERSISTENT(L64msUpK)
unsigned short L64msUpK = 0;
#pragma PERSISTENT(L64msUpL)
unsigned short L64msUpL = 0;
#pragma PERSISTENT(L64msUpM)
unsigned short L64msUpM = 0;
#pragma PERSISTENT(L64msUpN)
unsigned short L64msUpN = 0;
#pragma PERSISTENT(L64msUpO)
unsigned short L64msUpO = 0;
#pragma PERSISTENT(L64msUpP)
unsigned short L64msUpP = 0;
// ====================================================================================

// ====================================================================================
#pragma PERSISTENT(CPUState)
unsigned char CPUState = 0x00;    
#pragma PERSISTENT(Burststate)
unsigned char Burststate = 0x00;
#pragma PERSISTENT(Maskstate)
unsigned char Maskstate = 0x00;
#pragma PERSISTENT(fedata)
unsigned char fedata = 0;
#pragma PERSISTENT(fedataof)
unsigned char fedataof = 0;
#pragma PERSISTENT(festatus)
unsigned char festatus = 0;
#pragma PERSISTENT(sigma)
unsigned char sigma = 0;
#pragma PERSISTENT(sigma64ms)
unsigned char sigma64ms = 0;
#pragma PERSISTENT(sigma_squ)
unsigned short sigma_squ = 0;
#pragma PERSISTENT(sigma64ms_squ)
unsigned short sigma64ms_squ = 0;
#pragma PERSISTENT(bin64ms)
unsigned char bin64ms = 0;
#pragma PERSISTENT(bin1s)
unsigned char bin1s = 0;
#pragma PERSISTENT(hkdebug)
unsigned char hkdebug = 0x00; // new
#pragma PERSISTENT(hkdebug1)
unsigned char hkdebug1 = 0x00; // new
// ====================================================================================

// ====================================================================================
#pragma PERSISTENT(HVCur)
unsigned short HVCur = 0; 
#pragma PERSISTENT(HVVolt)
unsigned short HVVolt = 0; 
#pragma PERSISTENT(HVDAC)
signed short HVDAC = 0;      
#pragma PERSISTENT(Sense5VCur)
unsigned short Sense5VCur = 0;     
#pragma PERSISTENT(Temp1)
unsigned short Temp1 = 0; 
#pragma PERSISTENT(Temp2)
unsigned short Temp2 = 0; 
#pragma PERSISTENT(Temp1_UpLim)
signed char Temp1_UpLim = 0;     
#pragma PERSISTENT(Temp1_LowLim)
signed char Temp1_LowLim = 0;   
#pragma PERSISTENT(HVConSlope_f)
float HVConSlope_f = 0;  
#pragma PERSISTENT(HVConIntcpt_f)
float HVConIntcpt_f = 0; 
#pragma PERSISTENT(ThrLow)
unsigned short ThrLow = 0;  
#pragma PERSISTENT(ThrMid)
unsigned short ThrMid = 0;  
#pragma PERSISTENT(ThrUp)
unsigned short ThrUp = 0;  
#pragma PERSISTENT(SetThrLow)
unsigned short SetThrLow = 0;  
#pragma PERSISTENT(SetThrMid)
unsigned short SetThrMid = 0;  
#pragma PERSISTENT(SetThrUp)
unsigned short SetThrUp = 0;  

// ====================================================================================

// ====================================================================================
#pragma PERSISTENT(EncDataLen)
unsigned short EncDataLen = 0;   
#pragma PERSISTENT(EncHKLen)
unsigned short EncHKLen = 0; 

// ====================================================================================

// ====================================================================================
#pragma PERSISTENT(RetFlag)
unsigned char RetFlag = 0x00;   

// ====================================================================================

// ====================================================================================
#pragma PERSISTENT(SendOBCFlag)
unsigned char SendOBCFlag = 0x00;   

// ====================================================================================

// ====================================================================================
#pragma PERSISTENT(DataNum)
unsigned char DataNum = 0;   


// ====================================================================================

// ====================================================================================
#pragma PERSISTENT(RcvFEBuf)
unsigned char RcvFEBuf[RcvFEBufSize] = {0};   

// ====================================================================================

// ====================================================================================
#pragma PERSISTENT(HVConIntcpt)
signed short HVConIntcpt = 0; 
#pragma PERSISTENT(AvgTemp1)
signed long AvgTemp1 = 0;  
#pragma PERSISTENT(AvgTemp2)
signed long AvgTemp2 = 0;  
#pragma PERSISTENT(HVCon_TempUpLim)
signed short HVCon_TempUpLim = 0;   
#pragma PERSISTENT(HVCon_TempLowLim)
signed short HVCon_TempLowLim = 0;   


/****************************************************************************************/
void Init_ClkSys(){
/****************************************************************************************/
    CSCTL0_H = CSKEY >> 8;                    // Unlock CS registers
    CSCTL1 = DCOFSEL_4 | DCORSEL;             // Set DCO to 16MHz
    CSCTL2 = SELA__LFXTCLK | SELS__DCOCLK | SELM__DCOCLK;  // Set SMCLK = MCLK = DCO
                                              // ACLK = LFXTCLK
    CSCTL3 = DIVA__4 | DIVS__1 | DIVM__2;     // Set ACLK SCLK dividers to 4,MCLK dividers to 2(ACLK;32kHz,SCLK;16MHz,MCLK;8Mhz)
    CSCTL0_H = 0;                             // Lock CS registers
}

/****************************************************************************************/
void Init_LCarray(){
/****************************************************************************************/
    unsigned int LCi = 0;
    for(LCi=0; LCi<16; LCi++);
        LC64msLow[LCi] = 0;
        LC64msMid[LCi] = 0;
        LC64msUp[LCi] = 0;
//        LC1024msLow[LCi] = 0;
//        LC1024msMid[LCi] = 0;
//        LC1024msUp[LCi] = 0;
}

/****************************************************************************************/
void Init_SendSeqCnt(){
/****************************************************************************************/
    SendSeqCnt_LC8ms = 0;
    SendSeqCnt_LC64ms = 0;
    SendSeqCnt_LC1s = 0;
    SendSeqCnt_SpectrBurst = 0;
}


/****************************************************************************************/
void Init_LCinfo(){
/****************************************************************************************/
    int i = 0;
    LC1024msLow = 0;
    LC1024msMid = 0;
    LC1024msUp = 0;
    L64msLowA = 0;
    L64msLowB = 0;
    L64msLowC = 0;
    L64msLowD = 0;
    L64msLowE = 0;
    L64msLowF = 0;
    L64msLowG = 0;
    L64msLowH = 0;
    L64msLowI = 0;
    L64msLowJ = 0;
    L64msLowK = 0;
    L64msLowL = 0;
    L64msLowM = 0;
    L64msLowN = 0;
    L64msLowO = 0;
    L64msLowP = 0;
    L64msMidA = 0;
    L64msMidB = 0;
    L64msMidC = 0;
    L64msMidD = 0;
    L64msMidE = 0;
    L64msMidF = 0;
    L64msMidG = 0;
    L64msMidH = 0;
    L64msMidI = 0;
    L64msMidJ = 0;
    L64msMidK = 0;
    L64msMidL = 0;
    L64msMidM = 0;
    L64msMidN = 0;
    L64msMidO = 0;
    L64msMidP = 0;
    L64msUpA = 0;
    L64msUpB = 0;
    L64msUpC = 0;
    L64msUpD = 0;
    L64msUpE = 0;
    L64msUpF = 0;
    L64msUpG = 0;
    L64msUpH = 0;
    L64msUpI = 0;
    L64msUpJ = 0;
    L64msUpK = 0;
    L64msUpL = 0;
    L64msUpM = 0;
    L64msUpN = 0;
    L64msUpO = 0;
    L64msUpP = 0;

    A64sigma = 0;
    B64sigma = 0;
    C64sigma = 0;
    D64sigma = 0;
    E64sigma = 0;
    F64sigma = 0;
    G64sigma = 0;
    H64sigma = 0;
    I64sigma = 0;
    J64sigma = 0;
    K64sigma = 0;
    L64sigma = 0;
    M64sigma = 0;
    N64sigma = 0;
    O64sigma = 0;
    P64sigma = 0;
    A1sigma = 0;
    bin64ms = 0;
    bin1s = 0;
    fedata = 0;
    fedataof = 0;
    festatus = 0;
//    SB_time = 0;
    if(Burststate & BURST_STATE){
        Burststate &= ~BURST_STATE;
    }
    for(i = 0; i < 16; i++){   
        LC1024msLowBuf[i] = 0; //蛻晄悄蛹紋ｸｭ
        LC1024msMidBuf[i] = 0;
        LC1024msUpBuf[i] = 0;
    }
    countg = 0;
}

/****************************************************************************************/
void Init_hen(){
/****************************************************************************************/
//    feData = 0;
    LC64msCnt = 0;
//    if(fedata == 0){
//        for(;;){
//
//        }
//    }

}

/****************************************************************************************/
void Init_LCsmall(){
/****************************************************************************************/
    L64msLowA = 0;
    L64msLowB = 0;
    L64msLowC = 0;
    L64msLowD = 0;
    L64msLowE = 0;
    L64msLowF = 0;
    L64msLowG = 0;
    L64msLowH = 0;
    L64msLowI = 0;
    L64msLowJ = 0;
    L64msLowK = 0;
    L64msLowL = 0;
    L64msLowM = 0;
    L64msLowN = 0;
    L64msLowO = 0;
    L64msLowP = 0;

    L64msMidA = 0;
    L64msMidB = 0;
    L64msMidC = 0;
    L64msMidD = 0;
    L64msMidE = 0;
    L64msMidF = 0;
    L64msMidG = 0;
    L64msMidH = 0;
    L64msMidI = 0;
    L64msMidJ = 0;
    L64msMidK = 0;
    L64msMidL = 0;
    L64msMidM = 0;
    L64msMidN = 0;
    L64msMidO = 0;
    L64msMidP = 0;

    L64msUpA = 0;
    L64msUpB = 0;
    L64msUpC = 0;
    L64msUpD = 0;
    L64msUpE = 0;
    L64msUpF = 0;
    L64msUpG = 0;
    L64msUpH = 0;
    L64msUpI = 0;
    L64msUpJ = 0;
    L64msUpK = 0;
    L64msUpL = 0;
    L64msUpM = 0;
    L64msUpN = 0;
    L64msUpO = 0;
    L64msUpP = 0;
    LC64msLowCON = 0;
    LC64msMidCON = 0;
    LC64msUpCON = 0;


}

/****************************************************************************************/
void Init_GPIO(){
/****************************************************************************************/
    USER_SPI_INIT;             

    P1DIR |= BIT0;
    P1SEL1 &= ~BIT0;
    P1SEL0 |= BIT0;            

    P1DIR &= ~BIT1;
    P1SEL1 |= BIT1;
    P1SEL0 &= ~BIT1;            
    P1DIR &= ~BIT2;
    P1SEL1 &= ~BIT2;
    P1SEL0 |= BIT2;            

    P1DIR |=  BIT4;     

    P2SEL1 |=  (BIT0|BIT1);
    P2SEL0 &= ~(BIT0|BIT1);    // USCI_A0 TX,RX

    P2SEL1 |=  (BIT5|BIT6);
    P2SEL0 &= ~(BIT5|BIT6);    // USCI_A1 TX,RX

    P2DIR |=  BIT7;     

    P3DIR &= ~(BIT5|BIT6);
    P3SEL1 &= ~(BIT5|BIT6);
    P3SEL0 |= (BIT5|BIT6);      

    P3DIR |= BIT7;
    P3SEL1 &= ~BIT7;
    P3SEL0 &= ~BIT7;      

    P3DIR |=  BIT3;     

    P4DIR |=  (BIT0|BIT1);     

    P4DIR |=  BIT3;     

    PM5CTL0 &= ~LOCKLPM5;            

    P1OUT &=  ~(BIT4);
    P2OUT &=  ~(BIT7);
    P3OUT &=  ~(BIT3);
    P4OUT &=  ~(BIT3);  

    P3OUT &= ~BIT7;             

    P4OUT &=  ~(BIT0|BIT1);    
}

/****************************************************************************************/
void Init_TimerA0(){
/****************************************************************************************/
    TA0CTL = TASSEL_2 + ID_3 + MC_1;  
    TA0CCTL1 = OUTMOD_2+CCIE;            // no capture,Output mode = Toggle/reset,Interrupt Enable
    TA0CCR0 = TIMEUP_TA0CCR0;   
    TA0CCR1 = TIMEUP_TA0CCR1;   

}

/****************************************************************************************/
void Init_TimerA1(){
/****************************************************************************************/
    TA1CTL = TASSEL_0 + MC_2;  
    TA1CCTL1 = CM_1 + CCIS_0 + CAP;            // Capture on rising edge,input select CCI1A,capture mode

}

/****************************************************************************************/
void Init_TimerB0(){
/****************************************************************************************/
    TB0CTL = TBSSEL_1 + ID_0 + MC_2;  
    
    TB0CCTL4 = CM_1 + CCIS_0 + CAP;            // Capture on rising edge,input select CCI4A(GPSPPS),capture mode
    TB0CCTL5 = CM_1 + CCIS_0 + CAP;            // Capture on rising edge,input select CCI5A(1024ms),capture mode

}

/****************************************************************************************/
void Init_UCA0(){ 
/****************************************************************************************/
    // ---------------------------------------------------------------------
    // Configure USCI_A0 for UART mode
    // ---------------------------------------------------------------------
    UCA0CTLW0 = UCSWRST;                       // Put eUSCI in reset
    UCA0CTLW0 |= UCSSEL__SMCLK;                // CLK = SMCLK
//    UCA0BR0 = 104;                               // 9600 baud rate
//    UCA0BR1 = 0x00;                              // 9600 baud rate
//    UCA0MCTLW |= UCOS16 | UCBRF_2 | 0xD600;      // 9600 baud rate
    UCA0BR0 = 8;                               // 115200 baud rate
    UCA0BR1 = 0x00;                            // 115200 baud rate
    UCA0MCTLW |= UCOS16 | UCBRF_10 | 0xF700;   // 115200 baud rate
    UCA0CTLW0 &= ~UCSWRST;                     // Initialize eUSCI
    UCA0IE |= UCRXIE;                // Enable USCI0 RX Interrupt
}

/****************************************************************************************/
void Init_UCA1(){   
/****************************************************************************************/
    // ---------------------------------------------------------------------
    // Configure USCI_A1 for UART mode
    // ---------------------------------------------------------------------
    UCA1CTLW0 = UCSWRST;                       // Put eUSCI in reset
    UCA1CTLW0 |= UCSSEL__SMCLK;                // CLK = SMCLK
//    UCA1BR0 = 104;                               // 9600 baud rate
//    UCA1BR1 = 0x00;                              // 9600 baud rate
//    UCA1MCTLW |= UCOS16 | UCBRF_2 | 0xD600;      // 9600 baud rate
    UCA1BR0 = 8;                               // 115200 baud rate
    UCA1BR1 = 0x00;                            // 115200 baud rate
    UCA1MCTLW |= UCOS16 | UCBRF_10 | 0xF700;   // 115200 baud rate
    UCA1CTLW0 &= ~UCSWRST;                     // Initialize eUSCI
}

// ====================================================================================
void Init_DMA0(){   
// ====================================================================================
    DMA0CTL &= ~DMAEN;
    DMACTL0 |= DMA0TSEL_16; // UCA1RXIFG triggered
    __data16_write_addr((unsigned short) &DMA0SA, (unsigned long) &UCA1RXBUF);
    __data16_write_addr((unsigned short) &DMA0DA, (unsigned long) &RcvFEBuf[0]);
    DMA0CTL = DMASRCINCR_0 | DMADSTINCR_3 | DMASBDB | DMADT_0;
}


/****************************************************************************************/
void Init_DMA1(){   
/****************************************************************************************/
    DMA1CTL &= ~DMAEN;
    DMACTL0 |= DMA1TSEL_15; // UCA0TXIFG triggered
    
    __data16_write_addr((unsigned short) &DMA1SA, (unsigned long) &EncHKBuf[0]);    
    __data16_write_addr((unsigned short) &DMA1DA, (unsigned long) &UCA0TXBUF);
    DMA1CTL = DMASRCINCR_3 | DMADSTINCR_0 | DMASBDB | DMADT_0 | DMAIE;
}

// ====================================================================================
void GetLocalTime(){
// ====================================================================================
    if(PPSperS > TA1CCR1){
        PPSperS_OF++;
    }
    PPSperS = TA1CCR1;

    if(LFXTperPPS > TB0CCR4){
        LFXTperPPS_OF++;
    }
    LFXTperPPS = TB0CCR4;   

    if(LFXTperS > TB0CCR5){
            LFXTperS_OF++;   
    }
    LFXTperS = TB0CCR5; 

}

// ====================================================================================
void CollHK(){
// ====================================================================================
    Sense5VCur = adc128s102(ADC_Sense5VCur);    
    Sense5VCur = adc128s102(ADC_Sense5VCur);
    HVCur = adc128s102(ADC_HVCur);
    HVCur = adc128s102(ADC_HVCur);
    HVVolt = adc128s102(ADC_HVVolt);
    HVVolt = adc128s102(ADC_HVVolt);
    ThrLow = adc128s102(ADC_ThrLow);
    ThrLow = adc128s102(ADC_ThrLow);
    ThrMid = adc128s102(ADC_ThrMid);
    ThrMid = adc128s102(ADC_ThrMid);
    ThrUp = adc128s102(ADC_ThrUp);
    ThrUp = adc128s102(ADC_ThrUp);
    Temp2 = adc128s102(ADC_Temp2);
    Temp2 = adc128s102(ADC_Temp2);
    Temp1 = adc128s102(ADC_Temp1);
    Temp1 = adc128s102(ADC_Temp1);
    AvgTemp2 += Temp2;  
    AvgTemp1 += Temp1;  
}

// ====================================================================================
void Decode_Slip(){  
// ====================================================================================
    if(DecSrcRp == RcvWp){  
        return; 
    }
    char RA_Index = 0;
    switch(DecState){   

        case DS_Wait:   
            if(RcvBuf[DecSrcRp] == 0xf3){   
                DecState = DS_RcvStart; 
            }   
            break;   

        case DS_Rcv:    
            switch(RcvBuf[DecSrcRp]){   

                case 0xf3:  
                    DecState = DS_Wait; 
                    RcvCnt++;   
                    CRCFlag = CRC_Check(DecBuf,DecDstWp - CRC_LENGTH);  
                    DecDstWp = 0;   
                    if(CRCFlag == OK){  
                        RcvCmd = DecBuf[14];    
                        for(RA_Index = 0;RA_Index < 8;RA_Index++){
                            RcvArg[RA_Index] = DecBuf[15 + RA_Index];    
                        }   
                        MainProcFlag |= MPF_ProcRcvCmd; 
                    }   
                    else{   
                        CRCErrCnt++;    
                        RetFlag = RF_CRCErr;    
                        EncDataLen = MakeRetPkt(RetPktOnly);  
                    }   
                    break;  

                case 0xdb:  
                    DecState = DS_Esc;  
                    break;  

                default:    
                    DecBuf[DecDstWp] = RcvBuf[DecSrcRp];    
                    if(DecDstWp < (DecBufSize - 1)){  
                        DecDstWp++; 
                    }   
                    else{   
                        DecState = DS_Wait; 
                        DecDstWp = 0;   
                    }   
                    break; 
            }   
            break;  

        case DS_RcvStart:   
            if(RcvBuf[DecSrcRp] != 0xf3){   
                DecState = DS_Rcv;  
                if(DecSrcRp == 0){  
                    DecSrcRp = RcvBufSize - 1;  
                }   
                else{   
                    DecSrcRp--; 
                }
            }   
            
            break;  

        case DS_Esc:   
            switch(RcvBuf[DecSrcRp]){   

                case 0xdc:  
                    DecBuf[DecDstWp] = 0xf3;    
                    if(DecDstWp < (DecBufSize - 1)){  
                        DecDstWp++; 
                        DecState = DS_Rcv;  
                    }   
                    else{   
                        DecState = DS_Wait; 
                        DecDstWp = 0;   
                    }   
                    break;  

                case 0xdd:  
                    DecBuf[DecDstWp] = 0xdb;    
                    if(DecDstWp < (DecBufSize - 1)){  
                        DecDstWp++; 
                        DecState = DS_Rcv;  
                    }   
                    else{   
                        DecState = DS_Wait; 
                        DecDstWp = 0;   
                    }   
                    break;  

                default:    
                    DecState = DS_Wait; 
                    DecDstWp = 0;   
                    break;  
            }   
            break;  

        default:    
            DecState = DS_Wait; 
            DecDstWp = 0;   
            break;  
    }   
    if(DecSrcRp >= RcvBufSize -1){  
        DecSrcRp = 0;   
    }   
    else{   
        DecSrcRp++; 
    }   
}   

// ====================================================================================
void ProcRcvCmd(){  // コマンドを受け付けた時の処理
// ====================================================================================
    if(!( MainProcFlag & MPF_ProcRcvCmd )){  
        return; 
    }
    char HVCf_Index = 0;
    unsigned short crc = 0; 
    unsigned short RetDstWp = 0;
    switch(RcvCmd){ 

        case RC_gcleardata: 
            if( !( CPUState & (CPUS_DAQ + CPUS_Burst) ) ){  
                DataID = RcvArg[0]; 
                switch(DataID){ 

                    case DID_SpectrBurst: 
                        MainProcFlag |= MPF_CommFE; 
                        break;  

                    default:    
                        RetFlag = 0x00;    
                        EncDataLen = MakeRetPkt(RetPktOnly);  
                        break;  
                }   
            }   
            else{   
                RejCnt++;   
                RetFlag = RF_Rej;    
                EncDataLen = MakeRetPkt(RetPktOnly);  
            }   
            break;  

        case RC_greq8msdata:
            if(((CPUState & CPUS_Burst) > 0) || ( !( CPUState & (CPUS_DAQ + CPUS_Burst) ))){  

                DataID = RcvArg[0]; 
                switch(DataID){ 

                    case DID_SpectrBurst: 
                        DataNum = RcvArg[1];
                        MainProcFlag |= MPF_CommFE; 
                        break;  

                    default:    
                        RetFlag = 0x00;    
                        EncDataLen = MakeRetPkt(RetPktOnly);  
                        break;  
                }   
            }   
            else{   
                RejCnt++;   
                RetFlag = RF_Rej;    
                EncDataLen = MakeRetPkt(RetPktOnly);  
            }   
            break;  

        case RC_greqsigmadata:
            if(((CPUState & CPUS_Burst) > 0) || ( !( CPUState & (CPUS_DAQ + CPUS_Burst) ))){  

                DataID = RcvArg[0]; 
                switch(DataID){ 

                    case DID_SpectrBurst: 
                        MakeHeader(SendCat_LC_sigma,42,0); 
                        MakeTimeData();
                        PreEncBuf[28] = CPUState;   
                        PreEncBuf[29] = 0;    
                        PreEncBuf[30] = (unsigned char)(sigma_squ >> 8);
                        PreEncBuf[31] = (unsigned char)sigma_squ; // new
                        PreEncBuf[32] = (unsigned char)(sigma64ms_squ >> 8); // new
                        PreEncBuf[33] = (unsigned char)sigma64ms_squ; // new
                        PreEncBuf[34] = (unsigned char)bin64ms;
                        PreEncBuf[35] = (unsigned char)(A64sigma >> 8);
                        PreEncBuf[36] = (unsigned char)A64sigma;
                        PreEncBuf[37] = (unsigned char)(B64sigma >> 8);
                        PreEncBuf[38] = (unsigned char)B64sigma;
                        PreEncBuf[39] = (unsigned char)(C64sigma >> 8);
                        PreEncBuf[40] = (unsigned char)C64sigma;
                        PreEncBuf[41] = (unsigned char)(D64sigma >> 8);
                        PreEncBuf[42] = (unsigned char)D64sigma;
                        PreEncBuf[43] = (unsigned char)(E64sigma >> 8);
                        PreEncBuf[44] = (unsigned char)E64sigma;
                        PreEncBuf[45] = (unsigned char)(F64sigma >> 8);
                        PreEncBuf[46] = (unsigned char)F64sigma;
                        PreEncBuf[47] = (unsigned char)(G64sigma >> 8);
                        PreEncBuf[48] = (unsigned char)G64sigma;
                        PreEncBuf[49] = (unsigned char)(H64sigma >> 8);
                        PreEncBuf[50] = (unsigned char)H64sigma;
                        PreEncBuf[51] = (unsigned char)(I64sigma >> 8);
                        PreEncBuf[52] = (unsigned char)I64sigma;
                        PreEncBuf[53] = (unsigned char)(J64sigma >> 8);
                        PreEncBuf[54] = (unsigned char)J64sigma;
                        PreEncBuf[55] = (unsigned char)(K64sigma >> 8);
                        PreEncBuf[56] = (unsigned char)K64sigma;
                        PreEncBuf[57] = (unsigned char)(L64sigma >> 8);
                        PreEncBuf[58] = (unsigned char)L64sigma;
                        PreEncBuf[59] = (unsigned char)(M64sigma >> 8);
                        PreEncBuf[60] = (unsigned char)M64sigma;
                        PreEncBuf[61] = (unsigned char)(N64sigma >> 8);
                        PreEncBuf[62] = (unsigned char)N64sigma;
                        PreEncBuf[63] = (unsigned char)(O64sigma >> 8);
                        PreEncBuf[64] = (unsigned char)O64sigma;
                        PreEncBuf[65] = (unsigned char)(P64sigma >> 8);
                        PreEncBuf[66] = (unsigned char)P64sigma;
                        PreEncBuf[67] = (unsigned char)(A1sigma >> 8);
                        PreEncBuf[68] = (unsigned char)A1sigma;
                        PreEncBuf[69] = (unsigned char)bin1s;

                        crc = Calc_CRC(PreEncBuf,70);
                        PreEncBuf[70] = (unsigned char)(crc >> 8);    
                        PreEncBuf[71] = (unsigned char)crc;
                        RetDstWp = Encode_Slip(PreEncBuf,EncDataBuf,72);  
                        EncDataLen = MakeRetPkt(RetDstWp);
                    break;  

                    default:    
                        RetFlag = 0x00;    
                        EncDataLen = MakeRetPkt(RetPktOnly);  
                        break;  
                }   
            }   
            else{   
                RejCnt++;   
                RetFlag = RF_Rej;    
                EncDataLen = MakeRetPkt(RetPktOnly);  
            }   
            break;  

        case RC_greqir:
            if(((CPUState & CPUS_Burst) > 0) || ( !( CPUState & (CPUS_DAQ + CPUS_Burst) ))){  

                DataID = RcvArg[0]; 
                switch(DataID){ 

                    case DID_SpectrBurst: 
                        DataNum = RcvArg[1];
                        MainProcFlag |= MPF_CommFE; 
                        break;  

                    default:    
                        RetFlag = 0x00;    
                        EncDataLen = MakeRetPkt(RetPktOnly);  
                        break;  
                }   
            }   
            else{   
                RejCnt++;   
                RetFlag = RF_Rej;    
                EncDataLen = MakeRetPkt(RetPktOnly);  
            }   
            break;

        case RC_greqcaldata: 
            if( !( CPUState & (CPUS_DAQ + CPUS_Burst) ) ){  
//            if(CPUState  & (CPUS_DAQ + CPUS_Burst)){
                DataID = RcvArg[0]; 
                switch(DataID){ 

                    case DID_SpectrCal: 
                        DataNum = RcvArg[1];
                        MainProcFlag |= MPF_CommFE; 
                        break;  

                    default:    
                        RetFlag = 0x00;    
                        EncDataLen = MakeRetPkt(RetPktOnly);  
                        break;  
                }   
            }   
            else{   
                RejCnt++;   
                RetFlag = RF_Rej;    
                EncDataLen = MakeRetPkt(RetPktOnly);  
            }
            break;
//            if( !( CPUState & (CPUS_DAQ + CPUS_Burst) ) ){
        case RC_greqspecdata:
            if(((CPUState & CPUS_Burst) > 0) || ( !( CPUState & (CPUS_DAQ + CPUS_Burst) ))){  

                DataID = RcvArg[0]; 
                switch(DataID){ 

                    case DID_SpectrBurst: 
                        DataNum = RcvArg[1];
                        MainProcFlag |= MPF_CommFE; 
                        break;  

                    default:    
                        RetFlag = 0x00;    
                        EncDataLen = MakeRetPkt(RetPktOnly);  
                        break;  
                }   
            }   
            else{   
                RejCnt++;   
                RetFlag = RF_Rej;    
                EncDataLen = MakeRetPkt(RetPktOnly);  
            }   
            break;  

        case RC_greq1sdata:
            if(((CPUState & CPUS_Burst) > 0) || ( !( CPUState & (CPUS_DAQ + CPUS_Burst) ))){  

                DataID = RcvArg[0]; 
                switch(DataID){ 

                    case DID_SpectrBurst: 
                        DataNum = RcvArg[1];
                        MainProcFlag |= MPF_CommFE; 
                        break;  

                    default:    
                        RetFlag = 0x00;    
                        EncDataLen = MakeRetPkt(RetPktOnly);  
                        break;  
                }   
            }   
            else{   
                RejCnt++;   
                RetFlag = RF_Rej;    
                EncDataLen = MakeRetPkt(RetPktOnly);  
            }   
            break;  

        case RC_greq64msdata:
            if(((CPUState & CPUS_Burst) > 0) || ( !( CPUState & (CPUS_DAQ + CPUS_Burst) ))){  

                DataID = RcvArg[0]; 
                switch(DataID){ 

                    case DID_SpectrBurst: 
                        DataNum = RcvArg[1];
                        MainProcFlag |= MPF_CommFE; 
                        break;  

                    default:    
                        RetFlag = 0x00;    
                        EncDataLen = MakeRetPkt(RetPktOnly);  
                        break;  
                }   
            }   
            else{   
                RejCnt++;   
                RetFlag = RF_Rej;    
                EncDataLen = MakeRetPkt(RetPktOnly);  
            }   
            break;


        case RC_gsetdiscthr: 
            if( !( CPUState & (CPUS_DAQ + CPUS_Burst) ) ){  
                if((RcvArg[1] < 16) && (RcvArg[3] < 16) && (RcvArg[5] < 16)){  
                                                                               
                                                                               
                    *( ((unsigned char*)&SetThrUp) + 0 ) = RcvArg[0];   
                    *( ((unsigned char*)&SetThrUp) + 1 ) = RcvArg[1];
                    *( ((unsigned char*)&SetThrMid) + 0 ) = RcvArg[2];  
                    *( ((unsigned char*)&SetThrMid) + 1 ) = RcvArg[3];
                    *( ((unsigned char*)&SetThrLow) + 0 ) = RcvArg[4];  
                    *( ((unsigned char*)&SetThrLow) + 1 ) = RcvArg[5];
                    CtrlDiscThr();
                    ActCnt++;   
                    RetFlag = RF_Act;   
                    EncDataLen = MakeRetPkt(RetPktOnly);    
                }   
                else{   
                    RetFlag = 0x00;    
                    EncDataLen = MakeRetPkt(RetPktOnly);  
                }   
            }   
            else{   
                RejCnt++;   
                RetFlag = RF_Rej;    
                EncDataLen = MakeRetPkt(RetPktOnly);  
            }   
            break;


        case RC_gchangesigma:
            if( !( CPUState & (CPUS_DAQ + CPUS_Burst) ) ){  
                sigma = RcvArg[0];   
                sigma64ms = RcvArg[1];
                sigma_squ = sigma * sigma;
                sigma64ms_squ = sigma64ms * sigma64ms;
                ActCnt++;   
                RetFlag = RF_Act;   
                EncDataLen = MakeRetPkt(RetPktOnly);    


            }   
            else{   
                RejCnt++;   
                RetFlag = RF_Rej;    
                EncDataLen = MakeRetPkt(RetPktOnly);  
            }   
            break;

        case RC_gsethv: // RcvCmd == RcvCmd_gsethv
            if( true ){  // CPU Statusによるコマンド識別
                for(HVCf_Index = 0; HVCf_Index<4; HVCf_Index++){ // コマンド引数受け取り
                    *( ((unsigned char*)&HVConIntcpt_f) + HVCf_Index ) = RcvArg[HVCf_Index];
                    *( ((unsigned char*)&HVConSlope_f) + HVCf_Index ) = RcvArg[4+HVCf_Index]; 
                } // End(コマンド引数受け取り)
                if(((0 <= HVConIntcpt_f)&&(HVConIntcpt_f <= 4095)) && (0 <= HVConSlope_f <= 1)){  //
                    HVConIntcpt = HVConIntcpt_f;  
                    
                    
                    
                    
                    
                    ActCnt++;
                    RetFlag = RF_Act;
                    EncDataLen = MakeRetPkt(RetPktOnly);
                }
                else{
                    RetFlag = 0x00;
                    EncDataLen = MakeRetPkt(RetPktOnly);
                }
            }
            else{
                RejCnt++;
                RetFlag = RF_Rej;
                EncDataLen = MakeRetPkt(RetPktOnly);
            } // End(CPU Statusによるコマンド識別)
            break;  // End(RcvCmd == RcvCmd_gsethv)

        case RC_gsettemplim:    
            if( !( CPUState & (CPUS_DAQ + CPUS_Burst) ) ){  
                Temp1_UpLim = (char)RcvArg[0];  
                Temp1_LowLim = (char)RcvArg[1]; 
                HVCon_TempUpLim = Temp1_UpLim * 4.705 + 3295;      
                HVCon_TempLowLim = Temp1_LowLim * 4.705 + 3295;    
                ActCnt++;   
                RetFlag = RF_Act;   
                EncDataLen = MakeRetPkt(RetPktOnly);    
            }   
            else{   
            RejCnt++;   
            RetFlag = RF_Rej;    
            EncDataLen = MakeRetPkt(RetPktOnly);  
            }   
            break;  

        case RC_gstartdaq:
            if( !(CPUState & (CPUS_DAQ + CPUS_Burst)) ){
                CPUState |= CPUS_DAQ;
                DataID = RcvArg[0]; 
                switch(DataID){ 

                    case DID_SpectrBurst: 
                        MainProcFlag |= MPF_CommFE; 
                        break;  

                    default:    
                        RetFlag = 0x00;    
                        EncDataLen = MakeRetPkt(RetPktOnly);  
                        break;  
                }   
            }   
            else{   
                RejCnt++;   
                RetFlag = RF_Rej;    
                EncDataLen = MakeRetPkt(RetPktOnly);  
            }   
            break;  


        case RC_gstopdaq:
            if( (CPUState & CPUS_DAQ) > 0 ){
                CPUState &= ~CPUS_DAQ;
                Init_LCinfo();
                Init_LCsmall();
                DataID = RcvArg[0]; 
                switch(DataID){ 

                    case DID_SpectrBurst: 
                        MainProcFlag |= MPF_CommFE; 
                        break;  

                    default:    
                        RetFlag = 0x00;    
                        EncDataLen = MakeRetPkt(RetPktOnly);  
                        break;  
                }   
            }
            else{
                RejCnt++;   
                RetFlag = RF_Rej;    
                EncDataLen = MakeRetPkt(RetPktOnly);  
            }
            break;


        case RC_gstopburst:
            if((CPUState &  CPUS_Burst) > 0){
                CPUState &= ~(CPUS_DAQ + CPUS_Burst);
                Init_LCsmall();
                Init_LCinfo();
                Init_SendSeqCnt();
                DataID = RcvArg[0]; 
                switch(DataID){ 

                    case DID_SpectrBurst: 
                        MainProcFlag |= MPF_CommFE; 
                        break;  

                    default:    
                        RetFlag = 0x00;    
                        EncDataLen = MakeRetPkt(RetPktOnly);  
                        break;  
                }   
            }
            else{
                RejCnt++;   
                RetFlag = RF_Rej;    
                EncDataLen = MakeRetPkt(RetPktOnly);  
            }
            break;

        case RC_greturndaq:
            if((CPUState &  CPUS_Burst) > 0){
                CPUState &= ~(CPUS_Burst + CPUS_extrigger);
                countg = 0;
                Init_LCinfo();
//                Init_LCsmall();
                ActCnt++;
                RetFlag = RF_Act;   
                EncDataLen = MakeRetPkt(RetPktOnly);
            }
            else{
                RejCnt++;
                RetFlag = RF_Rej;    
                EncDataLen = MakeRetPkt(RetPktOnly);  
                }
            break;



        case RC_greqfestatus:
            if((( CPUState & CPUS_DAQ ) > 0) || ((CPUState &  CPUS_Burst) > 0) || (!(CPUState & (CPUS_DAQ + CPUS_Burst)))){
                MainProcFlag |= MPF_CommFE;
                break;
            }
            else{
                RejCnt++;   
                RetFlag = RF_Rej;    
                EncDataLen = MakeRetPkt(RetPktOnly);  
            }
            break;
        case RC_gextrig:
            if( !( CPUState & CPUS_Burst ) ){
//                Init_GPIO();
//                P1OUT |=  BIT4;
//                CPUState = 0x01;

                CPUState |= CPUS_extrigger;
                ActCnt++;   
                RetFlag = RF_Act;   
                EncDataLen = MakeRetPkt(RetPktOnly);
            }
            else{   
                RejCnt++;   
                RetFlag = RF_Rej;    
                EncDataLen = MakeRetPkt(RetPktOnly);  
                }   
            break;

        case RC_gmaskon:
            if(( !(CPUState & (CPUS_DAQ + CPUS_Burst)) ) && (!(Maskstate & Mask_On))){

                Maskstate |= Mask_On;
                ActCnt++;   
                RetFlag = RF_Act;   
                EncDataLen = MakeRetPkt(RetPktOnly);
            }
            else{   
                RejCnt++;   
                RetFlag = RF_Rej;    
                EncDataLen = MakeRetPkt(RetPktOnly);  
                }   
            break;

        case RC_gmaskoff:
            if(( !(CPUState & (CPUS_DAQ + CPUS_Burst)) ) && (Maskstate & Mask_On)){

                Maskstate &= ~Mask_On;
                ActCnt++;   
                RetFlag = RF_Act;   
                EncDataLen = MakeRetPkt(RetPktOnly);
            }
            else{   
                RejCnt++;   
                RetFlag = RF_Rej;    
                EncDataLen = MakeRetPkt(RetPktOnly);  
                }   
            break;

        case RC_gdowntrig:
            if(  CPUState & CPUS_extrigger ){
                CPUState &= ~CPUS_extrigger;
//                P1OUT ^=  BIT4;
//                CPUState = 0x00;
                ActCnt++;
                RetFlag = RF_Act;
                EncDataLen = MakeRetPkt(RetPktOnly);
            }
            else{
                RejCnt++;
                RetFlag = RF_Rej;
                EncDataLen = MakeRetPkt(RetPktOnly);
                }
            break;

        case RC_InitAll:    
            if( !( CPUState & (CPUS_DAQ + CPUS_Burst) ) ){  

                PPSperS = 0;  
                LFXTperPPS = 0;  
                LFXTperS = 0;  
                PPSperS_OF = 0;  
                LFXTperPPS_OF = 0; 
                LFXTperS_OF = 0; 

                SendPktCnt = 0;
                SendSeqCnt_ComHK = 0;
                SendSeqCnt_SpectrCal = 0;
                SendSeqCnt_RetPkt = 0;
                SendSeqCnt_Echo = 0;

                RcvCnt = 0; 
                RejCnt = 0; 
                ActCnt = 0; 
                CRCErrCnt = 0; 
                fedata = 0;
                fedataof = 0;
                LC64msCnt = 0;

                SRT_Thr = 0; 
                LRT_Thr = 0; 
                LRT_BinWidth = 0; 
                LRT_FitBins = 0; 
                EnblBurstTrig = 0; 

                CPUState = 0x00;    

                Temp1_UpLim = 0;     
                Temp1_LowLim = 0;   
                HVConSlope_f = 0;  
                HVConIntcpt_f = 0; 
                SetThrLow = 0;  
                DAC121S101(DAC_ThrLow, (unsigned char)(SetThrLow >> 8), (unsigned char)(SetThrLow)); 
                SetThrMid = 0;  
                DAC121S101(DAC_ThrMid, (unsigned char)(SetThrMid >> 8), (unsigned char)(SetThrMid)); 
                SetThrUp = 0;  
                DAC121S101(DAC_ThrUp, (unsigned char)(SetThrUp >> 8), (unsigned char)(SetThrUp)); 

                HVConIntcpt = 0; 
                HVCon_TempUpLim = 0;   
                HVCon_TempLowLim = 0;   

                
                RetFlag = RF_Act;   
                EncDataLen = MakeRetPkt(RetPktOnly);    
            }   
            else{   
            RejCnt++;   
            RetFlag = RF_Rej;    
            EncDataLen = MakeRetPkt(RetPktOnly);  
            }   
            break;


        case RC_gecho: 
            if( !( CPUState & CPUS_Burst ) ){  
                MakeHeader(SendCat_Echo,19,0);  
                MakeTimeData(); 
                PreEncBuf[29] = RcvArg[0];  
                crc = Calc_CRC(PreEncBuf,30);   
                PreEncBuf[30] = (unsigned char)(crc >> 8);    
                PreEncBuf[31] = (unsigned char)crc;
                ActCnt++;   
                RetFlag = RF_Act;   
                EncDataLen = MakeRetPkt(Encode_Slip(PreEncBuf,EncDataBuf,32));    
            }   
            else{   
                RejCnt++;   
                RetFlag = RF_Rej;    
                EncDataLen = MakeRetPkt(RetPktOnly);  
            }   
            break;  

        case RC_greqfedata:
            if((( CPUState & CPUS_DAQ ) > 0) || ((CPUState &  CPUS_Burst) > 0) || (!(CPUState & (CPUS_DAQ + CPUS_Burst)))){
//                DataNum = RcvArg[0];
                MainProcFlag |= MPF_CommFE;
                break;
           }
            else{
                RejCnt++;   
                RetFlag = RF_Rej;    
                EncDataLen = MakeRetPkt(RetPktOnly);  
           }   
            break;

        case RC_gstartdata: 
            if( !( CPUState & CPUS_Burst ) ){  
                DataID = RcvArg[0]; 
                switch(DataID){ 

                    case DID_SpectrCal: 
                        MainProcFlag |= MPF_CommFE; 
                        CPUState |= CPUS_cal;
                        break;  

                    default:    
                        RetFlag = 0x00;    
                        EncDataLen = MakeRetPkt(RetPktOnly);  
                        break;  
                }   
            }   
            else{   
                RejCnt++;   
                RetFlag = RF_Rej;    
                EncDataLen = MakeRetPkt(RetPktOnly);  
            }   
            break;  

        case RC_gstopdata: 
            if( !( CPUState & CPUS_Burst ) ){  
                DataID = RcvArg[0]; 
                switch(DataID){ 

                    case DID_SpectrCal: 
                        MainProcFlag |= MPF_CommFE; 
                        CPUState &= ~CPUS_cal;
                        break;  

                    default:    
                        RetFlag = 0x00;    
                        EncDataLen = MakeRetPkt(RetPktOnly);  
                        break;  
                }   
            }   
            else{   
                RejCnt++;   
                RetFlag = RF_Rej;    
                EncDataLen = MakeRetPkt(RetPktOnly);  
            }   
            break;  

        case RC_IniPPS: // PPS reset Command
            if( !( CPUState & (CPUS_DAQ + CPUS_Burst) ) ){

                TA1R = 0;
                PPSperS_OF = 0;

                ActCnt++;
                RetFlag = RF_Act;
                EncDataLen = MakeRetPkt(RetPktOnly);
            }
            else{
            RejCnt++;
            RetFlag = RF_Rej;
            EncDataLen = MakeRetPkt(RetPktOnly);
            }
            break;

        default:    
            RetFlag = 0x00;    
            EncDataLen = MakeRetPkt(RetPktOnly);  
            break;  
    }
    MainProcFlag &= ~MPF_ProcRcvCmd;    
}   

// ====================================================================================
unsigned short MakeComHK(){    
// ====================================================================================

    unsigned short crc = 0; 
    unsigned int ucLength = 0;  


    MakeHeader(SendCat_ComHK,191,0); 

    
    MakeTimeData();

    PreEncBuf[28] = RcvCnt;  
    PreEncBuf[29] = RejCnt;  
    PreEncBuf[30] = ActCnt;  
    PreEncBuf[31] = CRCErrCnt;  

    PreEncBuf[32] = EnblBurstTrig;  //mask on same?

    PreEncBuf[33] = RcvSeqCnt;      

    PreEncBuf[34] = SRT_Thr;  //need?
    PreEncBuf[35] = LRT_Thr;  //need?
    PreEncBuf[36] = LRT_BinWidth;   //need?
    PreEncBuf[37] = LRT_FitBins;  //need?
    PreEncBuf[38] = CPUState;    

    PreEncBuf[39] = (unsigned char)(HVVolt >> 8); 
    PreEncBuf[40] = (unsigned char)HVVolt;
    PreEncBuf[41] = (unsigned char)(HVCur >> 8); 
    PreEncBuf[42] = (unsigned char)HVCur;
    PreEncBuf[43] = (unsigned char)(Sense5VCur >> 4);
    PreEncBuf[44] = (unsigned char)(Temp1 >> 8);
    PreEncBuf[45] = (unsigned char)Temp1;
    PreEncBuf[46] = (unsigned char)(Temp2 >> 8);
    PreEncBuf[47] = (unsigned char)Temp2;

    PreEncBuf[48] = (unsigned char)(HVDAC >> 8);   
    PreEncBuf[49] = (unsigned char)HVDAC;   

    PreEncBuf[50] = (unsigned char)(Temp1_LowLim >> 8);   
    PreEncBuf[51] = (unsigned char)Temp1_LowLim;
    PreEncBuf[52] = (unsigned char)(Temp1_UpLim >> 8);   
    PreEncBuf[53] = (unsigned char)Temp1_UpLim;

    PreEncBuf[54] = *( ((unsigned char*)&HVConIntcpt_f) +0 );   
    PreEncBuf[55] = *( ((unsigned char*)&HVConIntcpt_f) +1 );
    PreEncBuf[56] = *( ((unsigned char*)&HVConIntcpt_f) +2 );
    PreEncBuf[57] = *( ((unsigned char*)&HVConIntcpt_f) +3 );

    PreEncBuf[58] = *( ((unsigned char*)&HVConSlope_f) +0 );    
    PreEncBuf[59] = *( ((unsigned char*)&HVConSlope_f) +1 );
    PreEncBuf[60] = *( ((unsigned char*)&HVConSlope_f) +2 );
    PreEncBuf[61] = *( ((unsigned char*)&HVConSlope_f) +3 );

    PreEncBuf[62] = (unsigned char)(ThrLow >> 8);   
    PreEncBuf[63] = (unsigned char)ThrLow;
    PreEncBuf[64] = (unsigned char)(ThrMid >> 8);   
    PreEncBuf[65] = (unsigned char)ThrMid;
    PreEncBuf[66] = (unsigned char)(ThrUp >> 8);   
    PreEncBuf[67] = (unsigned char)ThrUp;

    PreEncBuf[68] = (unsigned char)(SetThrLow >> 8);   
    PreEncBuf[69] = (unsigned char)SetThrLow;
    PreEncBuf[70] = (unsigned char)(SetThrMid >> 8);   
    PreEncBuf[71] = (unsigned char)SetThrMid;
    PreEncBuf[72] = (unsigned char)(SetThrUp >> 8);   
    PreEncBuf[73] = (unsigned char)SetThrUp;
    PreEncBuf[74] = festatus;

    PreEncBuf[75] = (unsigned char)(LC1024msLow >> 8);
    PreEncBuf[76] = (unsigned char)LC1024msLow;
    PreEncBuf[77] = (unsigned char)(LC1024msMid >> 8);
    PreEncBuf[78] = (unsigned char)LC1024msMid;
    PreEncBuf[79] = (unsigned char)(LC1024msUp >> 8);
    PreEncBuf[80] = (unsigned char)LC1024msUp;
    PreEncBuf[81] = (unsigned char)(L64msLowA >> 8);
    PreEncBuf[82] = (unsigned char)L64msLowA;
    PreEncBuf[83] = (unsigned char)(L64msLowB >> 8);
    PreEncBuf[84] = (unsigned char)L64msLowB;
    PreEncBuf[85] = (unsigned char)(L64msLowC >> 8);
    PreEncBuf[86] = (unsigned char)L64msLowC;
    PreEncBuf[87] = (unsigned char)(L64msLowD >> 8);
    PreEncBuf[88] = (unsigned char)L64msLowD;
    PreEncBuf[89] = (unsigned char)(L64msLowE >> 8);
    PreEncBuf[90] = (unsigned char)L64msLowE;
    PreEncBuf[91] = (unsigned char)(L64msLowF >> 8);
    PreEncBuf[92] = (unsigned char)L64msLowF;
    PreEncBuf[93] = (unsigned char)(L64msLowG >> 8);
    PreEncBuf[94] = (unsigned char)L64msLowG;
    PreEncBuf[95] = (unsigned char)(L64msLowH >> 8);
    PreEncBuf[96] = (unsigned char)L64msLowH;
    PreEncBuf[97] = (unsigned char)(L64msLowI >> 8);
    PreEncBuf[98] = (unsigned char)L64msLowI;
    PreEncBuf[99] = (unsigned char)(L64msLowJ >> 8);
    PreEncBuf[100] = (unsigned char)L64msLowJ;
    PreEncBuf[101] = (unsigned char)(L64msLowK >> 8);
    PreEncBuf[102] = (unsigned char)L64msLowK;
    PreEncBuf[103] = (unsigned char)(L64msLowL >> 8);
    PreEncBuf[104] = (unsigned char)L64msLowL;
    PreEncBuf[105] = (unsigned char)(L64msLowM >> 8);
    PreEncBuf[106] = (unsigned char)L64msLowM;
    PreEncBuf[107] = (unsigned char)(L64msLowN >> 8);
    PreEncBuf[108] = (unsigned char)L64msLowN;
    PreEncBuf[109] = (unsigned char)(L64msLowO >> 8);
    PreEncBuf[110] = (unsigned char)L64msLowO;
    PreEncBuf[111] = (unsigned char)(L64msLowP >> 8);
    PreEncBuf[112] = (unsigned char)L64msLowP;
    PreEncBuf[113] = (unsigned char)(L64msMidA >> 8);
    PreEncBuf[114] = (unsigned char)L64msMidA;
    PreEncBuf[115] = (unsigned char)(L64msMidB >> 8);
    PreEncBuf[116] = (unsigned char)L64msMidB;
    PreEncBuf[117] = (unsigned char)(L64msMidC >> 8);
    PreEncBuf[118] = (unsigned char)L64msMidC;
    PreEncBuf[119] = (unsigned char)(L64msMidD >> 8);
    PreEncBuf[120] = (unsigned char)L64msMidD;
    PreEncBuf[121] = (unsigned char)(L64msMidE >> 8);
    PreEncBuf[122] = (unsigned char)L64msMidE;
    PreEncBuf[123] = (unsigned char)(L64msMidF >> 8);
    PreEncBuf[124] = (unsigned char)L64msMidF;
    PreEncBuf[125] = (unsigned char)(L64msMidG >> 8);
    PreEncBuf[126] = (unsigned char)L64msMidG;
    PreEncBuf[127] = (unsigned char)(L64msMidH >> 8);
    PreEncBuf[128] = (unsigned char)L64msMidH;
    PreEncBuf[129] = (unsigned char)(L64msMidI >> 8);
    PreEncBuf[130] = (unsigned char)L64msMidI;
    PreEncBuf[131] = (unsigned char)(L64msMidJ >> 8);
    PreEncBuf[132] = (unsigned char)L64msMidJ;
    PreEncBuf[133] = (unsigned char)(L64msMidK >> 8);
    PreEncBuf[134] = (unsigned char)L64msMidK;
    PreEncBuf[135] = (unsigned char)(L64msMidL >> 8);
    PreEncBuf[136] = (unsigned char)L64msMidL;
    PreEncBuf[137] = (unsigned char)(L64msMidM >> 8);
    PreEncBuf[138] = (unsigned char)L64msMidM;
    PreEncBuf[139] = (unsigned char)(L64msMidN >> 8);
    PreEncBuf[140] = (unsigned char)L64msMidN;
    PreEncBuf[141] = (unsigned char)(L64msMidO >> 8);
    PreEncBuf[142] = (unsigned char)L64msMidO;
    PreEncBuf[143] = (unsigned char)(L64msMidP >> 8);
    PreEncBuf[144] = (unsigned char)L64msMidP;
    PreEncBuf[145] = (unsigned char)(L64msUpA >> 8);
    PreEncBuf[146] = (unsigned char)L64msUpA;
    PreEncBuf[147] = (unsigned char)(L64msUpB >> 8);
    PreEncBuf[148] = (unsigned char)L64msUpB;
    PreEncBuf[149] = (unsigned char)(L64msUpC >> 8);
    PreEncBuf[150] = (unsigned char)L64msUpC;
    PreEncBuf[151] = (unsigned char)(L64msUpD >> 8);
    PreEncBuf[152] = (unsigned char)L64msUpD;
    PreEncBuf[153] = (unsigned char)(L64msUpE >> 8);
    PreEncBuf[154] = (unsigned char)L64msUpE;
    PreEncBuf[155] = (unsigned char)(L64msUpF >> 8);
    PreEncBuf[156] = (unsigned char)L64msUpF;
    PreEncBuf[157] = (unsigned char)(L64msUpG >> 8);
    PreEncBuf[158] = (unsigned char)L64msUpG;
    PreEncBuf[159] = (unsigned char)(L64msUpH >> 8);
    PreEncBuf[160] = (unsigned char)L64msUpH;
    PreEncBuf[161] = (unsigned char)(L64msUpI >> 8);
    PreEncBuf[162] = (unsigned char)L64msUpI;
    PreEncBuf[163] = (unsigned char)(L64msUpJ >> 8);
    PreEncBuf[164] = (unsigned char)L64msUpJ;
    PreEncBuf[165] = (unsigned char)(L64msUpK >> 8);
    PreEncBuf[166] = (unsigned char)L64msUpK;
    PreEncBuf[167] = (unsigned char)(L64msUpL >> 8);
    PreEncBuf[168] = (unsigned char)L64msUpL;
    PreEncBuf[169] = (unsigned char)(L64msUpM >> 8);
    PreEncBuf[170] = (unsigned char)L64msUpM;
    PreEncBuf[171] = (unsigned char)(L64msUpN >> 8);
    PreEncBuf[172] = (unsigned char)L64msUpN;
    PreEncBuf[173] = (unsigned char)(L64msUpO >> 8);
    PreEncBuf[174] = (unsigned char)L64msUpO;
    PreEncBuf[175] = (unsigned char)(L64msUpP >> 8);
    PreEncBuf[176] = (unsigned char)L64msUpP;
    PreEncBuf[177] = (unsigned char)fedataof; // hk niha iranai
    PreEncBuf[178] = (unsigned char)fedata;
    PreEncBuf[179] = (unsigned char)countg; // hk niha iranai
    PreEncBuf[180] = (unsigned char)SB_time; // hk niha iranai
    PreEncBuf[181] = (unsigned char)bin64ms; // hk niha iranai
    PreEncBuf[182] = (unsigned char)bin1s; // hk niha iranai
    PreEncBuf[183] = (unsigned char)A64sigma; // hk niha iranai
    PreEncBuf[184] = (unsigned char)B64sigma; // hk niha iranai
    PreEncBuf[185] = (unsigned char)C64sigma; // hk niha iranai
    PreEncBuf[186] = (unsigned char)D64sigma; // hk niha iranai
    PreEncBuf[187] = (unsigned char)E64sigma; // hk niha iranai
    PreEncBuf[188] = (unsigned char)F64sigma; // hk niha iranai
    PreEncBuf[189] = (unsigned char)G64sigma; // hk niha iranai
    PreEncBuf[190] = (unsigned char)H64sigma; // hk niha iranai
    PreEncBuf[191] = (unsigned char)I64sigma; // hk niha iranai
    PreEncBuf[192] = (unsigned char)J64sigma; // hk niha iranai
    PreEncBuf[193] = (unsigned char)K64sigma;// hk niha iranai
    PreEncBuf[194] = (unsigned char)L64sigma; // hk niha iranai
    PreEncBuf[195] = (unsigned char)M64sigma; // hk niha iranai
    PreEncBuf[196] = (unsigned char)N64sigma; // hk niha iranai
    PreEncBuf[197] = (unsigned char)O64sigma; // hk niha iranai
    PreEncBuf[198] = (unsigned char)P64sigma; // hk niha iranai
    PreEncBuf[199] = (unsigned char)A1sigma; // hk niha iranai
    PreEncBuf[200] = (unsigned char)sigma64ms_squ; // sigma 1s mo iru
    PreEncBuf[201] = (unsigned char)Maskstate; //enb mask onazi?


    crc = Calc_CRC(PreEncBuf,202);
    PreEncBuf[202] = (unsigned char)(crc >> 8);    
    PreEncBuf[203] = (unsigned char)crc;

    LC1024msLow = 0;
    LC1024msMid = 0;
    LC1024msUp = 0;
    ucLength = Encode_Slip(PreEncBuf,EncHKBuf,204);   
    MainProcFlag |= MPF_SendHKOBC;    
    return ucLength;    
}

// ====================================================================================
unsigned short MakeRetPkt(unsigned short RetDstWp){    // Return Packet 生成
// ====================================================================================
    unsigned short crc = 0;     //crc
    unsigned int ucLength = 0;  //

    MakeHeader(SendCat_RetPkt,4,0); // Packet Header生成

    PreEncBuf[14] = RetFlag;    //

    crc = Calc_CRC(PreEncBuf,15);               // crcの計算
    PreEncBuf[15] = (unsigned char)(crc >> 8);  // crc上位バイト代入
    PreEncBuf[16] = (unsigned char)crc;         // crc下位バイト代入

    ucLength = RetDstWp + Encode_Slip(PreEncBuf,&EncDataBuf[RetDstWp],17);   //
    MainProcFlag |= MPF_SendDataOBC;    //

    return ucLength;    //
}

// ====================================================================================
void SendDataOBC(unsigned short ucLength){  
// ====================================================================================
    if(!(MainProcFlag & MPF_SendDataOBC)){  
        return; 
    }   //if(!(MainProcFlag & MPF_SendDataOBC)) End
    if(DMA1CTL & DMAEN){ 
        if(SendOBCFlag & SOF_Data){ 
            CPUState |= CPUS_SendOBCErr;    
        }   //if(SendOBCFlag & SOF_Data) End
        return; 
    }   //if(DMA1CTL & DMAEN) End
    SendOBCFlag |= SOF_Data;    
    DMA1SZ = ucLength;  
    __data16_write_addr((unsigned short) &DMA1SA, (unsigned long) &EncDataBuf[0]);  
    DMA1CTL |= DMAEN;   
    SendByteOBC(0xf3);  
    MainProcFlag &= ~MPF_SendDataOBC;   
}
// ====================================================================================
void SendHKOBC(unsigned short ucLength){  
// ====================================================================================
    if(!(MainProcFlag & MPF_SendHKOBC)){  
        return; 
    }   //if(!(MainProcFlag & MPF_SendHKOBC)) End
    if(DMA1CTL & DMAEN){ 
        if(SendOBCFlag & SOF_HK){ 
            CPUState |= CPUS_SendOBCErr;    
        }   //if(SendOBCFlag & SOF_Data) End
        return; 
    }   //if(DMA1CTL & DMAEN) End
    SendOBCFlag |= SOF_HK;    
    DMA1SZ = ucLength;  
    __data16_write_addr((unsigned short) &DMA1SA, (unsigned long) &EncHKBuf[0]);  
    DMA1CTL |= DMAEN;   
    SendByteOBC(0xf3);  
    MainProcFlag &= ~MPF_SendHKOBC;   
}
// ====================================================================================
void CommFE(char Cmd,char DataID,char DataNum){  
// ====================================================================================
    if(!(MainProcFlag & MPF_CommFE)){  
        return; 
    }   //if(!(MainProcFlag & MPF_SendHKOBC)) End
    unsigned char RetFlagFE = 0x00;  
    unsigned short RetDstWp = 0;    
    unsigned short crc = 0; 
    unsigned short MemCpyIndex = 0;
    switch(Cmd){    
        case RC_gcleardata: 
            switch(DataID){ 
                case DID_SpectrBurst:   
                    RetFlagFE = WaitRetFE(CmdFE_ClearSpectrCal,255);    
                    RetDstWp = RetPktOnly;  
                    break;  //dataID == DID_SpectrCal End

                default:    
                    RetFlagFE = 0x00; 
                    RetDstWp = RetPktOnly;  
                    break;  
            }   
            break;  //Cmd == RC_gcleardata End

        case RC_greqfedata:
            RetFlagFE = WaitCheckSumFE(CmdFE_ReqDebugData,255,4);
//            PreEncBuf[74] = RetFlagFE;
            if(RetFlagFE & RFFE_Act){

                fedataof = RcvFEBuf[0]; // fedata>> 8
                fedata = RcvFEBuf[1];
//                PreEncBuf[74] = feData;
                RetDstWp = RetPktOnly;
                break;
            }
            else{
                RetDstWp = RetPktOnly;
            }
            break;

        case RC_greqcaldata:   
            if( !( CPUState & (CPUS_DAQ + CPUS_Burst) ) ){
//            if(CPUState & (CPUS_DAQ + CPUS_Burst) ){
                switch(DataID){ 
                    case DID_SpectrCal:   
                        RetFlagFE = WaitCheckSumFE((CmdFE_ReqSpectrCal + DataNum),255,514);    
                        if(RetFlagFE & RFFE_Act){   
                            MakeHeader(SendCat_SpectrCal,530,DataNum); 
                            MakeTimeData(); 
                            PreEncBuf[28] = CPUState;   
                            PreEncBuf[29] = DataNum;    
                            for(MemCpyIndex = 0; MemCpyIndex<512 ; MemCpyIndex++){   
                                PreEncBuf[MemCpyIndex + 30] = RcvFEBuf[MemCpyIndex];    
                            }   
                            crc = Calc_CRC(PreEncBuf,542);
                            PreEncBuf[542] = (unsigned char)(crc >> 8);    
                            PreEncBuf[543] = (unsigned char)crc;
                            RetDstWp = Encode_Slip(PreEncBuf,EncDataBuf,544);  
                        }   
                        else{   
                            RetDstWp = RetPktOnly;  
                        }   //else End
                        break;  //DataID == DID_SpectrCal End

                    default:    
                        RetFlagFE = 0x00; 
                        RetDstWp = RetPktOnly;  
                        break;  

                }
            }
            break;

        case RC_greqspecdata:
            if(((CPUState & CPUS_Burst) > 0) || ( !( CPUState & (CPUS_DAQ + CPUS_Burst) ) )){
//            if( !( CPUState & (CPUS_DAQ + CPUS_Burst) ) ){
                switch(DataID){ 
                    case  DID_SpectrBurst:   
                        RetFlagFE = WaitCheckSumFE((CmdFE_ReqSpectrBurst + DataNum),255,514);    
                        if(RetFlagFE & RFFE_Act){   
                            MakeHeader(SendCat_SpectrBurst,530,DataNum); 
                            MakeTimeData(); 
                            PreEncBuf[28] = CPUState;   
                            PreEncBuf[29] = DataNum;    
                            for(MemCpyIndex = 0; MemCpyIndex<512 ; MemCpyIndex++){   
                                PreEncBuf[MemCpyIndex + 30] = RcvFEBuf[MemCpyIndex];    
                            }   
                            crc = Calc_CRC(PreEncBuf,542);
                            PreEncBuf[542] = (unsigned char)(crc >> 8);    
                            PreEncBuf[543] = (unsigned char)crc;
                            RetDstWp = Encode_Slip(PreEncBuf,EncDataBuf,544);  
                        }   
                        else{   
                            RetDstWp = RetPktOnly;  
                        }   //else End
                        break;  //DataID == DID_SpectrCal End

                    default:    
                        RetFlagFE = 0x00; 
                        RetDstWp = RetPktOnly;  
                        break;  

                }
            }
            break;  //Cmd == RC_greqdata End

        case RC_greq1sdata:
            if(((CPUState & CPUS_Burst) > 0) || ( !( CPUState & (CPUS_DAQ + CPUS_Burst) ) )){
//            if( !( CPUState & (CPUS_DAQ + CPUS_Burst) ) ){
                switch(DataID){ 
                    case  DID_SpectrBurst:   
                        RetFlagFE = WaitCheckSumFE((CmdFE_ReqlLC + DataNum),255,514);    
                        if(RetFlagFE & RFFE_Act){   
                            MakeHeader(SendCat_LC_1024ms,530,DataNum); 
                            MakeTimeData();
                            PreEncBuf[28] = CPUState;   
                            PreEncBuf[29] = DataNum;    
                            for(MemCpyIndex = 0; MemCpyIndex<512 ; MemCpyIndex++){   
                                PreEncBuf[MemCpyIndex + 30] = RcvFEBuf[MemCpyIndex];    
                            }   
                            crc = Calc_CRC(PreEncBuf,542);
                            PreEncBuf[542] = (unsigned char)(crc >> 8);    
                            PreEncBuf[543] = (unsigned char)crc;
                            RetDstWp = Encode_Slip(PreEncBuf,EncDataBuf,544);  
                        }   
                        else{   
                            RetDstWp = RetPktOnly;  
                        }   //else End
                        break;  //DataID == DID_SpectrCal End

                    default:    
                        RetFlagFE = 0x00; 
                        RetDstWp = RetPktOnly;  
                        break;  

                }
            }
            break;  //Cmd == RC_greqdata End

        case RC_greq64msdata:
            if(((CPUState & CPUS_Burst) > 0) || ( !( CPUState & (CPUS_DAQ + CPUS_Burst) ) )){
//            if( !( CPUState & (CPUS_DAQ + CPUS_Burst) ) ){
                switch(DataID){ 
                    case  DID_SpectrBurst:   
                        RetFlagFE = WaitCheckSumFE((CmdFE_Req64msLC + DataNum),255,514);    
                        if(RetFlagFE & RFFE_Act){   
                            MakeHeader(SendCat_LC_64ms,530,DataNum); 
                            MakeTimeData();
                            PreEncBuf[28] = CPUState;   
                            PreEncBuf[29] = DataNum;    
                            for(MemCpyIndex = 0; MemCpyIndex<512 ; MemCpyIndex++){   
                                PreEncBuf[MemCpyIndex + 30] = RcvFEBuf[MemCpyIndex];    
                            }   
                            crc = Calc_CRC(PreEncBuf,542);
                            PreEncBuf[542] = (unsigned char)(crc >> 8);    
                            PreEncBuf[543] = (unsigned char)crc;
                            RetDstWp = Encode_Slip(PreEncBuf,EncDataBuf,544);  
                        }   
                        else{   
                            RetDstWp = RetPktOnly;  
                        }   //else End
                        break;  //DataID == DID_SpectrCal End

                    default:    
                        RetFlagFE = 0x00; 
                        RetDstWp = RetPktOnly;  
                        break;  

                }
            }
            break;  //Cmd == RC_greqdata End

        case RC_greqir: 
            if(((CPUState & CPUS_Burst) > 0) || ( !( CPUState & (CPUS_DAQ + CPUS_Burst) ) )){
//            if( !( CPUState & (CPUS_DAQ + CPUS_Burst) ) ){
                switch(DataID){ 
                    case  DID_SpectrBurst:   
                        RetFlagFE = WaitCheckSumFE((CmdFE_Reqiri + DataNum),255,386);     
                        if(RetFlagFE & RFFE_Act){   
                            MakeHeader(SendCat_Iri_data,442,DataNum); 
                            MakeTimeData();
                            PreEncBuf[28] = CPUState;   
                            PreEncBuf[29] = DataNum;    
                            for(MemCpyIndex = 0; MemCpyIndex<384 ; MemCpyIndex++){   
                                PreEncBuf[MemCpyIndex + 30] = RcvFEBuf[MemCpyIndex];    
                            }   
                            PreEncBuf[414] = (unsigned char)(sigma_squ >> 8);
                            PreEncBuf[415] = (unsigned char)sigma_squ; // new
                            PreEncBuf[416] = (unsigned char)(sigma64ms_squ >> 8); // new
                            PreEncBuf[417] = (unsigned char)sigma64ms_squ; // new
                            PreEncBuf[418] = (unsigned char)bin64ms;
                            PreEncBuf[419] = (unsigned char)(A64sigma >> 8);
                            PreEncBuf[420] = (unsigned char)A64sigma;
                            PreEncBuf[421] = (unsigned char)(B64sigma >> 8);
                            PreEncBuf[422] = (unsigned char)B64sigma;
                            PreEncBuf[423] = (unsigned char)(C64sigma >> 8);
                            PreEncBuf[424] = (unsigned char)C64sigma;
                            PreEncBuf[425] = (unsigned char)(D64sigma >> 8);
                            PreEncBuf[426] = (unsigned char)D64sigma;
                            PreEncBuf[427] = (unsigned char)(E64sigma >> 8);
                            PreEncBuf[428] = (unsigned char)E64sigma;
                            PreEncBuf[429] = (unsigned char)(F64sigma >> 8);
                            PreEncBuf[430] = (unsigned char)F64sigma;
                            PreEncBuf[431] = (unsigned char)(G64sigma >> 8);
                            PreEncBuf[432] = (unsigned char)G64sigma;
                            PreEncBuf[433] = (unsigned char)(H64sigma >> 8);
                            PreEncBuf[434] = (unsigned char)H64sigma;
                            PreEncBuf[435] = (unsigned char)(I64sigma >> 8);
                            PreEncBuf[436] = (unsigned char)I64sigma;
                            PreEncBuf[437] = (unsigned char)(J64sigma >> 8);
                            PreEncBuf[438] = (unsigned char)J64sigma;
                            PreEncBuf[439] = (unsigned char)(K64sigma >> 8);
                            PreEncBuf[440] = (unsigned char)K64sigma;
                            PreEncBuf[441] = (unsigned char)(L64sigma >> 8);
                            PreEncBuf[442] = (unsigned char)L64sigma;
                            PreEncBuf[443] = (unsigned char)(M64sigma >> 8);
                            PreEncBuf[444] = (unsigned char)M64sigma;
                            PreEncBuf[445] = (unsigned char)(N64sigma >> 8);
                            PreEncBuf[446] = (unsigned char)N64sigma;
                            PreEncBuf[447] = (unsigned char)(O64sigma >> 8);
                            PreEncBuf[448] = (unsigned char)O64sigma;
                            PreEncBuf[449] = (unsigned char)(P64sigma >> 8);
                            PreEncBuf[450] = (unsigned char)P64sigma;
                            PreEncBuf[451] = (unsigned char)(A1sigma >> 8);
                            PreEncBuf[452] = (unsigned char)A1sigma;
                            PreEncBuf[453] = (unsigned char)bin1s;
                            crc = Calc_CRC(PreEncBuf,454);
                            PreEncBuf[454] = (unsigned char)(crc >> 8);    
                            PreEncBuf[455] = (unsigned char)crc;
                            RetDstWp = Encode_Slip(PreEncBuf,EncDataBuf,456);  
                        }   
                        else{   
                            RetDstWp = RetPktOnly;  
                        }   //else End
                        break;  //DataID == DID_SpectrCal End

                    default:    
                        RetFlagFE = 0x00; 
                        RetDstWp = RetPktOnly;  
                        break;  

                }
            }
            break;  //Cmd == RC_greqdata End

        case RC_greq8msdata: // datanum = 0
            if(((CPUState & CPUS_Burst) > 0) || ( !( CPUState & (CPUS_DAQ + CPUS_Burst) ) )){
//            if( !( CPUState & (CPUS_DAQ + CPUS_Burst) ) ){
                switch(DataID){ 
                    case  DID_SpectrBurst:   
                        RetFlagFE = WaitCheckSumFE((CmdFE_Req8msLC + DataNum),255,482);    
                        if(RetFlagFE & RFFE_Act){   
                            MakeHeader(SendCat_LC_8ms,498,0); 
                            MakeTimeData();
                            PreEncBuf[28] = CPUState;   
                            PreEncBuf[29] = 0;    
                            for(MemCpyIndex = 0; MemCpyIndex<480 ; MemCpyIndex++){   
                                PreEncBuf[MemCpyIndex + 30] = RcvFEBuf[MemCpyIndex];    
                            }   
                            crc = Calc_CRC(PreEncBuf,510);
                            PreEncBuf[510] = (unsigned char)(crc >> 8);    
                            PreEncBuf[511] = (unsigned char)crc;
                            RetDstWp = Encode_Slip(PreEncBuf,EncDataBuf,512);  
                        }   
                        else{   
                            RetDstWp = RetPktOnly;  
                        }   //else End
                        break;  //DataID == DID_SpectrCal End

                    default:    
                        RetFlagFE = 0x00; 
                        RetDstWp = RetPktOnly;  
                        break;  

                }
            }
            break;  //Cmd == RC_greqdata End

        case RC_greqfestatus:
            RetFlagFE = WaitCheckSumFE(CmdFE_Reqfestatus,255,3);
            if(RetFlagFE & RFFE_Act){
                festatus = RcvFEBuf[0];
                RetDstWp = RetPktOnly;
            }
            else{
                RetDstWp = RetPktOnly;
            }
            break;

        case RC_gstartdaq: 
            switch(DataID){ 
                case DID_SpectrBurst:   
                    RetFlagFE = WaitRetFE(CmdFE_StartDAQ,2);    
                    RetDstWp = RetPktOnly;  
                    break;  //dataID == DID_SpectrCal End

                default:    
                    RetFlagFE = 0x00; 
                    RetDstWp = RetPktOnly;  
                    break;  
            }   
            break;  //Cmd == RC_gstartdata End

        case RC_gstopburst: // stop burst mode and return to idle mode
            switch(DataID){ 
                case DID_SpectrBurst:   
                    RetFlagFE = WaitRetFE(CmdFE_StopSpectrBurst,2);    
                    RetDstWp = RetPktOnly;  
                    break;  //dataID == DID_SpectrCal End

                default:    
                    RetFlagFE = 0x00; 
                    RetDstWp = RetPktOnly;  
                    break;  
            }   
            break;  //Cmd == RC_gstartdata End

        case RC_gstopdaq: 
            switch(DataID){ 
                case DID_SpectrBurst:   
                    RetFlagFE = WaitRetFE(CmdFE_StopDAQ,2);    
                    RetDstWp = RetPktOnly;  
                    break;  //dataID == DID_SpectrCal End

                default:    
                    RetFlagFE = 0x00; 
                    RetDstWp = RetPktOnly;  
                    break;  
            }   
            break;  //Cmd == RC_gstartdata End

        case RC_gstartdata: 
            switch(DataID){ 
                case DID_SpectrCal:   
                    RetFlagFE = WaitRetFE(CmdFE_StartSpectrCal,2);    
                    RetDstWp = RetPktOnly;  
                    break;  //dataID == DID_SpectrCal End

                default:    
                    RetFlagFE = 0x00; 
                    RetDstWp = RetPktOnly;  
                    break;  
            }   
            break;  //Cmd == RC_gstartdata End

        case RC_gstopdata:  
            switch(DataID){ 
                case DID_SpectrCal:   
                    RetFlagFE = WaitRetFE(CmdFE_StopSpectrCal,2);    
                    RetDstWp = RetPktOnly;  
                    break;  //dataID == DID_SpectrCal End

                default:    
                    RetFlagFE = 0x00; 
                    RetDstWp = RetPktOnly;  
                    break;  
            }   
            break;  //Cmd == RC_gstopdata End;

        default:
            RetFlagFE = 0x00; 
            RetDstWp = RetPktOnly;  
            break;

    }
    switch(RetFlagFE){    
        case RFFE_Act:  
            ActCnt++;   
            RetFlag = RF_Act;   
            break;  

        case RFFE_Rej:  
            RejCnt++;   
            RetFlag = RF_Rej;   
            break;  

        case RFFE_TimeOut:  
            //fall through
        case RFFE_RetryErr:     
            //fall through
        default:    
            RetFlag = 0x00;
            break;
    }   
    EncDataLen = MakeRetPkt(RetDstWp);    
    MainProcFlag &= ~MPF_CommFE;    
}

// ====================================================================================
void LCFE(){  //FE64ms
// ====================================================================================


 //   }   //if(!(MainProcFlag & MPF_SendHKOBC)) End
//    __delay_cycles(32000);
    __delay_cycles(8000);
    MainProcFlag |= MPF_CommFE;
//    MainProcFlag &= ~MPF_ProcRcvCmd;
    unsigned char RetFlagFE = 0x00;  
    unsigned short RetDstWp = 0;    
//    unsigned short crc = 0;
//    unsigned int LCFEi = 0;


    RetFlagFE = WaitCheckSumFE(CmdFE_ReqLightCulve,255,9);
    if(RetFlagFE & RFFE_Act){
//        LC64msLow[LC64msdst] = RcvFEBuf[1];
//        LC64msMid[LC64msdst] = RcvFEBuf[3];
//        LC64msUp[LC64msdst] = RcvFEBuf[5];
//        hkdebug = RcvFEBuf[1];
//        hkdebug = 3;

        switch(LC64msCnt){
            case 0:
                L64msLowA = 0;
                L64msMidA = 0;
                L64msUpA = 0;
                A64sigma = 0;
                grb64sqrtLow = 0;
                grb64sqrtMid = 0;
                grb64sqrtUp = 0;
                LC64msLowAOF = RcvFEBuf[0];
                LC64msLowA = RcvFEBuf[1];
                LC64msMidAOF = RcvFEBuf[2];
                LC64msMidA = RcvFEBuf[3];
                LC64msUpAOF = RcvFEBuf[4];
                LC64msUpA = RcvFEBuf[5];
                L64msLowA = ((unsigned short)LC64msLowAOF << 8) + (unsigned short)LC64msLowA;
                L64msMidA = ((unsigned short)LC64msMidAOF << 8) + (unsigned short)LC64msMidA;
                L64msUpA = ((unsigned short)LC64msUpAOF << 8) + (unsigned short)LC64msUpA;
                grb64sqrtLow = (L64msLowA - grbavrLow64ms) * (L64msLowA - grbavrLow64ms); // 64ms square
                grb64sqrtMid = (L64msMidA - grbavrMid64ms) * (L64msMidA - grbavrMid64ms);
                grb64sqrtUp = (L64msUpA - grbavrUp64ms) * (L64msUpA - grbavrUp64ms);
                A64sigma = grb64sqrtLow/ grbavrLow64ms;
                if(((grb64sqrtLow > (sigma64ms_squ * grbavrLow64ms)) && (L64msLowA > grbavrLow64ms) && (countg > 17) &&  (!( Burststate & BURST_STATE)) &&  (!( Maskstate & Mask_On))) || (CPUState & CPUS_extrigger)){
                    Burststate |= BURST_STATE;
                    bin64ms = 1;
                }

                break;
            case 1:
                L64msLowB = 0;
                L64msMidB = 0;
                L64msUpB = 0;
                B64sigma = 0;
                grb64sqrtLow = 0;
                grb64sqrtMid = 0;
                grb64sqrtUp = 0;
                LC64msLowBOF = RcvFEBuf[0];
                LC64msLowB = RcvFEBuf[1];
                LC64msMidBOF = RcvFEBuf[2];
                LC64msMidB = RcvFEBuf[3];
                LC64msUpBOF = RcvFEBuf[4];
                LC64msUpB = RcvFEBuf[5];
                L64msLowB = ((unsigned short)LC64msLowBOF << 8) + (unsigned short)LC64msLowB;
                L64msMidB = ((unsigned short)LC64msMidBOF << 8) + (unsigned short)LC64msMidB;
                L64msUpB = ((unsigned short)LC64msUpBOF << 8) + (unsigned short)LC64msUpB;
                grb64sqrtLow = (L64msLowB - grbavrLow64ms) * (L64msLowB - grbavrLow64ms); // 64ms square
                grb64sqrtMid = (L64msMidB - grbavrMid64ms) * (L64msMidB - grbavrMid64ms);
                grb64sqrtUp = (L64msUpB - grbavrUp64ms) * (L64msUpB - grbavrUp64ms);
                B64sigma = grb64sqrtLow/ grbavrLow64ms;
                if(((grb64sqrtLow > (sigma64ms_squ * grbavrLow64ms)) && (L64msLowB > grbavrLow64ms) && (countg > 17) &&  (!( Burststate & BURST_STATE)) &&  (!( Maskstate & Mask_On))) || (CPUState & CPUS_extrigger)){
                    Burststate |= BURST_STATE;
                    bin64ms = 2;
                }
                break;

            case 2:
                L64msLowC = 0;
                L64msMidC = 0;
                L64msUpC = 0;
                C64sigma = 0;
                grb64sqrtLow = 0;
                grb64sqrtMid = 0;
                grb64sqrtUp = 0;
                LC64msLowCOF = RcvFEBuf[0];
                LC64msLowC = RcvFEBuf[1];
                LC64msMidCOF = RcvFEBuf[2];
                LC64msMidC = RcvFEBuf[3];
                LC64msUpCOF = RcvFEBuf[4];
                LC64msUpC = RcvFEBuf[5];
                L64msLowC = ((unsigned short)LC64msLowCOF << 8) +(unsigned short)LC64msLowC;
                L64msMidC = ((unsigned short)LC64msMidCOF << 8) + (unsigned short)LC64msMidC;
                L64msUpC = ((unsigned short)LC64msUpCOF << 8) + (unsigned short)LC64msUpC;
                grb64sqrtLow = (L64msLowC - grbavrLow64ms) * (L64msLowC - grbavrLow64ms); // 64ms square
                grb64sqrtMid = (L64msMidC - grbavrMid64ms) * (L64msMidC - grbavrMid64ms);
                grb64sqrtUp = (L64msUpC - grbavrUp64ms) * (L64msUpC - grbavrUp64ms);
                C64sigma = grb64sqrtLow/ grbavrLow64ms;
                if(((grb64sqrtLow > (sigma64ms_squ * grbavrLow64ms)) && (L64msLowC > grbavrLow64ms) && (countg > 17) &&  (!( Burststate & BURST_STATE)) &&  (!( Maskstate & Mask_On))) || (CPUState & CPUS_extrigger)){
                    Burststate |= BURST_STATE;
                    bin64ms = 3;
                }
                break;
            case 3:
                L64msLowD = 0;
                L64msMidD = 0;
                L64msUpD = 0;
                D64sigma = 0;
                grb64sqrtLow = 0;
                grb64sqrtMid = 0;
                grb64sqrtUp = 0;
                LC64msLowDOF = RcvFEBuf[0];
                LC64msLowD = RcvFEBuf[1];
                LC64msMidDOF = RcvFEBuf[2];
                LC64msMidD = RcvFEBuf[3];
                LC64msUpDOF = RcvFEBuf[4];
                LC64msUpD = RcvFEBuf[5];
                L64msLowD = ((unsigned short)LC64msLowDOF << 8) + (unsigned short)LC64msLowD;
                L64msMidD = ((unsigned short)LC64msMidDOF << 8) + (unsigned short)LC64msMidD;
                L64msUpD = ((unsigned short)LC64msUpDOF << 8) + (unsigned short)LC64msUpD;
                grb64sqrtLow = (L64msLowD - grbavrLow64ms) * (L64msLowD - grbavrLow64ms); // 64ms square
                grb64sqrtMid = (L64msMidD - grbavrMid64ms) * (L64msMidD - grbavrMid64ms);
                grb64sqrtUp = (L64msUpD - grbavrUp64ms) * (L64msUpD - grbavrUp64ms);
                D64sigma = grb64sqrtLow/ grbavrLow64ms;
                if(((grb64sqrtLow > (sigma64ms_squ * grbavrLow64ms)) && (L64msLowD > grbavrLow64ms) && (countg > 17) &&  (!( Burststate & BURST_STATE)) &&  (!( Maskstate & Mask_On))) || (CPUState & CPUS_extrigger)){
                    Burststate |= BURST_STATE;
                    bin64ms = 4;
                }
                break;
            case 4:
                L64msLowE = 0;
                L64msMidE = 0;
                L64msUpE = 0;
                E64sigma = 0;
                grb64sqrtLow = 0;
                grb64sqrtMid = 0;
                grb64sqrtUp = 0;
                LC64msLowEOF = RcvFEBuf[0];
                LC64msLowE = RcvFEBuf[1];
                LC64msMidEOF = RcvFEBuf[2];
                LC64msMidE = RcvFEBuf[3];
                LC64msUpEOF = RcvFEBuf[4];
                LC64msUpE = RcvFEBuf[5];
                L64msLowE = ((unsigned short)LC64msLowEOF << 8) + (unsigned short)LC64msLowE;
                L64msMidE = ((unsigned short)LC64msMidEOF << 8) + (unsigned short)LC64msMidE;
                L64msUpE = ((unsigned short)LC64msUpEOF << 8) + (unsigned short)LC64msUpE;
                grb64sqrtLow = (L64msLowE - grbavrLow64ms) * (L64msLowE - grbavrLow64ms); // 64ms square
                grb64sqrtMid = (L64msMidE - grbavrMid64ms) * (L64msMidE - grbavrMid64ms);
                grb64sqrtUp = (L64msUpE - grbavrUp64ms) * (L64msUpE - grbavrUp64ms);
                E64sigma = grb64sqrtLow/ grbavrLow64ms;
                if(((grb64sqrtLow > (sigma64ms_squ * grbavrLow64ms)) && (L64msLowE > grbavrLow64ms) && (countg > 17) &&  (!( Burststate & BURST_STATE)) &&  (!( Maskstate & Mask_On))) || (CPUState & CPUS_extrigger)){
                    Burststate |= BURST_STATE;
                    bin64ms = 5;
                }
                break;
            case 5:
                L64msLowF = 0;
                L64msMidF = 0;
                L64msUpF = 0;
                F64sigma = 0;
                grb64sqrtLow = 0;
                grb64sqrtMid = 0;
                grb64sqrtUp = 0;
                LC64msLowFOF = RcvFEBuf[0];
                LC64msLowF = RcvFEBuf[1];
                LC64msMidFOF = RcvFEBuf[2];
                LC64msMidF = RcvFEBuf[3];
                LC64msUpFOF = RcvFEBuf[4];
                LC64msUpF = RcvFEBuf[5];
                L64msLowF = ((unsigned short)LC64msLowFOF << 8) + (unsigned short)LC64msLowF;
                L64msMidF = ((unsigned short)LC64msMidFOF << 8) + (unsigned short)LC64msMidF;
                L64msUpF = ((unsigned short)LC64msUpFOF << 8) + (unsigned short)LC64msUpF;
                grb64sqrtLow = (L64msLowF - grbavrLow64ms) * (L64msLowF - grbavrLow64ms); // 64ms square
                grb64sqrtMid = (L64msMidF - grbavrMid64ms) * (L64msMidF - grbavrMid64ms);
                grb64sqrtUp = (L64msUpF - grbavrUp64ms) * (L64msUpF - grbavrUp64ms);
                F64sigma = grb64sqrtLow/ grbavrLow64ms;
                if(((grb64sqrtLow > (sigma64ms_squ * grbavrLow64ms)) && (L64msLowF > grbavrLow64ms) && (countg > 17) &&  (!( Burststate & BURST_STATE)) &&  (!( Maskstate & Mask_On))) || (CPUState & CPUS_extrigger)){
                    Burststate |= BURST_STATE;
                    bin64ms = 6;
                }
                break;
            case 6:
                L64msLowG = 0;
                L64msMidG = 0;
                L64msUpG = 0;
                G64sigma = 0;
                grb64sqrtLow = 0;
                grb64sqrtMid = 0;
                grb64sqrtUp = 0;
                LC64msLowGOF = RcvFEBuf[0];
                LC64msLowG = RcvFEBuf[1];
                LC64msMidGOF = RcvFEBuf[2];
                LC64msMidG = RcvFEBuf[3];
                LC64msUpGOF = RcvFEBuf[4];
                LC64msUpG = RcvFEBuf[5];
                L64msLowG = ((unsigned short)LC64msLowGOF << 8) + (unsigned short)LC64msLowG;
                L64msMidG = ((unsigned short)LC64msMidGOF << 8) + (unsigned short)LC64msMidG;
                L64msUpG = ((unsigned short)LC64msUpGOF << 8) + (unsigned short)LC64msUpG;
                grb64sqrtLow = (L64msLowG - grbavrLow64ms) * (L64msLowG - grbavrLow64ms); // 64ms square
                grb64sqrtMid = (L64msMidG - grbavrMid64ms) * (L64msMidG - grbavrMid64ms);
                grb64sqrtUp = (L64msUpG - grbavrUp64ms) * (L64msUpG - grbavrUp64ms);
                G64sigma = grb64sqrtLow/ grbavrLow64ms;
                if(((grb64sqrtLow > (sigma64ms_squ * grbavrLow64ms)) && (L64msLowG > grbavrLow64ms) && (countg > 17) &&  (!( Burststate & BURST_STATE)) &&  (!( Maskstate & Mask_On))) || (CPUState & CPUS_extrigger)){
                    Burststate |= BURST_STATE;
                    bin64ms = 7;
                }
                break;
            case 7:
                L64msLowH = 0;
                L64msMidH = 0;
                L64msUpH = 0;
                H64sigma = 0;
                grb64sqrtLow = 0;
                grb64sqrtMid = 0;
                grb64sqrtUp = 0;
                LC64msLowHOF = RcvFEBuf[0];
                LC64msLowH = RcvFEBuf[1];
                LC64msMidHOF = RcvFEBuf[2];
                LC64msMidH = RcvFEBuf[3];
                LC64msUpHOF = RcvFEBuf[4];
                LC64msUpH = RcvFEBuf[5];
                L64msLowH = ((unsigned short)LC64msLowHOF << 8) +(unsigned short)LC64msLowH;
                L64msMidH = ((unsigned short)LC64msMidHOF << 8) + (unsigned short)LC64msMidH;
                L64msUpH = ((unsigned short)LC64msUpHOF << 8) + (unsigned short)LC64msUpH;
                grb64sqrtLow = (L64msLowH - grbavrLow64ms) * (L64msLowH - grbavrLow64ms); // 64ms square
                grb64sqrtMid = (L64msMidH - grbavrMid64ms) * (L64msMidH - grbavrMid64ms);
                grb64sqrtUp = (L64msUpH - grbavrUp64ms) * (L64msUpH - grbavrUp64ms);
                H64sigma = grb64sqrtLow/ grbavrLow64ms;
                if(((grb64sqrtLow > (sigma64ms_squ * grbavrLow64ms)) && (L64msLowH > grbavrLow64ms) && (countg > 17) &&  (!( Burststate & BURST_STATE)) &&  (!( Maskstate & Mask_On))) || (CPUState & CPUS_extrigger)){
                    Burststate |= BURST_STATE;
                    bin64ms = 8;
                }
                break;
            case 8:
                L64msLowI = 0;
                L64msMidI = 0;
                L64msUpI = 0;
                I64sigma = 0;
                grb64sqrtLow = 0;
                grb64sqrtMid = 0;
                grb64sqrtUp = 0;
                LC64msLowIOF = RcvFEBuf[0];
                LC64msLowI = RcvFEBuf[1];
                LC64msMidIOF = RcvFEBuf[2];
                LC64msMidI = RcvFEBuf[3];
                LC64msUpIOF = RcvFEBuf[4];
                LC64msUpI = RcvFEBuf[5];
                L64msLowI = ((unsigned short)LC64msLowIOF << 8) + (unsigned short)LC64msLowI;
                L64msMidI = ((unsigned short)LC64msMidIOF << 8) + (unsigned short)LC64msMidI;
                L64msUpI = ((unsigned short)LC64msUpIOF << 8) + (unsigned short)LC64msUpI;
                grb64sqrtLow = (L64msLowI - grbavrLow64ms) * (L64msLowI - grbavrLow64ms); // 64ms square
                grb64sqrtMid = (L64msMidI - grbavrMid64ms) * (L64msMidI - grbavrMid64ms);
                grb64sqrtUp = (L64msUpI - grbavrUp64ms) * (L64msUpI - grbavrUp64ms);
                I64sigma = grb64sqrtLow/ grbavrLow64ms;
                if(((grb64sqrtLow > (sigma64ms_squ * grbavrLow64ms)) && (L64msLowI > grbavrLow64ms) && (countg > 17) &&  (!( Burststate & BURST_STATE)) &&  (!( Maskstate & Mask_On))) || (CPUState & CPUS_extrigger)){
                    Burststate |= BURST_STATE;
                    bin64ms = 9;
                }
                break;
            case 9:
                L64msLowJ = 0;
                L64msMidJ = 0;
                L64msUpJ = 0;
                J64sigma = 0;
                grb64sqrtLow = 0;
                grb64sqrtMid = 0;
                grb64sqrtUp = 0;
                LC64msLowJOF = RcvFEBuf[0];
                LC64msLowJ = RcvFEBuf[1];
                LC64msMidJOF = RcvFEBuf[2];
                LC64msMidJ = RcvFEBuf[3];
                LC64msUpJOF = RcvFEBuf[4];
                LC64msUpJ = RcvFEBuf[5];
                L64msLowJ = ((unsigned short)LC64msLowJOF << 8) + (unsigned short)LC64msLowJ;
                L64msMidJ = ((unsigned short)LC64msMidJOF << 8) + (unsigned short)LC64msMidJ;
                L64msUpJ = ((unsigned short)LC64msUpJOF << 8) + (unsigned short)LC64msUpJ;
                grb64sqrtLow = (L64msLowJ - grbavrLow64ms) * (L64msLowJ - grbavrLow64ms); // 64ms square
                grb64sqrtMid = (L64msMidJ - grbavrMid64ms) * (L64msMidJ - grbavrMid64ms);
                grb64sqrtUp = (L64msUpJ - grbavrUp64ms) * (L64msUpJ - grbavrUp64ms);
                J64sigma = grb64sqrtLow/ grbavrLow64ms;
                if(((grb64sqrtLow > (sigma64ms_squ * grbavrLow64ms)) && (L64msLowJ > grbavrLow64ms) && (countg > 17) &&  (!( Burststate & BURST_STATE)) &&  (!( Maskstate & Mask_On))) || (CPUState & CPUS_extrigger)){
                    Burststate |= BURST_STATE;
                    bin64ms = 10;
                }
                break;
            case 10:
                L64msLowK = 0;
                L64msMidK = 0;
                L64msUpK = 0;
                K64sigma = 0;
                grb64sqrtLow = 0;
                grb64sqrtMid = 0;
                grb64sqrtUp = 0;
                LC64msLowKOF = RcvFEBuf[0];
                LC64msLowK = RcvFEBuf[1];
                LC64msMidKOF = RcvFEBuf[2];
                LC64msMidK = RcvFEBuf[3];
                LC64msUpKOF = RcvFEBuf[4];
                LC64msUpK = RcvFEBuf[5];
                L64msLowK = ((unsigned short)LC64msLowKOF << 8) + (unsigned short)LC64msLowK;
                L64msMidK = ((unsigned short)LC64msMidKOF << 8) + (unsigned short)LC64msMidK;
                L64msUpK = ((unsigned short)LC64msUpKOF << 8) + (unsigned short)LC64msUpK;
                grb64sqrtLow = (L64msLowK - grbavrLow64ms) * (L64msLowK - grbavrLow64ms); // 64ms square
                grb64sqrtMid = (L64msMidK - grbavrMid64ms) * (L64msMidK - grbavrMid64ms);
                grb64sqrtUp = (L64msUpK - grbavrUp64ms) * (L64msUpK - grbavrUp64ms);
                K64sigma = grb64sqrtLow/ grbavrLow64ms;
                if(((grb64sqrtLow > (sigma64ms_squ * grbavrLow64ms)) && (L64msLowK > grbavrLow64ms) && (countg > 17) &&  (!( Burststate & BURST_STATE)) &&  (!( Maskstate & Mask_On))) || (CPUState & CPUS_extrigger)){
                    Burststate |= BURST_STATE;
                    bin64ms = 11;
                }
                break;
            case 11:
                L64msLowL = 0;
                L64msMidL = 0;
                L64msUpL = 0;
                L64sigma = 0;
                grb64sqrtLow = 0;
                grb64sqrtMid = 0;
                grb64sqrtUp = 0;
                LC64msLowLOF = RcvFEBuf[0];
                LC64msLowL = RcvFEBuf[1];
                LC64msMidLOF = RcvFEBuf[2];
                LC64msMidL = RcvFEBuf[3];
                LC64msUpLOF = RcvFEBuf[4];
                LC64msUpL = RcvFEBuf[5];
                L64msLowL = ((unsigned short)LC64msLowLOF << 8) + (unsigned short)LC64msLowL;
                L64msMidL = ((unsigned short)LC64msMidLOF << 8) + (unsigned short)LC64msMidL;
                L64msUpL = ((unsigned short)LC64msUpLOF << 8) + (unsigned short)LC64msUpL;
                grb64sqrtLow = (L64msLowL - grbavrLow64ms) * (L64msLowL - grbavrLow64ms); // 64ms square
                grb64sqrtMid = (L64msMidL - grbavrMid64ms) * (L64msMidL - grbavrMid64ms);
                grb64sqrtUp = (L64msUpL - grbavrUp64ms) * (L64msUpL - grbavrUp64ms);
                L64sigma = grb64sqrtLow/ grbavrLow64ms;
                if(((grb64sqrtLow > (sigma64ms_squ * grbavrLow64ms)) && (L64msLowL > grbavrLow64ms) && (countg > 17) &&  (!( Burststate & BURST_STATE)) &&  (!( Maskstate & Mask_On))) || (CPUState & CPUS_extrigger)){
                    Burststate |= BURST_STATE;
                    bin64ms = 12;
                }
                break;
            case 12:
                L64msLowM = 0;
                L64msMidM = 0;
                L64msUpM = 0;
                M64sigma = 0;
                grb64sqrtLow = 0;
                grb64sqrtMid = 0;
                grb64sqrtUp = 0;
                LC64msLowMOF = RcvFEBuf[0];
                LC64msLowM = RcvFEBuf[1];
                LC64msMidMOF = RcvFEBuf[2];
                LC64msMidM = RcvFEBuf[3];
                LC64msUpMOF = RcvFEBuf[4];
                LC64msUpM = RcvFEBuf[5];
                L64msLowM = ((unsigned short)LC64msLowMOF << 8) + (unsigned short)LC64msLowM;
                L64msMidM = ((unsigned short)LC64msMidMOF << 8) + (unsigned short)LC64msMidM;
                L64msUpM = ((unsigned short)LC64msUpMOF << 8) + (unsigned short)LC64msUpM;
                grb64sqrtLow = (L64msLowM - grbavrLow64ms) * (L64msLowM - grbavrLow64ms); // 64ms square
                grb64sqrtMid = (L64msMidM - grbavrMid64ms) * (L64msMidM - grbavrMid64ms);
                grb64sqrtUp = (L64msUpM - grbavrUp64ms) * (L64msUpM - grbavrUp64ms);
                M64sigma = grb64sqrtLow/ grbavrLow64ms;
                if(((grb64sqrtLow > (sigma64ms_squ * grbavrLow64ms)) && (L64msLowM > grbavrLow64ms) && (countg > 17) &&  (!( Burststate & BURST_STATE)) &&  (!( Maskstate & Mask_On))) || (CPUState & CPUS_extrigger)){
                    Burststate |= BURST_STATE;
                    bin64ms = 13;
                }
                break;
            case 13:
                L64msLowN = 0;
                L64msMidN = 0;
                L64msUpN = 0;
                N64sigma = 0;
                grb64sqrtLow = 0;
                grb64sqrtMid = 0;
                grb64sqrtUp = 0;
                LC64msLowNOF = RcvFEBuf[0];
                LC64msLowN = RcvFEBuf[1];
                LC64msMidNOF = RcvFEBuf[2];
                LC64msMidN = RcvFEBuf[3];
                LC64msUpNOF = RcvFEBuf[4];
                LC64msUpN = RcvFEBuf[5];
                L64msLowN = ((unsigned short)LC64msLowNOF << 8) + (unsigned short)LC64msLowN;
                L64msMidN = ((unsigned short)LC64msMidNOF << 8) + (unsigned short)LC64msMidN;
                L64msUpN = ((unsigned short)LC64msUpNOF << 8) + (unsigned short)LC64msUpN;
                grb64sqrtLow = (L64msLowN - grbavrLow64ms) * (L64msLowN - grbavrLow64ms); // 64ms square
                grb64sqrtMid = (L64msMidN - grbavrMid64ms) * (L64msMidN - grbavrMid64ms);
                grb64sqrtUp = (L64msUpN - grbavrUp64ms) * (L64msUpN - grbavrUp64ms);
                N64sigma = grb64sqrtLow/ grbavrLow64ms;
                if(((grb64sqrtLow > (sigma64ms_squ * grbavrLow64ms)) && (L64msLowN > grbavrLow64ms) && (countg > 17) &&  (!( Burststate & BURST_STATE)) &&  (!( Maskstate & Mask_On))) || (CPUState & CPUS_extrigger)){
                    Burststate |= BURST_STATE;
                    bin64ms = 14;
                }
                break;
            case 14:
                L64msLowO = 0;
                L64msMidO = 0;
                L64msUpO = 0;
                O64sigma = 0;
                grb64sqrtLow = 0;
                grb64sqrtMid = 0;
                grb64sqrtUp = 0;
                LC64msLowOOF = RcvFEBuf[0];
                LC64msLowO = RcvFEBuf[1];
                LC64msMidOOF = RcvFEBuf[2];
                LC64msMidO = RcvFEBuf[3];
                LC64msUpOOF = RcvFEBuf[4];
                LC64msUpO = RcvFEBuf[5];
                L64msLowO = ((unsigned short)LC64msLowOOF << 8) + (unsigned short)LC64msLowO;
                L64msMidO = ((unsigned short)LC64msMidOOF << 8) + (unsigned short)LC64msMidO;
                L64msUpO = ((unsigned short)LC64msUpOOF << 8) + (unsigned short)LC64msUpO;
                grb64sqrtLow = (L64msLowO - grbavrLow64ms) * (L64msLowO - grbavrLow64ms); // 64ms square
                grb64sqrtMid = (L64msMidO - grbavrMid64ms) * (L64msMidO - grbavrMid64ms);
                grb64sqrtUp = (L64msUpO - grbavrUp64ms) * (L64msUpO - grbavrUp64ms);
                O64sigma = grb64sqrtLow/ grbavrLow64ms;
                if(((grb64sqrtLow > (sigma64ms_squ * grbavrLow64ms)) && (L64msLowO > grbavrLow64ms) && (countg > 17) &&  (!( Burststate & BURST_STATE)) &&  (!( Maskstate & Mask_On))) || (CPUState & CPUS_extrigger)){
                    Burststate |= BURST_STATE;
                    bin64ms = 15;
                }
                break;
            case 15:
                L64msLowP = 0;
                L64msMidP = 0;
                L64msUpP = 0;
                grbsumLow = 0;
                grbsumMid = 0;
                grbsumUp = 0;
                grbsqrtLow = 0;
                grbsqrtMid = 0;
                grbsqrtUp = 0;
                P64sigma = 0;
                grb64sqrtLow = 0;
                grb64sqrtMid = 0;
                grb64sqrtUp = 0;
                LC64msLowPOF = RcvFEBuf[0];
                LC64msLowP = RcvFEBuf[1];
                LC64msMidPOF = RcvFEBuf[2];
                LC64msMidP = RcvFEBuf[3];
                LC64msUpPOF = RcvFEBuf[4];
                LC64msUpP = RcvFEBuf[5];
                SB_time = RcvFEBuf[6];
                L64msLowP = ((unsigned short)LC64msLowPOF << 8) + (unsigned short)LC64msLowP;
                L64msMidP = ((unsigned short)LC64msMidPOF << 8) + (unsigned short)LC64msMidP;
                L64msUpP = ((unsigned short)LC64msUpPOF << 8) + (unsigned short)LC64msUpP;

                LC64msLowCON = 0;
                LC64msMidCON = 0;
                LC64msUpCON = 0;
                LC64msLowCON = L64msLowA + L64msLowB + L64msLowC + L64msLowD + L64msLowE + L64msLowF + L64msLowG + L64msLowH + L64msLowI + L64msLowJ + L64msLowK + LC64msLowL + L64msLowM + L64msLowN + L64msLowO + L64msLowP;
                LC64msMidCON = L64msMidA + L64msMidB + L64msMidC + L64msMidD + L64msMidE + L64msMidF + L64msMidG + L64msMidH + L64msMidI + L64msMidJ + L64msMidK + LC64msMidL + L64msMidM + L64msMidN + L64msMidO + L64msMidP;
                LC64msUpCON = L64msUpA + L64msUpB + L64msUpC + L64msUpD + L64msUpE + L64msUpF + L64msUpG + L64msUpH + L64msUpI + L64msUpJ + L64msUpK + LC64msUpL + L64msUpM + L64msUpN + L64msUpO + L64msUpP;
                LC1024msLow = LC64msLowCON;
                LC1024msMid = LC64msMidCON;
                LC1024msUp = LC64msUpCON;

                int i;
                for(i=0;i<16;i++){
                        grbsumLow = grbsumLow + LC1024msLowBuf[i];
                        grbsumMid = grbsumMid + LC1024msMidBuf[i];
                        grbsumUp = grbsumUp + LC1024msUpBuf[i];

                }

                grbavrLow = grbsumLow / 16;
                grbavrMid = grbsumMid / 16;
                grbavrUp = grbsumUp / 16;

                grbavrLow64ms = grbavrLow / 16;
                grbavrMid64ms = grbavrMid / 16;
                grbavrUp64ms = grbavrUp / 16;

                grb64sqrtLow = (L64msLowP - grbavrLow64ms) * (L64msLowP - grbavrLow64ms); // 64ms square
                grb64sqrtMid = (L64msMidP - grbavrMid64ms) * (L64msMidP - grbavrMid64ms);
                grb64sqrtUp = (L64msUpP - grbavrUp64ms) * (L64msUpP - grbavrUp64ms);

                grbsqrtLow = (LC1024msLow - grbavrLow) * (LC1024msLow - grbavrLow);
                grbsqrtMid = (LC1024msMid - grbavrMid) * (LC1024msMid - grbavrMid);
                grbsqrtUp = (LC1024msUp - grbavrUp) * (LC1024msUp - grbavrUp);

                P64sigma = grb64sqrtLow/ grbavrLow64ms;
                A1sigma = grbsqrtLow/ grbavrLow;
                if(((grb64sqrtLow > (sigma64ms_squ * grbavrLow64ms)) && (L64msLowP > grbavrLow64ms) && (countg > 17) &&  (!( Burststate & BURST_STATE)) &&  (!( Maskstate & Mask_On))) || (CPUState & CPUS_extrigger)){
                    Burststate |= BURST_STATE;
                    bin64ms = 16;
                }

                if(((grbsqrtLow > (sigma_squ * grbavrLow)) && (LC1024msLow > grbavrLow) && (countg > 17)  &&  (!( Maskstate & Mask_On))) || (CPUState & CPUS_extrigger)){
//                    Burststate |= BURST_STATE;
                    bin1s = 1;
                    if(!( Burststate & BURST_STATE)){
                        Burststate |= BURST_STATE;
                    }
//                    CPUState |= CPUS_Burst;


                }
                if((Burststate & BURST_STATE) > 0){
                    CPUState |= CPUS_Burst;
                    RetFlagFE = WaitRetFE(CmdFE_StartSpectrBurst,2);    
                    RetDstWp = RetPktOnly;  
                }


                LC1024msLowBuf[grbdist] = LC1024msLow; // buf for calculate sigma
                LC1024msMidBuf[grbdist] = LC1024msMid;
                LC1024msUpBuf[grbdist] = LC1024msUp;
                if (grbdist >= 15 ){
                    grbdist = 0;

                }
                else{
                    grbdist++;
                }

 //               Init_LCsmall();
                if(countg <18){
                    countg++;
                }
                else{
                    break;
                }
                ActCnt++;

                break;

        }
//        if(LC64msCnt >= 15){
//            LC64msCnt = 0;
//        }
//        else{
//            LC64msCnt++;
//        }
        RetDstWp = RetPktOnly;
    }
    else{
        RetDstWp = RetPktOnly;
    }


    switch(RetFlagFE){    
        case RFFE_Act:  

            RetFlag = RF_Act;   
            break;  

        case RFFE_Rej:  
            RejCnt++;   
            RetFlag = RF_Rej;   
            break;  

        case RFFE_TimeOut:  
            //fall through
            fedata = 2;
        case RFFE_RetryErr:     
            //fall through
            fedata = 1;
        default:    
            RetFlag = 0x00;
            break;

    }   

    MainProcFlag &= ~MPF_CommFE;    
}

// ====================================================================================
unsigned char WaitRetFE(char CmdFE,unsigned char Wait){  
// ====================================================================================
    DMA0SZ = 1; 
    unsigned char RetryCnt = 0; 
    unsigned char TimeOutCnt = 0;   
    for(RetryCnt = 0;;RetryCnt++){  
        DMA0CTL |= DMAEN;   
        while(!(UCA1IFG & UCTXIFG));    
        UCA1TXBUF = CmdFE;  
        for(TimeOutCnt = 0;;TimeOutCnt++){  
            __delay_cycles(4000);   //0.5 ms陟包ｿｽ隶厄ｿｽ
            if(!(DMA0CTL & DMAEN)){ 
                if((RcvFEBuf[0] == RFFE_Act)||(RcvFEBuf[0] == RFFE_Rej)){   
                    return RcvFEBuf[0];   
                }   
                else if(RetryCnt >= 2){  
                    CPUState |= CPUS_CommFEErr; 
                    return RFFE_RetryErr;   
                }   
                else{   
                    break;  
                }   
            }   
            else{   
                if(TimeOutCnt >= Wait){  
                    DMA0CTL &= ~DMAEN;  
                    CPUState |= CPUS_CommFEErr; 
                    return RFFE_TimeOut;    
                }   
            }   
        }  
    }  
}

// ====================================================================================
unsigned char WaitCheckSumFE(char CmdFE,unsigned char Wait,unsigned short ucLength){  
// ====================================================================================
    DMA0SZ = ucLength;  
    unsigned char RetryCnt = 0; 
    unsigned char TimeOutCnt = 0;   
    char CheckSumRslt = 0; 
    for(RetryCnt = 0;;RetryCnt++){  
        DMA0CTL |= DMAEN;   
        while(!(UCA1IFG & UCTXIFG));    
        UCA1TXBUF = CmdFE;  
//        __delay_cycles(16000); // new
        for(TimeOutCnt = 0;;TimeOutCnt++){  
            __delay_cycles(4000);   //0.5 ms陟包ｿｽ隶厄ｿｽ
//            __delay_cycles(16000); //new
            if(!(DMA0CTL & DMAEN)){ 
                CheckSumRslt = CalcCheckSum(RcvFEBuf,ucLength);   
                if(CheckSumRslt == OK){ 
                    return RcvFEBuf[ucLength - 2];  
                }   
                else if(RetryCnt >= 2){  
                    CPUState |= CPUS_CommFEErr; 
                    return RFFE_RetryErr;   
                }   
                else{   
                    break;  
                }   
            }   
            else{   
                if(TimeOutCnt >= Wait){  
                    DMA0CTL &= ~DMAEN;  
                    CPUState |= CPUS_CommFEErr; 
                    return RFFE_TimeOut;    
                }   
            }   
        }  
    }  
}

// ====================================================================================
char CalcCheckSum(unsigned char* CalcDst,unsigned short ucLength){
// ====================================================================================
    unsigned char CalcRslt = 0; 
    unsigned short CCS_Index = 0;
    for(CCS_Index = 0; CCS_Index < (ucLength-1); CCS_Index++){   
        CalcRslt += CalcDst[CCS_Index]; 
    }   
    if(CalcDst[ucLength-1] == CalcRslt){    
        return OK;  
    }   
    else{   
        
        return NG;
    }   
}

// ====================================================================================
void SendByteOBC(unsigned char str){    
// ====================================================================================
    while(!(UCA0IFG & UCTXIFG));    
    UCA0TXBUF = str;  
}

// ====================================================================================
void MakeHeader(unsigned char PktCat,unsigned short PktLen,unsigned short SegCnt){  // PacketHeader生成
// ====================================================================================
    //先頭14byteのヘッダー生成([0]~[13])
    PreEncBuf[0] = 0xFF;
    PreEncBuf[1] = 0xFF;
    PreEncBuf[2] = Sender_KGD;      // Sender ID
    PreEncBuf[3] = PktCat;          // packet category
    PreEncBuf[4] = SendPktCnt;      // Send Packet Counter
    PreEncBuf[5] = (unsigned char)(LFXTperS_OF >> 8);   
    PreEncBuf[6] = (unsigned char)(LFXTperS_OF);        
    PreEncBuf[7] = (unsigned char)(LFXTperS >> 8);      
    PreEncBuf[8] = (unsigned char)(LFXTperS);           
    PreEncBuf[9] = (unsigned char)(PktLen >> 8);        // Packet Length 上位バイト
    PreEncBuf[10] = (unsigned char)(PktLen);            // Packet Length 下位バイト これ以降のパケット長([11]～)
    switch(PktCat){
        case SendCat_ComHK:
            PreEncBuf[11] = SendSeqCnt_ComHK;   
            PreEncBuf[12] = SegFlg_USGM + 0x00;   
            PreEncBuf[13] = 0x00;         
            SendSeqCnt_ComHK++; 
            break;

        case SendCat_Echo:
            PreEncBuf[11] = SendSeqCnt_Echo;   
            PreEncBuf[12] = SegFlg_USGM + 0x00;   
            PreEncBuf[13] = 0x00;         
            SendSeqCnt_Echo++; 
            break;

        case SendCat_SpectrCal:
            PreEncBuf[11] = SendSeqCnt_SpectrCal;   
            PreEncBuf[12] = SegFlg_USGM + 0x00;   
            PreEncBuf[13] = 0x00;         
            SendSeqCnt_SpectrCal++; 
            break;

        case SendCat_SpectrBurst:
            PreEncBuf[11] = SendSeqCnt_SpectrBurst;   
            PreEncBuf[12] = SegFlg_USGM + 0x00;   
            PreEncBuf[13] = 0x00;         
            SendSeqCnt_SpectrBurst++; 
            break;
        case SendCat_Debug:
            PreEncBuf[11] = 0x00;   
            PreEncBuf[12] = SegFlg_USGM + 0x00;   
            PreEncBuf[13] = 0x00;         

            break;

        case SendCat_RetPkt:
            PreEncBuf[11] = SendSeqCnt_RetPkt;   
            PreEncBuf[12] = SegFlg_USGM + 0x00;   
            PreEncBuf[13] = 0x00;         
            SendSeqCnt_RetPkt++; 
            break;

        case SendCat_LC_1024ms:
            PreEncBuf[11] = SendSeqCnt_LC1s;   
            PreEncBuf[12] = SegFlg_USGM + 0x00;   
            PreEncBuf[13] = 0x00;         
            SendSeqCnt_LC1s++; 
            break;

        case SendCat_LC_64ms:
            PreEncBuf[11] = SendSeqCnt_LC64ms;   
            PreEncBuf[12] = SegFlg_USGM + 0x00;   
            PreEncBuf[13] = 0x00;         
            SendSeqCnt_LC64ms++; 
            break;

        case SendCat_LC_8ms:
            PreEncBuf[11] = SendSeqCnt_LC8ms;   
            PreEncBuf[12] = SegFlg_USGM + 0x00;   
            PreEncBuf[13] = 0x00;         
            SendSeqCnt_LC8ms++; 
            break;

        case SendCat_LC_sigma:
            PreEncBuf[11] = SendSeqCnt_LCsigma;   
            PreEncBuf[12] = SegFlg_USGM + 0x00;   
            PreEncBuf[13] = 0x00;         
            SendSeqCnt_LCsigma++; 
            break;

        case SendCat_Iri_data:
            PreEncBuf[11] = SendSeqCnt_Iri;   
            PreEncBuf[12] = SegFlg_USGM + 0x00;   
            PreEncBuf[13] = 0x00;         
            SendSeqCnt_Iri++; 
            break;

        default:
            PreEncBuf[11] = 0x00;
            PreEncBuf[12] = SegFlg_USGM + 0x00;   
            PreEncBuf[13] = 0x00;         
            break;
    }
    SendPktCnt++; 
}

// ====================================================================================
void MakeTimeData(){  
// ====================================================================================
    PreEncBuf[14] = (unsigned char)(LFXTperS_OF >> 16);   
    PreEncBuf[15] = (unsigned char)(LFXTperS_OF >> 8);
    PreEncBuf[16] = (unsigned char)(LFXTperS_OF);
    PreEncBuf[17] = (unsigned char)(LFXTperS >> 8);   
    PreEncBuf[18] = (unsigned char)(LFXTperS);   

    PreEncBuf[19] = (unsigned char)(LFXTperPPS_OF >> 16);
    PreEncBuf[20] = (unsigned char)(LFXTperPPS_OF >> 8);
    PreEncBuf[21] = (unsigned char)(LFXTperPPS_OF);
    PreEncBuf[22] = (unsigned char)(LFXTperPPS >> 8);
    PreEncBuf[23] = (unsigned char)(LFXTperPPS);

    PreEncBuf[24] = (unsigned char)(PPSperS_OF >> 8);
    PreEncBuf[25] = (unsigned char)(PPSperS_OF);
    PreEncBuf[26] = (unsigned char)(PPSperS >> 8);
    PreEncBuf[27] = (unsigned char)(PPSperS);
}

// ====================================================================================
void CtrlHV(){  //HVをDACで送信する
// ====================================================================================
    AvgTemp2 = (AvgTemp2 >> 6);

    if( (AvgTemp2 < HVCon_TempLowLim) || (AvgTemp2 > HVCon_TempUpLim) ){  // 温度計２からHVを計算
        HVDAC = ( AvgTemp2 - Temp2_20deg ) * HVConSlope_f + HVConIntcpt;  // HV_Intcept + HV_Slope
    }
    else{   // 温度計１からHVを計算
        AvgTemp1 = (AvgTemp1 >> 6); 
        HVDAC = ( AvgTemp1 - Temp1_20deg ) * HVConSlope_f + HVConIntcpt;    // HV_Intcept + HV_Slope

    }

    if(HVDAC > 4095){
        HVDAC = 4095;
    }
    if(HVDAC < 0){
        HVDAC = 0;
    }
    DAC121S101(DAC_HVCon, (unsigned char)(HVDAC >> 8), (unsigned char)(HVDAC));
    AvgTemp1 = 0;
    AvgTemp2 = 0;
}

// ====================================================================================
void CtrlDiscThr(){  
// ====================================================================================
    DAC121S101(DAC_ThrUp, (unsigned char)(SetThrUp >> 8), (unsigned char)(SetThrUp)); 
    DAC121S101(DAC_ThrMid, (unsigned char)(SetThrMid >> 8), (unsigned char)(SetThrMid)); 
    DAC121S101(DAC_ThrLow, (unsigned char)(SetThrLow >> 8), (unsigned char)(SetThrLow)); 
}
