/*
 * KGDproto_CON_Function.h
 *
 *  Created on: 2019/06/04
 *      Author: owner
 */

#ifndef KGDPROTO_CON_FUNCTION_H_
#define KGDPROTO_CON_FUNCTION_H_

// ====================================================================================
//
// ====================================================================================
#define DAC_ThrLow 1  //
#define DAC_ThrMid 2
#define DAC_ThrUp 3
#define DAC_HVCon 4

// ====================================================================================
//
// ====================================================================================
extern unsigned char SecMaker;
extern unsigned char MinMaker;

// ====================================================================================
//
// ====================================================================================
#define MPF_8msProc 0b00000001    //
#define MPF_64msProc 0b00000010    //
#define MPF_1sProc 0b00000011    //
#define MPF_65sProc 0b00000111    //

#define MPF_8msProc_Shifted 0b00100000    //
#define MPF_64msProc_Shifted 0b01000000    //
#define MPF_1sProc_Shifted 0b01100000    
#define MPF_65sProc_Shifted 0b11100000    

#define MPF_ProcRcvCmd 0b00001000 
#define MPF_CommFE 0b00010000 
#define MPF_SendDataOBC 0b00100000 
#define MPF_SendHKOBC 0b01000000    

extern unsigned char  MainProcFlag;  

// ====================================================================================

// ====================================================================================
#define TIMEUP_TA0CCR0 15999    
#define TIMEUP_TA0CCR1 8000    

// ====================================================================================

// ====================================================================================
extern unsigned short PPSperS;  
extern unsigned short LFXTperPPS;  
extern unsigned short LFXTperS;  
extern unsigned short PPSperS_OF;  
extern unsigned long LFXTperPPS_OF; 
extern unsigned long LFXTperS_OF; 

// ====================================================================================

// ====================================================================================
extern unsigned short LC64msLowCON;  
//extern unsigned char LC64msLowCON;
//extern unsigned char LC64msLowCONOF;
//extern unsigned char LC64msMidCON;
//extern unsigned char LC64msMidCONOF;
//extern unsigned char LC64msUpCON;
//extern unsigned char LC64msUpCONOF;


extern unsigned short LC64msMidCON;  
extern unsigned short LC64msUpCON;  

extern unsigned short LC1024msUp;
extern unsigned short LC1024msMid;
extern unsigned short LC1024msLow;


// ====================================================================================

// ====================================================================================
#define CRC_LENGTH 2

// ====================================================================================
// search grb
// ====================================================================================

#define grbsize 16 


// extern unsigned char grbdata;
extern unsigned short grbsqrtLow;
extern unsigned short grbsqrtMid;
extern unsigned short grbsqrtUp;
extern unsigned short grb64sqrtLow;
extern unsigned short grb64sqrtMid;
extern unsigned short grb64sqrtUp;
extern unsigned char countg;
extern unsigned char sfmsbin;

extern float grbavrLow;
extern float grbavrMid;
extern float grbavrUp;

extern float grbavrLow64ms;
extern float grbavrMid64ms;
extern float grbavrUp64ms;

extern unsigned char grbdist;
extern unsigned short grbsumLow;
extern unsigned short grbsumMid;
extern unsigned short grbsumUp;

extern short A64sigma; // 64ms sigma which is calculated before GRB Mode
extern short B64sigma; // 64ms sigma which is calculated before GRB Mode
extern short C64sigma; // 64ms sigma which is calculated before GRB Mode
extern short D64sigma; // 64ms sigma which is calculated before GRB Mode
extern short E64sigma; // 64ms sigma which is calculated before GRB Mode
extern short F64sigma; // 64ms sigma which is calculated before GRB Mode
extern short G64sigma; // 64ms sigma which is calculated before GRB Mode
extern short H64sigma; // 64ms sigma which is calculated before GRB Mode
extern short I64sigma; // 64ms sigma which is calculated before GRB Mode
extern short J64sigma; // 64ms sigma which is calculated before GRB Mode
extern short K64sigma; // 64ms sigma which is calculated before GRB Mode
extern short L64sigma; // 64ms sigma which is calculated before GRB Mode
extern short M64sigma; // 64ms sigma which is calculated before GRB Mode
extern short N64sigma; // 64ms sigma which is calculated before GRB Mode
extern short O64sigma; // 64ms sigma which is calculated before GRB Mode
extern short P64sigma; // 64ms sigma which is calculated before GRB Mode
extern short A1sigma; // 1s sigma which is calculated before GRB Mode

extern unsigned short LC1024msLowBuf[grbsize];  
extern unsigned short LC1024msMidBuf[grbsize];  
extern unsigned short LC1024msUpBuf[grbsize];  

// ====================================================================================

// ====================================================================================
#define PreEncBufSize 1024    
#define EncDataBufSize 2048
#define EncHKBufSize 152
extern unsigned char PreEncBuf[PreEncBufSize];  
extern unsigned char EncDataBuf[EncDataBufSize];    
extern unsigned char EncHKBuf[EncHKBufSize];   

// ====================================================================================

// ====================================================================================
#define LCBufSize 16 


//extern unsigned char LC64msLow[LCBufSize];






// ====================================================================================
// lc low 64
// ====================================================================================


extern unsigned char LC64msLowA;
extern unsigned char LC64msLowAOF;
extern unsigned char LC64msLowB;
extern unsigned char LC64msLowBOF;
extern unsigned char LC64msLowC;
extern unsigned char LC64msLowCOF;
extern unsigned char LC64msLowD;
extern unsigned char LC64msLowDOF;
extern unsigned char LC64msLowE;
extern unsigned char LC64msLowEOF;
extern unsigned char LC64msLowF;
extern unsigned char LC64msLowFOF;
extern unsigned char LC64msLowG;
extern unsigned char LC64msLowGOF;
extern unsigned char LC64msLowH;
extern unsigned char LC64msLowHOF;
extern unsigned char LC64msLowI;
extern unsigned char LC64msLowIOF;
extern unsigned char LC64msLowJ;
extern unsigned char LC64msLowJOF;
extern unsigned char LC64msLowK;
extern unsigned char LC64msLowKOF;
extern unsigned char LC64msLowL;
extern unsigned char LC64msLowLOF;
extern unsigned char LC64msLowM;
extern unsigned char LC64msLowMOF;
extern unsigned char LC64msLowN;
extern unsigned char LC64msLowNOF;
extern unsigned char LC64msLowO;
extern unsigned char LC64msLowOOF;
extern unsigned char LC64msLowP;
extern unsigned char LC64msLowPOF;

extern unsigned short L64msLowA;
extern unsigned short L64msLowB;
extern unsigned short L64msLowC;
extern unsigned short L64msLowD;
extern unsigned short L64msLowE;
extern unsigned short L64msLowF;
extern unsigned short L64msLowG;
extern unsigned short L64msLowH;
extern unsigned short L64msLowI;
extern unsigned short L64msLowJ;
extern unsigned short L64msLowK;
extern unsigned short L64msLowL;
extern unsigned short L64msLowM;
extern unsigned short L64msLowN;
extern unsigned short L64msLowO;
extern unsigned short L64msLowP;

// ====================================================================================
// lc mid 64
// ====================================================================================


extern unsigned char LC64msMidA;
extern unsigned char LC64msMidAOF;
extern unsigned char LC64msMidB;
extern unsigned char LC64msMidBOF;
extern unsigned char LC64msMidC;
extern unsigned char LC64msMidCOF;
extern unsigned char LC64msMidD;
extern unsigned char LC64msMidDOF;
extern unsigned char LC64msMidE;
extern unsigned char LC64msMidEOF;
extern unsigned char LC64msMidF;
extern unsigned char LC64msMidFOF;
extern unsigned char LC64msMidG;
extern unsigned char LC64msMidGOF;
extern unsigned char LC64msMidH;
extern unsigned char LC64msMidHOF;
extern unsigned char LC64msMidI;
extern unsigned char LC64msMidIOF;
extern unsigned char LC64msMidJ;
extern unsigned char LC64msMidJOF;
extern unsigned char LC64msMidK;
extern unsigned char LC64msMidKOF;
extern unsigned char LC64msMidL;
extern unsigned char LC64msMidLOF;
extern unsigned char LC64msMidM;
extern unsigned char LC64msMidMOF;
extern unsigned char LC64msMidN;
extern unsigned char LC64msMidNOF;
extern unsigned char LC64msMidO;
extern unsigned char LC64msMidOOF;
extern unsigned char LC64msMidP;
extern unsigned char LC64msMidPOF;

extern unsigned short L64msMidA;
extern unsigned short L64msMidB;
extern unsigned short L64msMidC;
extern unsigned short L64msMidD;
extern unsigned short L64msMidE;
extern unsigned short L64msMidF;
extern unsigned short L64msMidG;
extern unsigned short L64msMidH;
extern unsigned short L64msMidI;
extern unsigned short L64msMidJ;
extern unsigned short L64msMidK;
extern unsigned short L64msMidL;
extern unsigned short L64msMidM;
extern unsigned short L64msMidN;
extern unsigned short L64msMidO;
extern unsigned short L64msMidP;




// ====================================================================================
// lc up 64
// ====================================================================================


extern unsigned char LC64msUpA;
extern unsigned char LC64msUpAOF;
extern unsigned char LC64msUpB;
extern unsigned char LC64msUpBOF;
extern unsigned char LC64msUpC;
extern unsigned char LC64msUpCOF;
extern unsigned char LC64msUpD;
extern unsigned char LC64msUpDOF;
extern unsigned char LC64msUpE;
extern unsigned char LC64msUpEOF;
extern unsigned char LC64msUpF;
extern unsigned char LC64msUpFOF;
extern unsigned char LC64msUpG;
extern unsigned char LC64msUpGOF;
extern unsigned char LC64msUpH;
extern unsigned char LC64msUpHOF;
extern unsigned char LC64msUpI;
extern unsigned char LC64msUpIOF;
extern unsigned char LC64msUpJ;
extern unsigned char LC64msUpJOF;
extern unsigned char LC64msUpK;
extern unsigned char LC64msUpKOF;
extern unsigned char LC64msUpL;
extern unsigned char LC64msUpLOF;
extern unsigned char LC64msUpM;
extern unsigned char LC64msUpMOF;
extern unsigned char LC64msUpN;
extern unsigned char LC64msUpNOF;
extern unsigned char LC64msUpO;
extern unsigned char LC64msUpOOF;
extern unsigned char LC64msUpP;
extern unsigned char LC64msUpPOF;

extern unsigned short L64msUpA;
extern unsigned short L64msUpB;
extern unsigned short L64msUpC;
extern unsigned short L64msUpD;
extern unsigned short L64msUpE;
extern unsigned short L64msUpF;
extern unsigned short L64msUpG;
extern unsigned short L64msUpH;
extern unsigned short L64msUpI;
extern unsigned short L64msUpJ;
extern unsigned short L64msUpK;
extern unsigned short L64msUpL;
extern unsigned short L64msUpM;
extern unsigned short L64msUpN;
extern unsigned short L64msUpO;
extern unsigned short L64msUpP;


// ====================================================================================
// LC
// ====================================================================================
#define RcvBufSize 100 
#define DecBufSize 50    
extern unsigned char RcvBuf[RcvBufSize];  

// ====================================================================================

// ====================================================================================
extern unsigned char RcvWp;

// ====================================================================================

// ====================================================================================
//extern unsigned char  Send_cat;
extern unsigned char  SendPktCnt;
//extern unsigned int   Send_pkt_time;
//extern unsigned short Send_pkt_len;
extern unsigned char  SendSeqCnt_RetPkt;
extern unsigned char  SendSeqCnt_ComHK;
extern unsigned char  SendSeqCnt_GndHK;
extern unsigned char  SendSeqCnt_Echo;
extern unsigned char  SendSeqCnt_LC1s;
extern unsigned char  SendSeqCnt_LC64ms;
extern unsigned char  SendSeqCnt_LC8ms;
extern unsigned char  SendSeqCnt_LCsigma;
extern unsigned char  SendSeqCnt_Iri;
extern unsigned char  SendSeqCnt_SpectrBurst;
extern unsigned char  SendSeqCnt_SpectrCal;
//extern unsigned char  Send_adu_seg_flg;
extern unsigned short SendAduSegCnt;

// ====================================================================================

// ====================================================================================
//extern static unsigned char  Recieve_sender;
extern unsigned char  RcvCat;
//extern unsigned char  Recieve_pkt_cnt;
//extern unsigned int   Recieve_pkt_time;
//extern unsigned short Recieve_pkt_len;
extern unsigned char  RcvSeqCnt;
//extern unsigned char  Recieve_adu_seg_flg;
extern unsigned short RcvAduSegCnt;

// ====================================================================================

// ====================================================================================
extern char DecState;
extern unsigned char DecSrcRp;
extern unsigned char DecDstWp;
extern unsigned char RcvCmd;
extern unsigned char RcvArg[8];

// ====================================================================================

// ====================================================================================
#define DS_Wait 0
#define DS_Rcv 1
#define DS_RcvStart 2
#define DS_Esc 3

// ====================================================================================
// コマンド識別 番号
// ====================================================================================
#define RC_gcleardata 0x20
#define RC_greqcaldata 0x32
#define RC_greqspecdata 0x33
#define RC_greq1sdata 0x34
#define RC_greq64msdata 0x35
#define RC_greq8msdata 0x36
#define RC_greqsigmadata 0x40
#define RC_genbltrig 0x22
#define RC_gsettrigthr 0x23
#define RC_gsetdiscthr 0x24
#define RC_gsethv 0x25
#define RC_gsetlrt 0x26
#define RC_gsettemplim 0x27
#define RC_gstartdaq 0x28
#define RC_InitAll 0x29
#define RC_IniPPS 0x30
#define RC_greqburstdata 0x31
#define RC_gchangesigma 0x37

#define RC_gextrig 0x60
#define RC_gstopdaq 0x61
#define RC_gdowntrig 0x62
#define RC_greturndaq 0x63
#define RC_gstopburst 0x64 // stop burst mode
#define RC_gmaskon 0x65 // mask on
#define RC_gmaskoff 0x66 // mask off

#define RC_gecho 0x80
#define RC_greqhk 0x81
#define RC_gresetpps 0x82
#define RC_gstartdata 0x83
#define RC_gstopdata 0x84
#define RC_gwritefe 0x85
#define RC_greqfedata 0x86
#define RC_greqfestatus 0x87

#define RC_greqir 0x90 // req iridium data
#define RC_greqmiss 0x91
// #define RC_gretdaq 0xA2

// ====================================================================================

// ====================================================================================
extern char DataID;
extern unsigned char ListNUM;
#define DID_LC8msUp 0x41
#define DID_LC8msMid 0x42
#define DID_LC8msLow 0x43
#define DID_LC64msUp 0x44
#define DID_LC64msMid 0x45
#define DID_LC64msLow 0x46
#define DID_LC1sUp 0x47
#define DID_LC1sMid 0x48
#define DID_LC1sLow 0x49

#define DID_SpectrBurst 0x6a
#define DID_SpectrCal 0x6b

#define DataID_All 0x2a

// ====================================================================================

// ====================================================================================
extern unsigned char RcvCnt; 
extern unsigned char RejCnt; 
extern unsigned char ActCnt; 
extern unsigned char CRCErrCnt; 
extern unsigned char fedata;
extern unsigned char fedataof; // short fedata >>8
extern unsigned char hkdebug;
extern unsigned char hkdebug1;
extern unsigned char festatus;
extern unsigned char sigma; //1s sigma
extern unsigned char sigma64ms; // 64ms sigma
extern unsigned short sigma_squ;
extern unsigned short sigma64ms_squ;
extern unsigned char bin64ms; // 0~ 15
extern unsigned char bin1s; // 0 or 1
// ====================================================================================

// ====================================================================================
extern unsigned char SRT_Thr; 
extern unsigned char LRT_Thr; 
extern unsigned char LRT_BinWidth; 
extern unsigned char LRT_FitBins; 
extern unsigned char EnblBurstTrig; 

#define EBT_SRT 0xF0;   
#define EBT_LRT 0x0F;   

// ====================================================================================
// CPU Status
// ====================================================================================
extern unsigned char CPUState;      // CPU Status
#define CPUS_DAQ 0b00000001         
#define CPUS_Burst 0b00000010       
#define CPUS_CommFEErr 0b00000100   
#define CPUS_SendOBCErr 0b00001000  
#define CPUS_extrigger 0b00010000   // extrigger flag high
#define CPUS_cal 0b00100000         //
// ====================================================================================
// for 64ms grb detect flag
// ====================================================================================
extern unsigned char Burststate;    
#define BURST_STATE 0b00000001     
// ====================================================================================
// Mask
// ====================================================================================
extern unsigned char Maskstate;    //Maskの状態 OFF:0x00
#define Mask_On 0b00000001     
// ====================================================================================
// KGD Sender ID, Packt Category, 定義
// ====================================================================================
#define Sender_KGD 0x40             // sender ID
#define SendCat_Iri_data 0xc0       // packet category: IRIDIUM data
#define SendCat_RetPkt 0xc3         // packet category: Return Packet
#define SendCat_ComHK 0xc4          // packet category: Common HK
#define SendCat_Echo 0xc5           // packet category: Echo
#define SendCat_Debug 0xc6          // packet category: 
#define SendCat_SpectrCal 0xc7      // packet category: Cal spectrum
#define SendCat_SpectrBurst 0xc8    // packet category: Burst 1024ms spectrum
#define SendCat_LC_1024ms 0xc9      // packet category: 1024msLC
#define SendCat_LC_64ms 0xca        // packet category: 64nsLC
#define SendCat_LC_8ms 0xcb         // packet category: 8msLC
#define SendCat_LC_sigma 0xcc       // packet category:
#define SegFlg_CSGM (0b00 << 6)     // 
#define SegFlg_FSGM (0b01 << 6)     // 
#define SegFlg_LSGM (0b10 << 6)     // 
#define SegFlg_USGM (0b11 << 6)     // 

// ====================================================================================

// ====================================================================================
#define ADC_Sense5VCur 0  
#define ADC_HVCur 1
#define ADC_ThrLow 2
#define ADC_ThrMid 3
#define ADC_ThrUp 4
#define ADC_HVVolt 5
#define ADC_Temp2 6
#define ADC_Temp1 7

// ====================================================================================

// ====================================================================================
extern unsigned short HVCur; 
extern unsigned short HVVolt; 
extern signed short HVDAC;      
extern unsigned short Sense5VCur;     
extern unsigned short Temp1; 
extern unsigned short Temp2; 
extern signed char Temp1_UpLim;     
extern signed char Temp1_LowLim;   
extern float HVConSlope_f;  //HV貂ｩ蠎ｦ陬懈ｭ｣菫よ焚[V/K]
extern float HVConIntcpt_f;  
extern unsigned short ThrLow;  
extern unsigned short ThrMid;  
extern unsigned short ThrUp;  
extern unsigned short SetThrLow;  
extern unsigned short SetThrMid;  
extern unsigned short SetThrUp;  

// ====================================================================================

// ====================================================================================
extern unsigned short EncDataLen;   
extern unsigned short EncHKLen; 

// ====================================================================================

// ====================================================================================
extern unsigned char RetFlag;   
#define RF_CRCErr 0b00000010    
#define RF_Rej 0b00000100   
#define RF_Act 0b00001000   
#define RetPktOnly 0x00     

// ====================================================================================

// ====================================================================================
extern unsigned char LC64msCnt;   
extern unsigned char LC1024msdst; 
extern unsigned char SB_time;
// ====================================================================================

// ====================================================================================
extern unsigned char SendOBCFlag;   
#define SOF_Data 0xF0    
#define SOF_HK 0x0F    

// ====================================================================================

// ====================================================================================
extern unsigned char DataNum;   
/*
#define CmdFE_StartDAQ 0b00000001
#define CmdFE_StopDAQ 0b00000010
#define CmdFE_64msRoutine 0b00000100
#define CmdFE_StartSpectrBurst 0b00000000
#define CmdFE_StopSpectrBurst 0b00100000
#define CmdFE_ReqSpectrBurst 0b01000000
#define CmdFE_ClearSpectrBurst 0b01100000
#define CmdFE_StartSpectrCal 0b10000000
#define CmdFE_StopSpectrCal 0b10100000
#define CmdFE_ReqSpectrCal 0b11000000
#define CmdFE_ClearSpectrCal 0b11100000
#define CmdFE_WriteOnFE 0b11110000
#define CmdFE_ReqDebugData 0b11101000
#define CmdFE_ReqLightCulve 0b10110000
#define CmdFE_Reqfestatus 0b11111101
#define CmdFE_ReqlLC 0b00100000 //32*/

#define CmdFE_ReqSpectrCal 0b00000000 //0 1~2
#define CmdFE_ReqSpectrBurst 0b01000000 //64 65~112
#define CmdFE_Req64msLC 0b10000000 //128 129~140
#define CmdFE_ReqlLC 0b11000000 //192 193~198

#define CmdFE_ReqSpectrBurst_Shifted 0b00000001 //1
#define CmdFE_ReqSpectrCal_Shifted 0b00000000 //0
#define CmdFE_Req64msLC_Shifted 0b00000010 //2
#define CmdFE_ReqlLC_Shifted 0b00000011 //3


#define CmdFE_StartDAQ 0b00000011 //3
#define CmdFE_StopDAQ 0b00000100 //4

#define CmdFE_64msRoutine 0b00000101 //5
#define CmdFE_StartSpectrBurst 0b00000110 //6
#define CmdFE_StopSpectrBurst 0b00000111 //7
#define CmdFE_ClearSpectrBurst 0b00001000 //8
#define CmdFE_StartSpectrCal 0b00010000 //16
#define CmdFE_StopSpectrCal 0b00010001 //17
#define CmdFE_ClearSpectrCal 0b00010010 //18
#define CmdFE_ReqLightCulve 0b00010100 //20
#define CmdFE_Req8msLC 0b00100000 //32
#define CmdFE_Reqiri 0b00100001 //33
#define CmdFE_WriteOnFE 0b00010101  //21
#define CmdFE_ReqDebugData 0b00010110 //22
#define CmdFE_Reqfestatus 0b11111101 //253 */
// ====================================================================================

// ====================================================================================
#define RFFE_CheckSumErr 0b00000010    
#define RFFE_Rej 0b00000100   
#define RFFE_Act 0b00001000   
#define RFFE_TimeOut 0b00010000 
#define RFFE_RetryErr 0b00100000 

// ====================================================================================

// ====================================================================================
#define RcvFEBufSize 1024
extern unsigned char RcvFEBuf[RcvFEBufSize];

// ====================================================================================

// ====================================================================================
#define Temp1_20deg 2976   //
#define Temp2_20deg 3389   //
extern signed short HVConIntcpt;  //
extern signed long AvgTemp1;  //
extern signed long AvgTemp2;  //
extern signed short HVCon_TempUpLim;   //
extern signed short HVCon_TempLowLim;   //

// ====================================================================================
//
// ====================================================================================
void Init_ClkSys();

// ====================================================================================
//
// ====================================================================================
void Init_GPIO();

// ====================================================================================
//
// ====================================================================================
void Init_TimerA0();
void Init_TimerA1();
void Init_TimerB0();

// ====================================================================================
//
// ====================================================================================
void Init_UCA0();
void Init_UCA1();

// ====================================================================================
//
// ====================================================================================
void Init_DMA0();
void Init_DMA1();

// ====================================================================================
//
// ====================================================================================
void GetLocalTime();
void Init_LCarray();

// ====================================================================================
//
// ====================================================================================
void Init_SendSeqCnt();

// ====================================================================================
//
// ====================================================================================
void CollHK();

// ====================================================================================
//
// ====================================================================================
void Decode_Slip();

// ====================================================================================
//
// ====================================================================================
void ProcRcvCmd();

// ====================================================================================
//
// ====================================================================================
unsigned short MakeComHK();    //

// ====================================================================================
//
// ====================================================================================
unsigned short MakeRetPkt(unsigned short RetDstWp);   //

// ====================================================================================
//
// ====================================================================================
void SendDataOBC(unsigned short ucLength);
void SendHKOBC(unsigned short ucLength);
void CommFE(char Cmd,char DataID,char DataNum);
unsigned char WaitRetFE(char CmdFE,unsigned char Wait);
unsigned char WaitCheckSumFE(char CmdFE,unsigned char Wait,unsigned short ucLength);
char CalcCheckSum(unsigned char* CalcDst,unsigned short ucLength);
void SendByteOBC(unsigned char str);
void MakeHeader(unsigned char PktCat,unsigned short PktLen,unsigned short SegCnt);
void MakeTimeData();
void LCFE();
void Init_LCsmall();
void Init_hen();
void Init_LCinfo();
// ====================================================================================
//
// ====================================================================================
void CtrlHV();
void CtrlDiscThr();


#endif /* KGDPROTO_CON_FUNCTION_H_ */
