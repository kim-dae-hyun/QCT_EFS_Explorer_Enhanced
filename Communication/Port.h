/*===========================================================================

                           EDIT HISTORY FOR FILE
when       who     what, where, why
---------  ---     ----------------------------------------------------------
2002.04.18 LeeKH   A_KEY를 Read할 수 있도록 3733929를 입력하도록 Functionc추가 
2002.05.09 sandman Data Mode에서 바로 115200 Baudrate으로 변경하는 함수 추가 
2002.05.23 Joe     COM16까지 쓰도록 변경
2002.07.27 LeeKH   Refurbish할경우 efs를 Packet Command로 Clear한다
===============================================================================*/

#if !defined(AFX_PORT_H__BE63E0A1_DA98_4665_9C60_DBC802863DDD__INCLUDED_)
#define AFX_PORT_H__BE63E0A1_DA98_4665_9C60_DBC802863DDD__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Port.h : header file

#include "LGComm.h"

#include <afxmt.h>

//#include "NVBackUp.h"			// For CDataBackUp by bk
//#include "2dload.h"				// For DLOAD_ACK_F

#define MAX_BUF_SIZE		4096
#define MAX_QUEUE_SIZE		100
#define SIO_FAIL -100

/*
#define RX_TIME_OUT		     0
#define RX_OK			     1
#define RX_CRCERROR		     2
#define RX_BAD			     3
#define RX_NACK			     4 
#define END_OF_READING	     5
#define END_OF_WRITING	     6
#define GO_FAIL              7
#define RAM_WRITE_FAIL	     8
#define ERASING			     9
#define ERASE_FAIL		    10
#define BURNING			    11
#define BURNING_FAIL	    12
#define BURNING_COMPLETE	13
#define EV_MODE_OFFLINE_D	14
#define EV_DLOAD			15
#define EV_SEND_RAM_FILE	16
#define EV_GO				17
#define READING				18
#define WRITING				19
#define CHECK_SUM			20
#define CHECK_FAIL			21
#define GO_START			22
*/



// COM1 ~ COM10에 대한 wMaskValue 변수에 저장 Bit 위치
#define COM1_MASK_VALUE			0
#define COM2_MASK_VALUE			1
#define COM3_MASK_VALUE			2
#define COM4_MASK_VALUE			3
#define COM5_MASK_VALUE			4
#define COM6_MASK_VALUE			5
#define COM7_MASK_VALUE			6
#define COM8_MASK_VALUE			7
#define COM9_MASK_VALUE			8
#define COM10_MASK_VALUE		9
#define COM11_MASK_VALUE		10
#define COM12_MASK_VALUE		11
#define COM13_MASK_VALUE		12
#define COM14_MASK_VALUE		13
#define COM15_MASK_VALUE		14
#define COM16_MASK_VALUE		15
//##0809 test
#define COM17_MASK_VALUE		16
#define COM18_MASK_VALUE		17
#define COM19_MASK_VALUE		18
#define COM20_MASK_VALUE		19

#define USB_MASK_VALUE			14	//USB 2002.3.11 By Joe

#define CBR_NONE			0


/////////////////////////////////////////////////////////////////////////////
// CPort window

class CPort : public CWnd
{
// Construction
public:
	CPort();
	virtual ~CPort();

// Attributes
public:

	CLGComm		m_SerialComm;
//	CLGUsbComm	m_USBComm;

	int		m_nCurrPort;
	short	m_nDownArea;
	short	m_nUSBHub;
	short	m_nUSBPort;
	short	m_nUSBSeq;
	bool	m_bUSB;

	BOOL	m_bRxState;
	BOOL	m_bRxOK;			// Packet 통신 결과 저장.
	BOOL	m_bEndCom;
	int     m_nBaudRate;

	//외부 입력된 spc를 저장하는 변수로 default = "000000"가 들어 있다.
	char                cSPC[6];

	////////////////////////////////////////////////////////////////////////
	// Dialog의 Progress Bar ctrl 관련 변수 
    
	//Progress ctrl에서 전체 다운로드 할 pkt의 수로 진행률에 사용하는 값을 저장하는 변수
	int                 m_nTotal_Down;   

/*	
	//Download할 Script File의 이름 저장 변수
	CString             m_szSCRFile;


	//////////////////////////////////////////////////////////////////////
	// 다운로드 시 초기 시작 baud rate 및 port 정보 관련 변수 
	
	//Baud rate : 115200bps인지를 확인하는 bool 변수(TRUE:115200bps, FALSE: No 115200bps)
	bool                BAUDRATE115200;
	
	//prl down 시 prl down이 성공했는 지 여부를 확인하는 변수
	boolean             bCRC_Check; 

	bool               bScrDown;
*/
	//////////////////////////////////////////////////////////////////////////////////////////
	// Timer Calculation 관련 변수 
	
	clock_t				m_clockStart;//시작 시간 설정		
	
	clock_t				m_clockFinish;//종료 시간 설정
	
	CString             strDisplay;//계산된 시간을 dialog에 표시하기 위해서 계산 시간 text data를 저장하는 변수   

	
	//////////////////////////////////////////////////////////////////////////////////////////////
	// 
    int               m_nErrorMessageNumber; // Error message number
	
	
	
	// Min & etc. data Backup유무를 결정하는 bool 변수(TRUE : Backup, FALSE : No Backup)
	bool               bMinselection;      
	
	bool               bNvEdit;       
	
	///////////////////////////////////////////////////////////////////////////////////
	// Data Flash process 관련 변수
	
	//Data Flash process가 사용되는 지 여부를 결정하는 변수 (TRUE : 사용. FALSE : 비사용) 
	bool               bDataFlashProc;
	
	//Data Flash process중 실제 수행될 작업을 선택하는 변수( 1: Erase , 2: Read , 3: Write )
	short              nDataFlashFunc;  
	
	//Data Flash process  Erase start address 
	dword              nEraseStartAddress;
	
	//Data Flash Write Start address
	dword              nWriteStartAddress;  
	
	//Data Flash Erase block number
	short              nEraseBlockNum;
	
	//Data Flash Read Start address
	dword              nReadStartAddr;
	
	//Data Flash Read End address 
	dword              nReadEndAddress;
	
	//Data Flash Write File 
	CString            m_szWriteFile;
	
	//Data Flash Save File
	CString            m_szReadFile; 
	
	////////////////////////////////////////////////////////////////////////////////////
	// Burning 관련 변수  
	
	// Burning시 check 유무를 구분하는 변수 
	bool               bCheck_verify; 

	bool               bScrError;
	
	bool               bOnlyScr;//2000.12.27

    //EFS Backup시 Write되는 파일의 갯수를 저장한다 by LeeKH 2001.8.20 #010815
	DWORD         Progress_Go_Cnt;
	///////////////////////////////////////////end 2001.8.20

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPort)
	//}}AFX_VIRTUAL

// Implementation
public:
	void ClearRemainedDirNum();
	void EntryLgtServiceMenu();
	void EntryKtfServiceMenu();
	void EntrySktServiceMenu();
	void RegistServiceMenu(CString strMDN, CString strVender);
	BOOL ModeOfflineD();	
	int ModeReset();
	bool USBOpen(int nPort);
	bool PortOpen(int nPort);
	void PortClose();
	
	UINT AsyncTxRx(diag_req_type *pReq, diag_rsp_type* pRsp, int nTxLen, int nWait, bool bDload);
	int  SetPortInfo(short nProgramUseArea, WORD wPortMaskValue, short nUSBHub, short nUSBPort, short nUSBSeq);

	int ChangeToDM(int nPort);
	bool ChangeDMTo115200();
	bool ChangeDMTo38400();
	bool ChangeDM(int nPort);
	bool ChangeDataToDM(int nPort);
	int  GetPortMaskValue(WORD wPortMaskValue);

	int SPCWrite();
	UINT SPCWriteProc();

	
	//A_KEY를 읽을수 있도록 Lock을 풀어준다 by LeeKH 2002.4.18
	BOOL  EnableReadAKey();

	//2002.5.9  sandman -- Data Mode에서 바로 115200 Baudrate으로 변경하는 함수 추가 
	WORD  Change_DM_115K();

    //Refurbish할경우 efs를 Packet Command로 Clear한다 by LeeKH 2002.7.27

	// Generated message map functions
protected:
	//{{AFX_MSG(CPort)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PORT_H__BE63E0A1_DA98_4665_9C60_DBC802863DDD__INCLUDED_)
