#include "stdafx.h"
#include "CommPort.h"

//#include "../enumserial.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

IMPLEMENT_DYNCREATE(CCommPort, CObject)

#define MAX_BAUDRATE_TBL    15
#define MAX_PARITY_TBL      5
#define MAX_STOPBITS_TBL    3
#define MAX_DATABITS_TBL    5

/////////////////////////////////////////////////////////////////////////////
// 
char *pstrCommPortName[] = { 
    "COM1", "COM2", "COM3", "COM4", "COM5", "COM6", "COM7", "COM8",
	"COM9","COM10","COM11","COM12","COM13","COM14","COM15","COM16"
};

DWORD dwBaudRateTable[] = {
    CBR_110, CBR_300, CBR_600, CBR_1200, CBR_2400, CBR_4800, CBR_9600, CBR_14400, 
    CBR_19200, CBR_38400, CBR_56000, CBR_57600, CBR_115200, CBR_128000, CBR_256000
};

BYTE bParityTable[] = {
    NOPARITY, ODDPARITY, EVENPARITY, MARKPARITY, SPACEPARITY
};

BYTE bStopBitsTable[] = {
    ONESTOPBIT, ONE5STOPBITS, TWOSTOPBITS
};

BYTE bDataBitsTable[] = {
    4, 5, 6, 7, 8
};


static const char* strError[] = {
    "", "Can not open the serial communication port"
};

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

static const char *strPortItem[] = {
    "BaudRate",
	"DataBits",
	"Parity",
	"Port",
	"RTSCTS",
	"StopBits",
	"XONXOFF",
	"DTRDSR"
};

/////////////////////////////////////////////////////////////////////////////
// default setting for comm port
#define DEFAULT_BAUDRATE    CBR_38400
#define DEFAULT_DATABITS    8
#define DEFAULT_PARITY      NOPARITY
#define DEFAULT_PORT        COM2
#define DEFAULT_RTSCTS      TRUE
#define DEFAULT_STOPBITS    ONESTOPBIT
#define DEFAULT_XONXOFF     TRUE
#define DEFAULT_DTRDSR      TRUE

/////////////////////////////////////////////////////////////////////////////
// Table convertor 
int CPortSetting::GetBaudRateIndex(DWORD dwBaudRate)
{
    for(int i=0; i < MAX_BAUDRATE_TBL; i++)
        if(dwBaudRate == dwBaudRateTable[i])
            return i;
    return -1;
}

int CPortSetting::GetParityIndex(BYTE bParity)
{
    for(int i=0; i < MAX_PARITY_TBL; i++)
        if(bParity == bParityTable[i])
            return i;
    return -1;
}

int CPortSetting::GetStopBitsIndex(BYTE bStopBits)
{
    for(int i=0; i < MAX_STOPBITS_TBL; i++)
        if(bStopBits == bStopBitsTable[i])
            return i;
    return -1;
}

int CPortSetting::GetDataBitsIndex(BYTE bDataBits)
{
    for(int i=0; i < MAX_DATABITS_TBL; i++)
        if(bDataBits == bDataBitsTable[i])
            return i;
    return -1;
}

/////////////////////////////////////////////////////////////////////////////
// CCommPort Constructor/Destructor
	
CCommPort::CCommPort()
{
	// prevent for getting comm port handle before port open
	SetOpenFlag(FALSE);

	// default setting for comm port
    m_portSetting.SetBaudRate(DEFAULT_BAUDRATE); 
	m_portSetting.SetDataBits(DEFAULT_DATABITS);
	m_portSetting.SetParity(DEFAULT_PARITY);
	m_portSetting.SetPort(DEFAULT_PORT);
	m_portSetting.SetRTSCTS(DEFAULT_RTSCTS);
	m_portSetting.SetStopBits(DEFAULT_STOPBITS);
	m_portSetting.SetXONXOFF(DEFAULT_XONXOFF);
	m_portSetting.SetDTRDSR(DEFAULT_DTRDSR);
}

CCommPort::~CCommPort()
{
}

/////////////////////////////////////////////////////////////////////////////
// Operation


/////////////////////////////////////////////////////////////////////////////
// CCommPort implementation

/////////////////////////////////////////////////////////////////////////////
// if return 0, some error occur.
DWORD CCommPort::Read(LPTSTR lpszBlock, int nMaxLength)
{

	// Read comm port by overlapped I/O
	BOOL fReadStat;
	COMSTAT ComStat;
	DWORD dwErrorFlags, dwError, dwLength;


	TRACE("COM Port READ\n");

	ClearCommError(GetPortHandle(), &dwErrorFlags, &ComStat);
	if(dwErrorFlags > 0) {
		TRACE("Comm port read error\n");
		return (DWORD)0;
	}
	//dwLength = min((DWORD)nMaxLength, ComStat.cbInQue);
	dwLength =  ComStat.cbInQue;
	if(dwLength > 0) {
		fReadStat = ReadFile(GetPortHandle(), lpszBlock, dwLength, &dwLength, &GetReadOS());

		if(!fReadStat) {
			if(GetLastError() == ERROR_IO_PENDING) {

				TRACE("IO Pending...\n");


				while(!GetOverlappedResult(GetPortHandle(), &GetReadOS(), &dwLength, TRUE))
				{
					dwError = GetLastError();
					if(dwError == ERROR_IO_INCOMPLETE)
					{ // normal result if not finished
						TRACE("ERROR_IO_INCOMPLETE\n");
						ClearCommError(	GetPortHandle(),&dwErrorFlags,&ComStat);
						//continue;
						break;
					}
				}
			}
			else{
				dwLength=0;
				ClearCommError(	GetPortHandle(),&dwErrorFlags,&ComStat);
			}
		}
	}
/*					else
					{
						// an error occurred, try to recover
						TRACE("<CE-%u>\n", dwError);

						ClearCommError(GetPortHandle(), &dwErrorFlags, &ComStat);
						if(dwErrorFlags > 0)
						{
							TRACE("<CE-%u>\n", dwErrorFlags);
						}
						break;
					}
				}

			}
			else
			{ // some other error occured
				dwLength = 0;
				ClearCommError(GetPortHandle(), &dwErrorFlags, &ComStat);
				if(dwErrorFlags > 0)
				{
					TRACE("<CE-%u>\n", dwErrorFlags);
				}
			}
		}
		TRACE("READ success");
	}
	else
		TRACE("0 bytes in cbInQue\n");
*/
	TRACE("(%d) read\n", dwLength);
	return dwLength;
}

DWORD CCommPort::Write(BYTE bByte)
{
	BOOL fWriteStat;
	COMSTAT ComStat;
	DWORD dwBytesWritten,dwError, dwErrorFlags;

	fWriteStat = WriteFile(GetPortHandle(), (LPTSTR)&bByte, 1, &dwBytesWritten, &GetWriteOS());

	if(!fWriteStat)
	{
		if(GetLastError() == ERROR_IO_PENDING) 
		{
			while(!GetOverlappedResult(GetPortHandle(), &GetWriteOS(), &dwBytesWritten, FALSE))
			{
				dwError=GetLastError();
				if(dwError !=ERROR_IO_INCOMPLETE)
				{
					ClearCommError(GetPortHandle(), &dwErrorFlags, &ComStat);
					break;
				}
			}
		}
		else {

			dwBytesWritten=0;
			ClearCommError(GetPortHandle(), &dwErrorFlags, &ComStat);

			}
	}
/*
			DWORD dwRes = WaitForSingleObject(GetWriteOS().hEvent, INFINITE);

			switch(dwRes)
			{
			// OVERLAPPED structure's event has been signaled. 
			case WAIT_OBJECT_0:
				if (!GetOverlappedResult(GetPortHandle(), &GetWriteOS(), &dwBytesWritten, FALSE))
					break;
                else
				{
					// Write operation completed successfully.
					ClearCommError(GetPortHandle(), &dwErrorFlags, &ComStat);
					dwBytesWritten = 0;
					break;
				}
            
               default:
            // An error has occurred in WaitForSingleObject.
            // This usually indicates a problem with the
            // OVERLAPPED structure's event handle.
				dwBytesWritten = 0;
				ClearCommError(GetPortHandle(), &dwErrorFlags, &ComStat);
               break;
			}
*/
// windsor delete : KMS
/*
			while(!GetOverlappedResult(GetPortHandle(), &GetWriteOS(), &dwBytesWritten, TRUE))
			{
				dwError = GetLastError();
				if(dwError == ERROR_IO_INCOMPLETE)
				{ // normal result if not finished
					continue;
				}
				else
				{
					// an error occurred, try to recover
					TRACE("<CE-%u>\n", dwError);

					ClearCommError(GetPortHandle(), &dwErrorFlags, &ComStat);
					if(dwErrorFlags > 0)
					{
						TRACE("<CE-%u>\n", dwErrorFlags);
					}
					break;
				}
			}
*/
/*
		}
		else
		{ // some other error occured
			dwBytesWritten = 0;
			ClearCommError(GetPortHandle(), &dwErrorFlags, &ComStat);
			if(dwErrorFlags > 0)
			{
				TRACE("<CE-%u>\n", dwErrorFlags);
			}
		}
	}
*/
	return dwBytesWritten;
}

DWORD CCommPort::Write(LPCTSTR lpszBlock, int nMaxLength)
{
/*
	BOOL fWriteStat;
	COMSTAT ComStat;
	DWORD dwBytesWritten, dwError, dwErrorFlags;

	fWriteStat = WriteFile(GetPortHandle(), lpszBlock, nMaxLength, &dwBytesWritten, &GetWriteOS());

	if(!fWriteStat)
	{
		if(GetLastError() == ERROR_IO_PENDING) 
		{

			while(!GetOverlappedResult(GetPortHandle(), &GetWriteOS(), &dwBytesWritten, TRUE))
			{
				dwError = GetLastError();
				if(dwError == ERROR_IO_INCOMPLETE)
				{ // normal result if not finished
					continue;
				}
				else
				{
					// an error occurred, try to recover
					TRACE("<CE-%u>\n", dwError);

					ClearCommError(GetPortHandle(), &dwErrorFlags, &ComStat);
					if(dwErrorFlags > 0)
					{
						TRACE("<CE-%u>\n", dwErrorFlags);
					}
					break;
				}
			}
		}
		else
		{ // some other error occured
			dwBytesWritten = 0;
			ClearCommError(GetPortHandle(), &dwErrorFlags, &ComStat);
			if(dwErrorFlags > 0)
			{
				TRACE("<CE-%u>\n", dwErrorFlags);
			}
		}
	}
*/	
	BOOL fWriteStat;
	COMSTAT ComStat;
	DWORD dwBytesWritten,dwError, dwErrorFlags;

	fWriteStat = WriteFile(GetPortHandle(), lpszBlock, nMaxLength, &dwBytesWritten, &GetWriteOS());

	if(!fWriteStat)
	{
		if(GetLastError() == ERROR_IO_PENDING) 
		{
			while(!GetOverlappedResult(GetPortHandle(), &GetWriteOS(), &dwBytesWritten, FALSE))
			{
				dwError=GetLastError();
				if(dwError !=ERROR_IO_INCOMPLETE)
				{
					ClearCommError(GetPortHandle(), &dwErrorFlags, &ComStat);
					break;
				}
			}
		}
		else {

			dwBytesWritten=0;
			ClearCommError(GetPortHandle(), &dwErrorFlags, &ComStat);

			}
	}
	return dwBytesWritten;
	
}

DWORD CCommPort::Write(LPCTSTR lpszBlock)
{
	BOOL fWriteStat;
	COMSTAT ComStat;
	DWORD dwBytesWritten, dwError, dwErrorFlags;
    int nMaxLength = _tcslen(lpszBlock);

    fWriteStat = WriteFile(GetPortHandle(), lpszBlock, nMaxLength, &dwBytesWritten, &GetWriteOS());
	
	if(!fWriteStat)
	{
		if(GetLastError() == ERROR_IO_PENDING) 
		{

			while(!GetOverlappedResult(GetPortHandle(), &GetWriteOS(), &dwBytesWritten, TRUE))
			{
				dwError = GetLastError();
				if(dwError == ERROR_IO_INCOMPLETE)
				{ // normal result if not finished
					continue;
				}
				else
				{
					// an error occurred, try to recover
					TRACE("<CE-%u>\n", dwError);

					ClearCommError(GetPortHandle(), &dwErrorFlags, &ComStat);
					if(dwErrorFlags > 0)
					{
						TRACE("<CE-%u>\n", dwErrorFlags);
					}
					break;
				}
			}
		}
		else
		{ // some other error occured
			dwBytesWritten = 0;
			ClearCommError(GetPortHandle(), &dwErrorFlags, &ComStat);
			if(dwErrorFlags > 0)
			{
				TRACE("<CE-%u>\n", dwErrorFlags);
			}
		}
	}
	return dwBytesWritten;
}

void CCommPort::Clear()
{
	PurgeComm(GetPortHandle(), PURGE_TXABORT | PURGE_RXABORT 
						| PURGE_TXCLEAR | PURGE_RXCLEAR);
}

BOOL CCommPort::SetDCB(DWORD dwBaudRate,			// current baud rate 
						BYTE bByteSize,				// number of bits/byte, 4-8 
						BYTE bParity,				// 0-4=no,odd,even,mark,space 
						BYTE bStopBits,				// 0,1,2 = 1, 1.5, 2 
						int nFlag)	                // Flow control flag
{
	m_dcb.DCBlength = sizeof(DCB);
	GetCommState(GetPortHandle(), &m_dcb);

   m_dcb.EvtChar = 0x7E; // End of Packet for Async Protocol
   m_dcb.BaudRate = dwBaudRate;//전송속도
   m_dcb.ByteSize = bByteSize ;//데이타비트
   m_dcb.Parity = bParity;//패리티 체크
   m_dcb.StopBits = bStopBits;//스톱비튼

   m_dcb.fOutxDsrFlow =0 ;//Dsr Flow
   m_dcb.fDtrControl = DTR_CONTROL_ENABLE ;//Dtr Control
   m_dcb.fOutxCtsFlow = 0 ;//Cts Flow
   m_dcb.fRtsControl = RTS_CONTROL_ENABLE ; //Ctr Control
   m_dcb.fInX = m_dcb.fOutX = 0 ; //XON/XOFF 관한것
   m_dcb.XonChar = ASCII_XON ;
   m_dcb.XoffChar = ASCII_XOFF ;
   m_dcb.XonLim = 0 ;
   m_dcb.XoffLim = 0 ;
   m_dcb.fBinary = TRUE ;
   m_dcb.fParity = TRUE ;
  
	TRACE("Setup DCB\n");

	return SetCommState(GetPortHandle(), &m_dcb);
}

BOOL CCommPort::Open()
{   
/*	//////////////////////////////////
	CString DeviceName,temp,nCom;
    char AvailableComport[255];char imsi[80];
	BOOL bPortAlive=FALSE;
	*//////////////////////////////////
	if(GetOpenFlag())
		return FALSE;

    ///////////////////////////////////
    //  Read port setting value
    COMM_PORT portID    = GetPortSetting().GetPort();
	DWORD dwBaudRate    = GetPortSetting().GetBaudRate();
	BYTE bByteSize      = GetPortSetting().GetDataBits();   // number of bits/byte, 4-8 
	BYTE bParity        = GetPortSetting().GetParity();	    // 0-4=no,odd,even,mark,space 
	BYTE bStopBits      = GetPortSetting().GetStopBits();   // 0,1,2 = 1, 1.5, 2 

    int nFlag;
    nFlag = GetPortSetting().GetRTSCTS() ? FC_RTSCTS : 0;  
    nFlag |= GetPortSetting().GetDTRDSR() ? FC_DTRDSR : 0; 
    nFlag |= GetPortSetting().GetXONXOFF() ? FC_XONXOFF : 0;
   //////////////////////////////////////////////////
 /*   CArray<SSerInfo,SSerInfo&> asi;
 	EnumSerialPorts(asi,FALSE);
 
	for (int ii=0; ii<asi.GetSize(); ii++) {
		DeviceName.Format("%s",asi[ii].strFriendlyName);
//		m_Comport.AddString(DeviceName);
		
        DeviceName.GetAt(DeviceName.GetLength()-5);//C
		DeviceName.GetAt(DeviceName.GetLength()-4);//O
		temp=DeviceName.GetAt(DeviceName.GetLength()-3);//M
		if((temp>='0')&& (temp <='9'))
			nCom=temp;
		temp=DeviceName.GetAt(DeviceName.GetLength()-2);//1~9
		 nCom+=temp;
		 strcpy(imsi,nCom);
	
		 AvailableComport[ii]=atoi(imsi)-1;

		 nCom.Empty();
		DeviceName.GetAt(DeviceName.GetLength()-1);//)
	}

	for(ii=0; ii<asi.GetSize(); ii++) {
     if(portID==AvailableComport[ii])
		 bPortAlive=TRUE;
		//m_Comport.SetCurSel(ii);
	}
    
	if(!bPortAlive)
	{
      portID=COM1;
	  AfxGetApp()->WriteProfileInt("JoyPhone","COM PORT",COM1);

	}
*/
//	if(ii==(asi.GetSize()-1)&&portID
	
	///////////////////////////////////
	//	Open Comm Port
	CString strPort;
	if(portID < 9)
		strPort.Format(_T("COM%d"),portID+1);
	else
		strPort.Format(_T("\\\\.\\COM%d"),portID+1);

	//HANDLE hCommPort = CreateFile(GetPortName(portID),
	HANDLE hCommPort = CreateFile(strPort,
						GENERIC_READ | GENERIC_WRITE,
						0,	// Exclusive access
						NULL, // no security attrs
						OPEN_EXISTING,
						 FILE_ATTRIBUTE_NORMAL|FILE_FLAG_OVERLAPPED,
						NULL);
	if(hCommPort == INVALID_HANDLE_VALUE)//(HANDLE)-1)
    {
        SetError(PORT_OPEN_ERROR);
		return FALSE;
    }

	SetPortHandle(hCommPort);
	SetOpenFlag(TRUE);
	
	//////////////////////////////////////////
  // Rx event가 발생할때마다 수신하기 위한것.= windsor
	// for stream mode
//	 SetCommMask(GetPortHandle(), COMM_MASK);

	// serial port장치의 Input Queue, Output Queue크기 설정.
	SetupComm(GetPortHandle(), RXQUEUESIZE, TXQUEUESIZE);

	//////////////////////////////////////////
	// set up for overlapped non-blocking I/O
	COMMTIMEOUTS CommTimeOuts;
    CommTimeOuts.ReadIntervalTimeout = MAXDWORD;
    CommTimeOuts.ReadTotalTimeoutMultiplier = 0; 
    CommTimeOuts.ReadTotalTimeoutConstant = 0; 
	CommTimeOuts.WriteTotalTimeoutMultiplier = 0; 
    CommTimeOuts.WriteTotalTimeoutConstant = 20000; 
	SetCommTimeouts(GetPortHandle(), &CommTimeOuts);

	//////////////////////////////////////////////
	// set up connection
	if(SetDCB(dwBaudRate, bByteSize, bParity, bStopBits, nFlag)) {

		DTR(TRUE);
	}
	else {
		SetOpenFlag(FALSE);
		CloseHandle(GetPortHandle());
		return FALSE;
	}

	///////////////////////////////////////////
/*	
	// initialize  variables of the overlapped structure 
	m_osRead.Offset=0;
	m_osRead.OffsetHigh =0; // add windsor
	// Create Read Events
	HANDLE hReadOSEvent = CreateEvent(NULL,	// no security
									TRUE,	// manual reset
									FALSE,	// initial event is reset
									NULL);	// no name
	// initialize  variables of the overlapped structure 
	m_osWrite.Offset = 0;
	m_osWrite.OffsetHigh=0;// add windsor
	// Create Write Events
	HANDLE hWriteOSEvent = CreateEvent(NULL,// no security
									TRUE,	// manual reset
									FALSE,	// initial event is reset
									NULL);	// no name
	SetReadOSEvent(hReadOSEvent);
	SetWriteOSEvent(hWriteOSEvent);

	if(!hReadOSEvent)
	{
		MessageBox(NULL,"Fail to create Read Event","Communication Error",MB_ICONSTOP|MB_OK);
		return FALSE;
	}
	if(!hWriteOSEvent)
	{
		MessageBox(NULL,"Fail to create Write Event","Communication Error",MB_ICONSTOP|MB_OK);
		return FALSE;
	}
	//GetReadOS().Offset = GetWriteOS().Offset = 0;
	// windsor delete
	//m_osRead.Offset = m_osWrite.Offset = 0;
*/	
	// Clear comm buffer	
	PurgeComm(GetPortHandle(), PURGE_TXABORT | PURGE_RXABORT 
						| PURGE_TXCLEAR | PURGE_RXCLEAR);

	TRACE("Open Comm Port\n");


	return TRUE;
}

void CCommPort::Close()
{
	if(GetOpenFlag() == FALSE)
		return;
//    SetBaudRate(DEFAULT_BAUDRATE);    
	SetOpenFlag(FALSE); // monitor thread killed by exiting the proc
	SetCommMask(GetPortHandle(), 0);

	// drop DTR
	// Drop DTR
	//sandman_test
	EscapeCommFunction(GetPortHandle(), (FALSE) ? SETDTR : CLRDTR);
	//DTR(FALSE);
	// flush buffer
	PurgeComm(GetPortHandle(), PURGE_TXABORT | PURGE_RXABORT 
						| PURGE_TXCLEAR | PURGE_RXCLEAR);


	CloseHandle(GetPortHandle());
	CloseHandle(GetReadOSEvent());
	CloseHandle(GetWriteOSEvent());
	TRACE("Close Comm Port\n");
}

BOOL CCommPort::IsOpen()
{
    return GetOpenFlag();
}

COMM_ERROR CCommPort::DTR(BOOL fSetting)
{
	if(m_dcb.fDtrControl == DTR_CONTROL_HANDSHAKE)
        return PORT_HANSHAKE_LINE_IN_USE;
    EscapeCommFunction(GetPortHandle(), (fSetting) ? SETDTR : CLRDTR);
    return PORT_NO_ERROR;
}

void CCommPort::DispError()
{
    COMM_ERROR error;

    error = GetError();
    if(error == PORT_NO_ERROR)
        return;
	CString StrTemp(strError[error]);

    AfxMessageBox(StrTemp);
}

void CCommPort::ReadProfile()
{
    int  nBaudRate, nDataBits, nParity, nPort, nStopBits;
    BOOL fRTSCTS, fXONXOFF, fDTRDSR;

    CWinApp* pApp = AfxGetApp();
	CString StrTemp;

	StrTemp.SetString(strPortItem[ITEM_BAUDRATE]);
	nBaudRate = pApp->GetProfileInt(COMM_PORT_SECTION, StrTemp,
                                      GetPortSetting().GetBaudRateIndex(DEFAULT_BAUDRATE));

	StrTemp.SetString(strPortItem[ITEM_DATABITS]);
	nDataBits = pApp->GetProfileInt(COMM_PORT_SECTION, StrTemp,
                                      GetPortSetting().GetDataBitsIndex(DEFAULT_DATABITS));
	StrTemp.SetString(strPortItem[ITEM_PARITY]);
	nParity   = pApp->GetProfileInt(COMM_PORT_SECTION, StrTemp,
                                      GetPortSetting().GetParityIndex(DEFAULT_PARITY));
	StrTemp.SetString(strPortItem[DEFAULT_PORT]);
	nPort     = pApp->GetProfileInt(COMM_PORT_SECTION, StrTemp, DEFAULT_PORT);
	StrTemp.SetString(strPortItem[DEFAULT_RTSCTS]);
	fRTSCTS   = pApp->GetProfileInt(COMM_PORT_SECTION, StrTemp, DEFAULT_RTSCTS);
	StrTemp.SetString(strPortItem[ITEM_STOPBITS]);
	nStopBits = pApp->GetProfileInt(COMM_PORT_SECTION, StrTemp,
                                      GetPortSetting().GetStopBitsIndex(DEFAULT_STOPBITS));
	StrTemp.SetString(strPortItem[ITEM_XONXOFF]);
	fXONXOFF  = pApp->GetProfileInt(COMM_PORT_SECTION, StrTemp, DEFAULT_XONXOFF);
	StrTemp.SetString(strPortItem[ITEM_DTRDSR]);
	fDTRDSR   = pApp->GetProfileInt(COMM_PORT_SECTION, StrTemp, DEFAULT_DTRDSR);

    SetBaudRate(dwBaudRateTable[nBaudRate]);
	SetDataBits(bDataBitsTable[nDataBits]);
	SetParity(bParityTable[nParity]);
	SetPort((COMM_PORT)nPort);
	SetRTSCTS(fRTSCTS);
	SetStopBits(bStopBitsTable[nStopBits]);
	SetXONXOFF(fXONXOFF);
	SetDTRDSR(fDTRDSR);
}

void CCommPort::WriteProfile()
{
    int  nBaudRate, nDataBits, nParity, nPort, nStopBits;
    BOOL fRTSCTS, fXONXOFF, fDTRDSR;
    CWinApp* pApp = AfxGetApp();
    
    nBaudRate = GetBaudRateIndex(GetBaudRate());
    nDataBits = GetDataBitsIndex(GetDataBits());
    nParity   = GetParityIndex(GetParity());
    nPort     = GetPort();
    nStopBits = GetStopBitsIndex(GetStopBits());
    fRTSCTS   = GetRTSCTS();
    fXONXOFF  = GetXONXOFF();
    fDTRDSR   = GetDTRDSR();

	pApp->WriteProfileInt(COMM_PORT_SECTION, strPortItem[ITEM_BAUDRATE], nBaudRate);
	pApp->WriteProfileInt(COMM_PORT_SECTION, strPortItem[ITEM_DATABITS], nDataBits);
	pApp->WriteProfileInt(COMM_PORT_SECTION, strPortItem[ITEM_PARITY], nParity);
	pApp->WriteProfileInt(COMM_PORT_SECTION, strPortItem[ITEM_PORT], nPort);
	pApp->WriteProfileInt(COMM_PORT_SECTION, strPortItem[ITEM_RTSCTS], fRTSCTS);
	pApp->WriteProfileInt(COMM_PORT_SECTION, strPortItem[ITEM_STOPBITS], nStopBits);
	pApp->WriteProfileInt(COMM_PORT_SECTION, strPortItem[ITEM_XONXOFF], fXONXOFF);
	pApp->WriteProfileInt(COMM_PORT_SECTION, strPortItem[ITEM_DTRDSR], fDTRDSR);
}

/////////////////////////////////////////////////////////////////////////////
// CCommPort diagnostics

#ifdef _DEBUG
void CCommPort::AssertValid() const
{
	CObject::AssertValid();
}

void CCommPort::Dump(CDumpContext& dc) const
{
	CObject::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
