#include "stdafx.h"
#include "LGComm.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CLGComm::CLGComm()
{
	CCommPort();
}

CLGComm::~CLGComm()
{
	if (IsOpen()) 
	{
		CommClose();
		Close();
	}
}


BOOL CLGComm::CommOpen(COMM_PORT comPort, int _nBaudRate)
{
	SetPort(comPort);
	SetBaudRate(_nBaudRate);
	SetStopBits(0);
	SetDataBits(8);
	SetParity(NOPARITY);
	SetRTSCTS(FC_RTSCTS);
	SetXONXOFF(FALSE);
	SetDTRDSR(FALSE);

	if (Open())
		return TRUE;
	else
		return FALSE;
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
		Close();
	}
}
int CLGComm::AsyncTxRx(diag_req_type* _pReq, diag_rsp_type* _pRsp, int _nReqSize, int _nWaitTime)
{
	BOOL		fCRCState;
	int loop = 0;
	BOOL bSendStatus;

	bSendStatus = SendData(_pReq, _nReqSize, _nWaitTime);
	if (bSendStatus == FALSE)
	{
		Clear();
		return TX_OVER_TIME_ERR;
	}
	do
	{
		loop++;
		Sleep(2);
		m_nBufLen = Read((LPSTR)m_szBuffer, MAX_BUF_SIZE, _nWaitTime);
		if (m_nBufLen == -1)
			break;
		TRACE("m_nBufLen =%d \n", m_nBufLen);
	} while (m_nBufLen == 0 && loop < 100);

	if (m_nBufLen == 0 || m_nBufLen == -1)
	{
		Clear();
		return RX_TIME_OUT;
	}

	fCRCState = m_crc.ComputeRxCRC((BYTE*)m_szBuffer, m_nBufLen - 1);
	if (fCRCState == FALSE)
	{
		Clear();
		TRACE("CRC Error!!\n");
		return RX_CRC_ERR;
	}
	memcpy(_pRsp, m_szBuffer, m_nBufLen);
	return RX_ACK;
}


BOOL CLGComm::SendData(diag_req_type *req, int _nLen, int _nWaitTime)
{
	m_crc.ComputeTxCRC((BYTE*)req, _nLen);
	_nLen = Write((LPCSTR)m_crc.m_pTxBuf, m_crc.m_nTxLen, _nWaitTime);
	if (_nLen == -1)
		return FALSE;
	else
		return TRUE;
}

void CLGComm::SioSendS(char* buf, int length)
{
	Write((LPCTSTR) buf, length);
}


char CLGComm::SioGetC(int& _nState, int _nWaitTime)
{
	TRACE("m_nBufLen =%d m_nCurPos=%d\n", m_nBufLen, m_nCurPos);
	if (m_nBufLen == m_nCurPos)
	{
		m_nBufLen = Read((LPSTR) m_szBuffer, MAX_BUF_SIZE, _nWaitTime);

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

void CLGComm::Clear()
{ 
	CCommPort::Clear();
	m_nBufLen= m_nCurPos = 0;
}