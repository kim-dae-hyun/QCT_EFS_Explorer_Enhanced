#include "stdafx.h"

#include "Port.h"
#include "LGComm.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CPort	m_Port;
diag_req_type	Request;
diag_rsp_type	Response;


#define		ERROR_SPCWRITE_SPCWRITEPROC										31
#define		ERROR_SPCWRITE_ENABLEREADAKEY									32
#define		PASS		1


////////////////////////////////////////////////////////////////////////////
// CPort

CPort::CPort()
{
}

CPort::~CPort()
{
}


/////////////////////////////////////////////////////////////////////////////
// CPort message handlers

bool CPort::PortOpen(int nPort)
{	
	if(m_SerialComm.CommOpen(nPort))
		return TRUE;
	else
		return FALSE;
}


void CPort::PortClose()
{
	m_SerialComm.CommClose();
}

UINT CPort::AsyncTxRx(diag_req_type *pReq, diag_rsp_type* pRsp, int nTxLen, int nWait, bool bDispatchMsg)
{
	UINT	nResult;
	int		maxtry = 3;
	MSG msg;

	if (!m_SerialComm.GetOpenFlag())
	{
		m_SerialComm.DispError();
		return END_COMM;
	}
	
	if (bDispatchMsg)	//Serial Comm 중 Progress 상태 표시 메시지 처리를 위해..
	{
		while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
		{
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
	}

	for(int i=0; i < maxtry; i++)
	{
		nResult = m_SerialComm.AsyncTxRx(pReq, pRsp, nTxLen, nWait);

		if(nResult == RX_ACK)
		{
			if(pReq->cmd_code == pRsp->cmd_code)
				return RX_ACK;
			else if(pReq->cmd_code == CMD_VERREQ && pRsp->cmd_code == CMD_VERRSP)
				return RX_ACK;
			else
				return RX_NAK;
		}
		else if(nResult == RX_TIME_OUT || nResult == TX_OVER_TIME_ERR) // Time Out이 되었을 때
		{
			TRACE("time out\n");
			Sleep(2);
		}
	} // for
	return END_COMM;
}



int CPort::SPCWrite()
{
	if(!SPCWriteProc())
	{
		AfxMessageBox("Error occure int SPCWriteProc()!!");
		return ERROR_SPCWRITE_SPCWRITEPROC;
	}	
	return PASS;
}
	
BOOL CPort::SPCWriteProc()
{
	int i;

	//phone에 DIAG_SPC_F(Send the Service Prog. Code to allow SP)를 보냄.
	Request.spc_req.cmd_code = DIAG_SPC_F;
	
	for (i=0; i<6; i++)
		Request.spc_req.sec_code.digits[i] = '0'; //cSPC값은 이미 결정 "000000".
	
	//UINT nResult;
	UINT nResult = AsyncTxRx(&Request, &Response, sizeof(diag_spc_req_type), 2000, false);

    //일반적인 경우의 끝.
	if(nResult == END_COMM)
	{
		AfxMessageBox("nResult == END_COMM");
		return false;
	}	
	if(!Response.spc_rsp.sec_code_ok) //sec_code_ok "The SPC was entered correctly or not"
	{
		AfxMessageBox("it is not Response.spc_rsp.sec_code_ok");
		return FALSE;
	}
	return TRUE;
}