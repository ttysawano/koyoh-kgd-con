/*
 * CommonFunction.c
 *
 *  Created on: 2019/06/04
 *      Author: owner
 */

#include <CommonFunction.h>

// ====================================================================================
// 汎用関数定義
// ====================================================================================

/****************************************************************************************/
int Encode_Slip(unsigned char *send_packet, unsigned char *encode_packet,int send_packet_len)
/****************************************************************************************/
{
  int i = 0;
  int encode_packet_len = 0;

  encode_packet[0] = 0xf3;
  encode_packet_len = 1;

  for(i=0; i<send_packet_len; i++){
    if(send_packet[i] == 0xf3){
      encode_packet[encode_packet_len++] = 0xdb;
      encode_packet[encode_packet_len++] = 0xdc;
    }
    else if(send_packet[i] == 0xdb){
      encode_packet[encode_packet_len++] = 0xdb;
      encode_packet[encode_packet_len++] = 0xdd;
    }
    else{
      encode_packet[encode_packet_len++] = send_packet[i];
    }
  }

  encode_packet[encode_packet_len++] = 0xf3;

  return encode_packet_len;

}


/*****************************************************************/
int Calc_CRC(const unsigned char *pcrc , int lencrc)
/*****************************************************************/
{
  int i = 0;
  unsigned short crc;
  crc = 0x0000;
  while(lencrc--){
    crc ^= (unsigned short)(*pcrc++ << 8);
    for(i=0;i<8;i++){
      if(crc&0x8000){
    crc <<= 1;
    crc ^= 0x1021;
      }else{
    crc <<=1;
      }
    }
  }
  return crc;
}

#pragma PERSISTENT(crc_flag)
char CRCFlag = 0;

/********************************************************************/
int CRC_Check(unsigned char *rpacket , int size)
/********************************************************************/
{
  unsigned short crc = 0;
  unsigned short receive_crc = 0;

  receive_crc |= (unsigned short)(rpacket[size] << 8);
  receive_crc |= (unsigned short)(rpacket[size+1]);

  crc = Calc_CRC(rpacket, size);

  if(crc != receive_crc){

    return NG;

  }

  return OK;
}
