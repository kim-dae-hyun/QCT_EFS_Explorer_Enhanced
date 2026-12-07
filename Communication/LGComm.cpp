/*===========================================================================

                           EDIT HISTORY FOR FILE
when       who     what, where, why
--------   ---     -------------------------------------------------------------
2002.5.22  LeeKH   Error login을 위한 내용 추가 

2002.05.24 sandman Que의 맨 앞부분을 제거하면 자동으로 한칸씩 이동되므로 
					   한칸씩 앞으로 보내는 부분 삭제...
2002.05.27 sandman MakeErrorLoginFile함수에서 Port Number를 인자로 받도록 수정하고
				   Error login 파일이름을 Port별로 다르게 하도록 수정
2002.05.30 sandman AddPacketQue함수의 RemoveAt때문에 Download 속도가 현저히 떨어지는
				   현상 때문에 수정 
===============================================================================*/


// LGComm.cpp : Defines the initialization routines for the DLL.
//

#include "stdafx.h"
//#include <afxdllx.h>	//2002.5.22 blocked By Joe

#include "LGComm.h"

extern CCriticalSection g_cs;

CEvent gLgCommTxRxEvent(TRUE, FALSE);

CCriticalSection g_lgcomm_cs;

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

//요것 바꾸면 Error longin data갯수 변경 가능하다 by LeeKH 2002.5.22
#define     MAX_QUE       20 

//Error login파일을 저장하려면 DLL Path가 필요하다 by LeeKH 2002.5.23
//extern  char DLL_Location[200]; 

// LGComm.cpp : implementation file
//
CLGComm::CLGComm()
{
	CCommPort();

	packet_string = (char*)calloc(4096,sizeof(char));
}

CLGComm::~CLGComm()
{
	if (IsOpen()) 
	{
		CommClose();
		Close();
	}

	free(packet_string);
}

/////////////////////////////////////////////////////////////////////////////
// CLGComm
int CLGComm::GetPacket( diag_req_pkt_type*	_pReq, 
					    diag_rsp_pkt_type*	_pRsp,
						int					_nReqSize, 
						int					_nWaitTime, 
						BOOL				_fDownload)
{
	if (!IsOpen())
	{
		TRACE("LGComm: com port Not opened\n:line 206");
		return -1;
	}
	
	SendData((diag_req_type *)_pReq, _nReqSize, _fDownload);
	
	return AsyncTxRx((diag_req_type *)_pReq, (diag_rsp_type *)_pRsp, _nWaitTime, _fDownload);
	
}


BOOL CLGComm::CommOpen(COMM_PORT comPort, int _nBaudRate)
{
	if (IsOpen())
		return TRUE;
	
	ReadProfile();
	SetPort(comPort);
	SetDCB();
	SetBaudRate(_nBaudRate);
	
	
	if (!Open())
	{
		return FALSE;
	}
	
	if (!SetCommMask(GetPortHandle(), COMM_MASK))
	{
		//AfxMessageBox("통신 포트 설정에 문제가 있습니다.");
//		AfxMessageBox(STR_MSG_COMSETTING);
		AfxMessageBox("Error on Port Setting");
		return FALSE;
	}
	
	m_nBufLen = m_nCurPos = 0;
	return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
// CLGComm message handlers
BOOL CLGComm::SetComPort(COMM_PORT port)
{
	if (IsOpen())
	{
		WriteProfile();
		Close();
	}
	
	SetPort(port);
	SetDCB();
	
	if (!Open())
	{
		//AfxMessageBox("통신 포트에 문제가 있습니다.");		
		//AfxMessageBox(port);	
		return FALSE;
	}
	
	if (!SetCommMask(GetPortHandle(), COMM_MASK))
	{
		//AfxMessageBox("통신 포트 설정에 문제가 있습니다.");
//		AfxMessageBox(STR_MSG_COMSETTING);
		AfxMessageBox("Error on Port Setting");
		return FALSE;
	}
	
	return TRUE;
}

BOOL CLGComm::SetComBaudRate(DWORD _dwBaudRate)
{
	SetBaudRate(_dwBaudRate);
	m_dcb.BaudRate = _dwBaudRate;

	BOOL fRet = SetCommState(GetPortHandle(), &m_dcb);

	return fRet;
	
}

BOOL CLGComm::SetupBCD()
{
	return SetCommState(GetPortHandle(), &m_dcb);
}

BOOL CLGComm::SetComBufSize(int _nInSize, int _nOutSize)
{
	return SetupComm(GetPortHandle(), _nInSize, _nOutSize);
}

void CLGComm::CommClose()
{
	if (IsOpen())
	{
//		WriteProfile();
		Close();
	}
}
#define         DLOAD_ACK_F     2        /* Ack command */
//////////////////////////////////////////////////
// Error login을 위해 함수 변경 by LeeKH 2002.5.22
int CLGComm::AsyncTxRx(diag_req_type* _pReq, diag_rsp_type* _pRsp, int _nWait, BOOL _fDownload)
{
	int			nLength = 0;
	BOOL		fCRCState;
	BYTE		abIn[MAX_BUF_SIZE + 1];
	int			k = 0;
	BOOL		flag = FALSE;
	char		code;
	double		duration;
	clock_t		finish;
	clock_t		start = clock();
	BOOL		state = FALSE;
	BOOL		fGetState = FALSE;
	
	//g_cs.Lock();
	gLgCommTxRxEvent.Lock();
	do  
	{
		code = SioGetC(fGetState);		//	Read one character from serial port
		
		if (fGetState)
		{
			abIn[nLength] = (char)code;
			nLength++;

			//	DM의 경우 프레임 앞에 7e가 없으므로 이 코드가 의미가 없다.
			//	그러나 다운로드의 경우 7e가 오기 때문에 다운로드를 위하여 이 코드를 
			//	그냥 사용한다.
			if (code != 0x7E)
				state = TRUE;

			if (abIn[nLength-1] == 0x7E && state)	//	End-of-Frame을 찾았다!!
			{
				//임시막음
				//rx PACKET을 Que에 저장한다 by LeeKH 2002.5.23		
				memcpy((char*)&packet_string[0],(const char*)"RX : ",5);
				memcpy((char*)&packet_string[5],(const char*)abIn,nLength);
				m_nPacketSize = nLength+5;
				AddPacketQue(packet_string);
				////////////////////////////////End 2002.5.23
		
//				TRACE("Rx %d bytes\n", nLength);
				int flag_len = 0;
				
				for (int i = 0; (i < nLength) && (abIn[i] == FLAG_ASYNC); i++) 
					flag_len ++;
				
				nLength -= flag_len;
				
				if (nLength > 0 && nLength < 4096)
				{
					fCRCState = m_Async.ComputeRxCRC(abIn + flag_len, nLength-1);   
					
					if (fCRCState == FALSE)
					{
//						memmove(&rsp, abIn + flag_len, nLength-1);
//						TRACE("CRC Error !!!!\n");
						Clear();
						if (_fDownload == FALSE)
						{
							//g_cs.Unlock();
							gLgCommTxRxEvent.SetEvent();
							return RX_CRC_ERR;
						}
					}
					else
//						TRACE("CRC Check OK!!!\n");
					flag = TRUE;
					break;		
				}
				else  
				{
					TRACE("CRC Error !!!!\n");
					Clear();
					memmove(_pRsp, abIn + flag_len, nLength-1);
					if (_fDownload == FALSE)
					{
						//g_cs.Unlock();
						gLgCommTxRxEvent.SetEvent();
						return RX_CRC_ERR;
					}
				}
			}
		}
		else  
		{		//	Time check
			finish = clock();
			duration = (double)(finish - start) / CLOCKS_PER_SEC;
			
			if (duration * 1000 > (double) _nWait) 
				break;
			
			MessageFetch();
		}	// code end
	} while (TRUE);
	
	if (_fDownload == FALSE && flag)
	{
		memmove(_pRsp, m_Async.m_pRxData, m_Async.m_nRxLen);
		
		if (_pReq->cmd_code == _pRsp->cmd_code)
		{
			TRACE("success receive\n");
			Clear();
			//g_cs.Unlock();
			gLgCommTxRxEvent.SetEvent();
			return RX_ACK;
		} 
		else if (_pReq->cmd_code != _pRsp->cmd_code)
		{
			TRACE("BAD Packet\n");
			TRACE("------- Req->cmd_code =%d, Rsp->cmd_code =%d --------\n", _pReq->cmd_code, _pRsp->cmd_code );
			Clear();
			//g_cs.Unlock();
			gLgCommTxRxEvent.SetEvent();
			return RX_NAK;
		}
	}
	else if (_fDownload ==  TRUE && flag)  // by kok 
	{
		memmove(_pRsp, m_Async.m_pRxData, m_Async.m_nRxLen);
		
		if (_pRsp->cmd_code == DLOAD_ACK_F)
		{
			Clear();
//			TRACE("success receive2\n");
			//g_cs.Unlock();
			gLgCommTxRxEvent.SetEvent();
			return RX_ACK;
		}
		else if (_pReq->cmd_code == CMD_VERREQ || _pRsp->cmd_code == CMD_VERRSP)
		{
			Clear();
			//g_cs.Unlock();
			gLgCommTxRxEvent.SetEvent();
			return RX_ACK;
		}
		else if (_pReq->cmd_code == _pRsp->cmd_code)
		{
			Clear();
			//g_cs.Unlock();
			gLgCommTxRxEvent.SetEvent();
			return RX_ACK;
		}
		else if (_pRsp->cmd_code != DLOAD_ACK_F)
		{
			Clear();
//			TRACE("BAD Packet2\n");
			//g_cs.Unlock();
			gLgCommTxRxEvent.SetEvent();
			return RX_NAK;
		}
	}
	//g_cs.Unlock();
	gLgCommTxRxEvent.SetEvent();
	return RX_OVER_TIME_ERR;
}

void CLGComm::Sleep(int _nSec)
{
    clock_t goal;
	
    goal = ((CLOCKS_PER_SEC*1)/1000)*_nSec + clock();
    
	while (goal >= clock());
		
}

/////////////////////////////////////////////////////////////
// Spy 기능을 추가하기 위해 수정 by LeeKH 2002.5.22
BOOL CLGComm::SendData(diag_req_type *req, int _nLen, BOOL dState)
{
	// by kok for multi download
#if 0
	Clear();
	//   USB 잘되게 하기 위해...by kok 02.11.25
	m_Async.ComputeTxCRC((BYTE*)req, _nLen);

	strcpy_s((char*)packet_string,6,(const char*)"TX : ");

	if (dState)
	{
		char buf[2];
		buf[0] = ASYNC_HDLC_FLAG;

		Write((LPSTR)buf, 1);	// Send opening FLAG
		strcat_s((char*)packet_string,2,(const char*)buf);
		Write((LPSTR)buf, 1);	// Send opening FLAG
		strcat_s((char*)packet_string,2,(const char*)buf);
		Write((LPSTR)buf, 1);
		strcat_s((char*)packet_string,2,(const char*)buf);
	}

	_nLen = Write((LPCSTR)m_Async.m_pTxBuf, m_Async.m_nTxLen);

	if(dState) {
		memcpy((char*)&packet_string[8],(const char*)m_Async.m_pTxBuf,m_Async.m_nTxLen);
		m_nPacketSize = m_Async.m_nTxLen+8;
	}else {
		memcpy((char*)&packet_string[5],(const char*)m_Async.m_pTxBuf,m_Async.m_nTxLen);
		m_nPacketSize = m_Async.m_nTxLen+5;
	}
	
	AddPacketQue(packet_string);

	if (_nLen > 0) {
		//내용을 que에 넣는다.(알아서 현재 que가 채워져 있으며 앞에것은 지운다)
		return TRUE;
	}
	else
		return FALSE;
	
	return FALSE;

#endif
	//by kok for multi download 02.12.06
#if 1
	m_Async.ComputeTxCRC((BYTE*)req, _nLen);
	
	char buf[8] = {0,};
	buf[0] = FLAG_ASYNC; 
	//FLAG_ASYNC => Ends each frame
	
	int maxtry = 2;

	
	if(!MessageFetch())
	{
		CommClose();
		return FALSE;
	}

	Clear();

	if(dState){
		Write((LPSTR)buf, 1);	
		Write((LPSTR)buf, 1);	
		Write((LPSTR)buf, 1);
	}

	_nLen = Write((LPCSTR)m_Async.m_pTxBuf, m_Async.m_nTxLen);
		
	if (_nLen > 0)
		return TRUE;
	else
		return FALSE;
	
	return FALSE;
#endif
}

void CLGComm::SioSendS(char* buf, int length)
{
	Write((LPCTSTR) buf, length);
}


char CLGComm::SioGetC(int& _nState)
{

	if (m_nBufLen == m_nCurPos)
	{
		m_nBufLen = Read((LPSTR) m_szBuffer, 1024);

		m_nCurPos = 0;
		
		if (m_nBufLen <= 0)
		{
			m_nBufLen = 0;
			_nState = FALSE;
			return SIO_FAIL;
		}
	}
	_nState = TRUE;

	return m_szBuffer[m_nCurPos++]; 
}	
///////////////////////////////////////End 2002.5.22
BOOL CLGComm::MessageFetch()
{ 
	MSG  msg;
	INT msgCount = 0;
	int  i = WM_SYSCOMMAND;
	int  k = SC_CLOSE;

	g_lgcomm_cs.Lock();
	////PeekMessage => This function dispatches incoming sent messages, checks the thread message queue for a posted message, and retrieves the message (if any exist).
	//while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE) && msgCount < 5)
	if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
	{
		DispatchMessage(&msg);
		//DisPatchMessage => This function dispatches a message to a window procedure. It is typically used to dispatch a message retrieved by the GetMessage function.
	
		// AfxGetApp()->PumpMessage();
		msgCount++;
	}
	g_lgcomm_cs.Unlock();
	return TRUE;
}

void CLGComm::Clear()
{ 
	CCommPort::Clear();
	m_nBufLen= m_nCurPos = 0;
}


///////////////////////////////////////////////////////
// Que에 값을 채워넣는 함수 
// 알고리즘 : Tx,Rx Total 20개면 맨 처음 들어온 내용을 
// 삭제하고 마지막 내용을 채워넣는 FIFO 형태의 구동을 한다
// by LeeKH 2002.5.22
void CLGComm::AddPacketQue(char* packet_contents)
{
	int i;
	CString str;

	m_nNumOfData = m_strAQue.GetSize();
	
	if(m_nNumOfData == MAX_QUE) {

//2002.05.30 sandman AddPacketQue함수의 RemoveAt때문에 Download 속도가 현저히 떨어지는
//				     현상 때문에 수정
		for(i=0;i<MAX_QUE-1;i++)
			m_strAQue[i] = m_strAQue[i+1];
		m_strAQue[MAX_QUE-1] = StrToBin(packet_contents);
//2002.05.24 sandman - Que의 맨 앞부분을 제거하면 자동으로 한칸씩 이동되므로 
//					   한칸씩 앞으로 보내는 부분 삭제...
		//제거후 한칸씩 앞으로 보낸다
//		for(i=0;i<MAX_QUE-1;i++)		
//		//for(i=0;i<MAX_QUE-2;i++)
//			m_strAQue.SetAt(i,m_strAQue.GetAt(i+1));

		//그리고 나서 que에 저장한다
//		m_strAQue.Add(StrToBin(packet_contents));
	}
	else {
		//20개 이하면 그냥 Add하면 될듯 싶다
		m_strAQue.Add(StrToBin(packet_contents));
	}
}

//순수 String을 Binary 형태로 보여주기 위해 추가 by LeeKH 2002.5.22
CString CLGComm::StrToBin(char *packet_contents)
{
	CString strbuff,strbuff2;
	int i,contents_size;

	contents_size = m_nPacketSize;//strlen(packet_contents);

	//strbuff에 binary 형태로 보여주기 위해 저장한다 
	for(i=0;i<contents_size;i++) {
		//'TX : '이것은 있는 그대로 표현 해줘야 하니까..
		if(i<5) {
			strbuff2.Format("%c",packet_contents[i]);
			strbuff = strbuff + strbuff2;
		}else {
			//한라인을 16개 문자로 표시 하기 위해
			if((i%15) == 0) {
				strbuff2 = ConvBinToASCII((BYTE)packet_contents[i]);
				strbuff = strbuff +" "+ strbuff2 + "\r\n";
			}else{
				strbuff2 = ConvBinToASCII((BYTE)packet_contents[i]);
				strbuff = strbuff +" "+ strbuff2;
			}

		}
	}
	return strbuff;
}

CString CLGComm::ConvBinToASCII(BYTE buff)
{
	CString sText;
	char cBin;

	// Hex의 상위 4bit를 ASCII 문자로 변환
	if (buff/16 > 9)
		cBin = buff/16 - 10 + 'A';
	else
		cBin = buff/16 + '0';
	sText = cBin;

	// Hex의 하위 4bit를 ASCII 문자로 변환
	if (buff%16 > 9)
		cBin = buff%16 - 10 + 'A';
	else
		cBin = buff%16 + '0';
	sText += cBin;

	return sText;
}

////////////////////////////////////////////
// Que에 저장된 Packet을 Error 발생시 파일로 저장한다
// 그리고 Outlook으로 전송해 버린다.. 별것을 다해야 하는군 by LeeKH 2002.5.22

//2002.5.27 sandman -- Port Number를 인자로 받도록 수정
BOOL CLGComm::MakeErrorLoginFile(CString strError, int nCurrPort)
{
/*	
	CFile fp;
	CString sText,strbuff,strDate,strLoginPath,strLoginFileName;
	CTime t = CTime::GetCurrentTime();
	int NumOfPacket,i,nstrLength;
	
	//Error login 파일의 위치는 현재 DLL Path로 한다
	strLoginPath.Format("%s",DLL_Location);

	nstrLength = strLoginPath.GetLength();

	for(i=0 ;i < nstrLength;i++) {
		if(strLoginPath.GetAt(nstrLength - i-1) == '\\')
			break;
	}

	//2002.5.27 sandman -- File이름을 Port별로 다르게 하도록 수정 
	strLoginFileName.Format("\\error_login_COM%d.txt",nCurrPort+1);

	strLoginPath = strLoginPath.Left(nstrLength-i-1);

	strLoginPath += strLoginFileName;
	
//if (fp.Open(strLoginPath, CFile::modeWrite, 0))
//	{
//		if(AfxMessageBox("File already exist.\r\nOverwrite?", MB_YESNO)==IDNO)
//			return FALSE;
//		fp.Close();
//	}

	if (!fp.Open(strLoginPath, CFile::modeCreate | CFile::modeWrite, 0))
	{
		AfxMessageBox("can't make login file");
		return FALSE;
	}


	//Mode Name을 얻어온다
//	strbuff = MODEL_NAME;
//	sText = "MODEL : " + strbuff + "\r\n\r\n";
	//Date를 지정한다
	strbuff.Format("%d",t.GetYear());
	strDate = strbuff + ".";
	strbuff.Format("%d",t.GetMonth());
	strDate += strbuff + ".";
	strbuff.Format("%d",t.GetDay());
	strDate += strbuff + "  ";
	strbuff.Format("%d",t.GetHour());
	strDate += strbuff + ":";
	strbuff.Format("%d",t.GetMinute());
	strDate += strbuff + ":";
	strbuff.Format("%d",t.GetSecond());
	strDate += strbuff;
	sText += "DATE : " + strDate + "\r\n\r\n";

	//발생된 Error에 대해서도 검증한다 
	sText += strError + "\r\n";

	nstrLength = sText.GetLength();

	fp.Write(sText,nstrLength);

	NumOfPacket = m_strAQue.GetSize();

	for(i=0;i<NumOfPacket;i++)
	{
		nstrLength = m_strAQue.GetAt(i).GetLength();
		fp.Write(m_strAQue.GetAt(i),nstrLength);
		fp.Write("\r\n",2);
	}

	fp.Close();

	///이부분에 Error login File을 전송하도록 한다
	// 사용자 Outlook 계정을 이용하여 보낸다
*/
	return TRUE;
}
/////////////////////////////////////////Error login End by LeeKH 2002.5.22
