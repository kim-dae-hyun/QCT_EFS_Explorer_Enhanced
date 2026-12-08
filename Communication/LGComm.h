#if !defined(AFX_DMCOMM_H__8E7FC996_F9F8_11D1_B00B_00104B02A175__INCLUDED_)
#define AFX_DMCOMM_H__8E7FC996_F9F8_11D1_B00B_00104B02A175__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

#include "CrcLib.h"
#include "Commport.h"
#include "Diagpkt.h"
/////////////////////////////////////////////////////////////////////////////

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

#ifndef MAX_BUF_SIZE
#define MAX_BUF_SIZE		4096
#endif
#define SIO_FAIL -100

class CLGComm :public CCommPort
{
	// Construction
public:
	int m_nBufLen : 12;
	int m_nCurPos : 12;
	char m_szBuffer[MAX_BUF_SIZE];
	CCRCLIB m_crc;

public:
	CLGComm();					//	Constructor
	virtual ~CLGComm();			//	Destructor
	
	// Attributes
public:
	BOOL	CommOpen(COMM_PORT _comPort = 1, int _nBaudRate = 38400);
	void	CommClose();
	BOOL	SetComBaudRate(DWORD _dwBaudRate);
	BOOL	SetComBufSize(int _nInSize, int _nOutSize);
	BOOL	SetComPort(COMM_PORT port);
	char	SioGetC(int& nState, int _nWaitTime = 1000);
	void	SioSendS(char* buf, int length);

	void	Clear();// { CCommPort::Clear(); m_nBufLen= m_nCurPos = 0;}
	BOOL	SetupBCD();
	int		AsyncTxRx(diag_req_type* _pReq, diag_rsp_type* _pRsp, int _nReqSize, int _nWaitTime = 1000);
	BOOL	SendData(diag_req_type *req, int len, int _nWaitTime = 1000);
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DMCOMM_H__8E7FC996_F9F8_11D1_B00B_00104B02A175__INCLUDED_)
