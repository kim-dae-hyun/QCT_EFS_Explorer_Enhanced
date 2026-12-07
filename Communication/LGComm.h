/*===========================================================================

                           EDIT HISTORY FOR FILE
when       who     what, where, why
--------   ---     -------------------------------------------------------------
2002.5.22  LeeKH   Error login을 위한 내용 추가 
===============================================================================*/

#if !defined(AFX_DMCOMM_H__8E7FC996_F9F8_11D1_B00B_00104B02A175__INCLUDED_)
#define AFX_DMCOMM_H__8E7FC996_F9F8_11D1_B00B_00104B02A175__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// LGComm.h : header file
//

#include "Async.h"
#include "Commport.h"
#include "Diagpkt.h"

/////////////////////////////////////////////////////////////////////////////
// CLGComm window

//#include <afxmt.h>

#define CRC_SEED           0xFFFF
#define CRC_END            0xF0B8

#define	 ESC_ASYNC			0x7d	/* Escapes special chars (0x7d, 0x7e) */
#define	 FLAG_ASYNC			0x7e	/* Ends each frame */
#define	 ESC_COMPL			0x20	/* XORed with special chars in data */
#define  ASYNC_HDLC_FLAG	   0x7E 	/* Opening/closing flag 		  */
#define  ASYNC_HDLC_ESC 	   0x7D 	/* Data Escape					  */
#define  ASYNC_HDLC_ESC_MASK   0x20 	/* XOR mask used with Data Escape */
#define  ASYNC_HDLC_CRC 		  2 	/* CRC bytes = 2 */

/*----------- Rx/Tx status ---------------*/
#define  RX_TIME_OUT		   0x00			//	TimeOut
#define  RX_ACK 			   0x01			//	No Error
#define  RX_NAK 			   0x02			//	에러 발생!! 
#define  RX_CRC_ERR 		   0x03			//	CRC 에러
#define  RX_LARGE_ERR		   0x04
#define  RX_OVER_TIME_ERR	   0x05			//	Timeout 발생.
#define  RX_NONE			   0x06
#define  RX_OK				   0x07
#define  TX_OK				   0x10
#define	 END_COMM			   0x17
#define  TX_LARGE_ERR		   0x20
#define  TX_OVER_TIME_ERR	   0x30
#define  TX_NONE			   0x40

//KV7000-2003.2.7 by dune
#define MAX_BUF_SIZE		4096
//#define MAX_BUF_SIZE		65536
#define MAX_QUEUE_SIZE		100
#define SIO_FAIL -100

//class AFX_EXT_CLASS CLGComm :public CCommPort //03.7.12 by dune
class CLGComm :public CCommPort
{
	// Construction
	CAsync m_Async;

public:
	int m_nBufLen;
	int m_nCurPos;
	char m_szBuffer[2048];

	//Error login을 위한 함수와 변수 추가 by LeeKH 2002.5.22
	CStringArray  m_strAQue;
	int m_nNumOfData;
	int m_nPacketSize;
	void          AddPacketQue(char* packet_contents);
	CString       StrToBin(char *packet_contents);
	//Error Login 파일을 생성한다
	BOOL          MakeErrorLoginFile(CString strError,int nCurrPort);
	CString       ConvBinToASCII(BYTE buff);
	//////////////////////////End 2002.5.22

	char *packet_string;
	

public:
	CLGComm();					//	Constructor
	virtual ~CLGComm();			//	Destructor
	
	// Attributes
public:
	BOOL	CommOpen(COMM_PORT _comPort = COM2, int _nBaudRate = 38400);
	void	CommClose();
	BOOL	SetComBaudRate(DWORD _dwBaudRate);
	BOOL	SetComBufSize(int _nInSize, int _nOutSize);
	BOOL	SetComPort(COMM_PORT port);
	void	SioSendS(char szBuf[MAX_BUF_SIZE], int _nLen);
	char	SioGetC(int& nState);
	void	Clear();// { CCommPort::Clear(); m_nBufLen= m_nCurPos = 0;}
	BOOL	SetupBCD();
	BOOL	MessageFetch();
	int		GetPacket(diag_req_pkt_type* pReq, diag_rsp_pkt_type* pRsp,
						int nReqSize, int nWait = 1000, BOOL _fDownload = FALSE);
	int		AsyncTxRx(diag_req_type *req, diag_rsp_type *rsp, int m_nWait, BOOL downState);
	void	Sleep(int sec);
	BOOL	SendData(diag_req_type *req, int len, BOOL dState);
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DMCOMM_H__8E7FC996_F9F8_11D1_B00B_00104B02A175__INCLUDED_)
