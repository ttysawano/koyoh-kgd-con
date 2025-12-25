/*
 * CommonFunction.h
 *
 *  Created on: 2019/06/04
 *      Author: owner
 */

#ifndef COMMONFUNCTION_H_
#define COMMONFUNCTION_H_



// ====================================================================================
// マクロ定義 : Flag OK・NG
// ====================================================================================

#define OK 0
#define NG -1

/*　OBCとの通信でエンコードを行う
 * *send_packetにエンコード前の配列アドレス
 * *encode_packetにエンコード後の配列アドレス
 * send_packet_lenにエンコード前の配列長
 */
int Encode_Slip(unsigned char *send_packet, unsigned char *encode_packet,int send_packet_len);


int Calc_CRC(const unsigned char *pcrc , int lencrc);

extern char CRCFlag;

int CRC_Check(unsigned char *rpacket, int size);


#endif /* COMMONFUNCTION_H_ */
