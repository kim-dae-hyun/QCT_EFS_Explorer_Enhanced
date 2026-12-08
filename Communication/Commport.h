#ifndef _COMMPORT_H_
#define _COMMPORT_H_

#include "Comdef.h"

#define COMM_REGISTRY_KEY   "LGIC Product Support Tool"
#define COMM_PORT_SECTION   "CommPort Settings"

// define communication event message

// define ASCII
#define ASCII_DLE		0x10
#define ASCII_ETX		0x03
#define ASCII_CAN		0x18
#define ASCII_EOT		0x04

#define ASCII_BEL       0x07
#define ASCII_BS        0x08
#define ASCII_TAB       0x09
#define ASCII_LF		0x0A
#define ASCII_CR		0x0D
#define ASCII_XON		0x11
#define ASCII_XOFF		0x13
#define ASCII_ESC       0x1B

/////////////////////////////////////////////////////////////////////////////
// RX QUEUE SIZE
#define RXQUEUESIZE	    4096	// Receive Queue Size
#define TXQUEUESIZE	    4096	// Transmit Queue Size
//EV_BREAK|EV_CTS|EV_CTS||EV_TXEMPTY
//#define COMM_MASK	    EV_RXFLAG|EV_TXEMPTY
#define COMM_MASK (EV_BREAK | EV_CTS | EV_DSR | EV_ERR | EV_RING |EV_RLSD | EV_RXCHAR | EV_RXFLAG | EV_TXEMPTY)
/////////////////////////////////////////////////////////////////////////////
// Flow control flags
#define FC_DTRDSR       0x01
#define FC_RTSCTS       0x02
#define FC_XONXOFF      0x04

/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
#define MAX_BAUDRATE_TBL    15
#define MAX_PARITY_TBL      5
#define MAX_STOPBITS_TBL    3
#define MAX_DATABITS_TBL    5

/////////////////////////////////////////////////////////////////////////////
// default setting for comm port
#define DEFAULT_BAUDRATE    CBR_38400
#define DEFAULT_DATABITS    8
#define DEFAULT_PARITY      NOPARITY
#define DEFAULT_PORT        1
#define DEFAULT_RTSCTS      TRUE
#define DEFAULT_STOPBITS    ONESTOPBIT
#define DEFAULT_XONXOFF     TRUE
#define DEFAULT_DTRDSR      TRUE

enum {
	ITEM_BAUDRATE,
	ITEM_DATABITS,
	ITEM_PARITY,
	ITEM_PORT,
	ITEM_RTSCTS,
	ITEM_STOPBITS,
	ITEM_XONXOFF,
	ITEM_DTRDSR
};


typedef enum {
	PORT_NO_ERROR, PORT_OPEN_ERROR, PORT_HANSHAKE_LINE_IN_USE
} COMM_ERROR;

class CCommPort : public CObject
{
//protected: // create from serialization only
public:
	CCommPort();

// Attributes
private:
	void		SetOpenFlag(BOOL fPortOpen) { m_fOpen = fPortOpen; }
	void		SetPortHandle(HANDLE hCommPort) { m_hCommPort = hCommPort; }
	void		SetReadOSEvent(HANDLE hReadOSEvent) { m_osRead.hEvent = hReadOSEvent; }
	void		SetPortID(COMM_PORT portID) { m_portID = portID; }
	HANDLE		GetReadOSEvent() { return m_osRead.hEvent; }
	OVERLAPPED	GetReadOS() { return m_osRead; }
	HANDLE		GetWriteOSEvent() { return m_osWrite.hEvent; }
	void		SetWriteOSEvent(HANDLE hWriteOSEvent) { m_osWrite.hEvent = hWriteOSEvent; }
	OVERLAPPED	GetWriteOS() { return m_osWrite; }
	COMM_ERROR  GetError() { return m_error; }
	void        SetError(COMM_ERROR error) { m_error = error; }
	// Comm port setting
protected:
	HANDLE		m_hCommPort;
	COMM_PORT	m_portID;
	BOOL		m_fOpen;
	DCB			m_dcb;
	OVERLAPPED	m_osWrite, m_osRead;
    COMM_ERROR  m_error;
	// windsor add for stream mode
	HANDLE m_hTreadWatchComm;
	DWORD       m_dwBaudRate;
	BYTE	    m_bDataBits;
	BYTE	    m_bParity;
	COMM_PORT   m_port;
	BOOL	    m_fRTSCTS;
	BYTE		m_bStopBits;
	BOOL    	m_fXONXOFF;
	BOOL	    m_fDTRDSR;


public:
	DWORD       GetBaudRate() { return m_dwBaudRate; }
	void        SetBaudRate(DWORD dwBaudRate) { m_dwBaudRate = dwBaudRate; }
	BYTE        GetDataBits() { return m_bDataBits; }
	void        SetDataBits(BYTE bDataBits) { m_bDataBits = bDataBits; }
	BYTE        GetParity() { return m_bParity; }
	void        SetParity(BYTE bParity) { m_bParity = bParity; }
	COMM_PORT   GetPort() { return m_port; }
	void        SetPort(COMM_PORT port) { m_port = port; }
	BOOL        GetRTSCTS() { return m_fRTSCTS; }
	void        SetRTSCTS(BOOL fRTSCTS) { m_fRTSCTS = fRTSCTS; }
	BYTE        GetStopBits() { return m_bStopBits; }
	void        SetStopBits(BYTE bStopBits) { m_bStopBits = bStopBits; }
	BOOL        GetXONXOFF() { return m_fXONXOFF; }
	void        SetXONXOFF(BOOL fXONXOFF) { m_fXONXOFF = fXONXOFF; }
	BOOL        GetDTRDSR() { return m_fDTRDSR; }
	void        SetDTRDSR(BOOL fDTRDSR) { m_fDTRDSR = fDTRDSR; }
	int         GetBaudRateIndex(DWORD dwBaudRate);
	int         GetParityIndex(BYTE bParity);
	int         GetStopBitsIndex(BYTE bStopBits);
	int         GetDataBitsIndex(BYTE bDataBits);
    COMM_PORT	GetPortID() { return m_portID; }
	BOOL		GetOpenFlag() {	if(!m_fOpen) SetError(PORT_OPEN_ERROR); return m_fOpen;}
	HANDLE		GetPortHandle() { return m_hCommPort; }
	int			Read(LPTSTR lpszBlock, int nMaxLength, int _nWaitTime);
	int			Write(LPCTSTR lpszBlock, int nMaxLength, int _nWaitTime);
	DWORD       Write(LPCTSTR lpszBlock, int _nWaitTime);
	DWORD		Write(BYTE bByte, int _nWaitTime);
	void		Clear();
	BOOL		Open();
	void		Close();
	BOOL		SetDCB(	DWORD BaudRate = CBR_38400,	// current baud rate 
						BYTE ByteSize = 8,			// number of bits/byte, 4-8 
						BYTE Parity = NOPARITY,		// 0-4=no,odd,even,mark,space 
						BYTE StopBits = 0,			// 0,1,2 = 1, 1.5, 2 
						int nFlag = FC_RTSCTS);		// Flow control flag
	BOOL        IsOpen();
	void        DispError();
	void        ReadProfile();
	void        WriteProfile();
	COMM_ERROR  DTR(BOOL fSetting);

	virtual ~CCommPort();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CCommPort)
	//}}AFX_VIRTUAL

// Implementation

};

#endif