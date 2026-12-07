#include "stdafx.h"

#include "Port.h"
#include "LGComm.h"
#include "PacketProcess.h" 
#include "ERROR_DEF.h" 
#include "2dload.h"
#include "hs.h"

#include "diagcmd.h" // bbkcap

//#include <PSAPI.H>
#include <windows.h>
#include <stdio.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define EFS_CLEAR   0x0e

CPort	m_Port;
CPacketProcess	m_Packet; //by bk

diag_req_type	Request;
diag_rsp_type	Response;


CCriticalSection g_cs;

CEvent gPortTxRxEvent(TRUE, FALSE);

////////////////////////////////////////////////////////////////////////////
// CPort

CPort::CPort()
{
}

CPort::~CPort()
{
}


BEGIN_MESSAGE_MAP(CPort, CWnd)
	//{{AFX_MSG_MAP(CPort)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CPort message handlers

bool CPort::PortOpen(int nPort)
{	
	m_bUSB = false;

	if(!m_SerialComm.SetComPort((COMM_PORT)nPort))
		return FALSE;

	if(m_SerialComm.SetComBufSize(1024,1024))
	{
		TRACE("ComPort Open Sucess!!!\n");
	} 	
	else 
	{
		return false;
	}	

	//#Baudrate
	m_SerialComm.SetComBaudRate(CBR_38400);
	
	return true;
}


void CPort::PortClose()
{
	m_SerialComm.CommClose();
}


bool CPort::USBOpen(int nPort)
{
#if 0
	char gobuff[20] = {0,};

	m_USBComm.GetLGUsbDeviceCount();
	for( int i=0; i<(int)m_USBComm.m_usbScan.dwDevices ; i++ )
	{
		if(m_nUSBHub == (int) m_USBComm.m_usbScan.deviceGeneralInfo[i].dwHubNum
			&& m_nUSBPort == (int) m_USBComm.m_usbScan.deviceGeneralInfo[i].dwPortNum)
			break;
	}
	
	//debug시 block
	if(i==(int)m_USBComm.m_usbScan.dwDevices)
		return FALSE;
	
	BOOL bOpend = m_USBComm.LocateAndOpenDevice(m_USBComm.m_usbScan.uniqueId[i]);	//USB 2002.3.13 By Joe
			
	//이미 Open 되어 있어 통신이 되는 경우는 계속 진행함
	Request.cmd_code = DIAG_ESN_F;
	UINT nResult = AsyncTxRx(&Request, &Response, sizeof(diag_esn_req_type), 1000, false);
	if(nResult == 1)
	{
		m_USBComm.Clear();
		return true;
	}
			
	wsprintf_s(gobuff,"AT$LGDMGO%c",0x0D);
	m_USBComm.WriteToPipe(gobuff,strlen(gobuff));	

	m_USBComm.Clear();

	for(i=0; i<5; i++)
	{
		UINT nResult = AsyncTxRx(&Request, &Response, sizeof(diag_esn_req_type), 1000, false);
		if(nResult == 1)
		{
			m_USBComm.Clear();
			return true;
		}
	}
	return false;
#endif
	return true;
}

int CPort::ChangeToDM(int nPort)
{
	//38400 DM으로 바꿈
	if (!ChangeDM(nPort))
	{
		return ERROR_CHANGETODM_CHANGEDM;
	}

	return PASS;
}

///////////////////////////////////////////////////////////////
// Phone을 DM Mode 로 전환
// 예전 소스의 곳곳에 산재해 있던 주저리주저리 부분입니다.
bool CPort::ChangeDM(int nPort)
{
	char Buff[12] = {0,};
	bool MODE_STATE = false;
	int nResult;

	do{
		if(!PortOpen(nPort))
		{
			return false;
		}

		m_SerialComm.SetComBaudRate(115200);

		sprintf_s(Buff, "AT$LGDMGO%c", 0x0d);
		m_SerialComm.SioSendS(Buff,strlen(Buff));
		
		Sleep(200);
		
		m_SerialComm.SetComBaudRate(38400);

		Sleep(200);

		Request.cmd_code = DIAG_VERNO_F;
		nResult = AsyncTxRx(&Request, &Response, sizeof(diag_verno_req_type), 1500, false);

		if(nResult == RX_ACK && Response.cmd_code == DIAG_VERNO_F)
			MODE_STATE = true;

	}while(MODE_STATE == false);
		
	return TRUE;
}


//
// 이 아래 ChangeDMTo115200()과 ChangeDMTo38400()은 아마도 LGComm.dll로 들어가야 할 부분일 듯
//
///////////////////////////////////////////////
// 현재 DM mode인 상태에서 115200 으로 변경
bool CPort::ChangeDMTo115200()
{

	return FALSE;
}

/////////////////////////////////////////////////////////////////////////////
// 현재 DM mode인 상태에서 38400 으로 변경. 필요 없을 듯 한데 혹시나해서...
bool CPort::ChangeDMTo38400()
{
/*	Request.cmd_code = DIAG_CONFIG_COMM_F;
	Request.config_comm.sub_cmd = DIAG_RS232_CONFIG;
	Request.config_comm.baudrate = 38400;
	UINT nResult = AsyncTxRx(&Request, &Response, sizeof(diag_config_comm_req_type), 3000, false);

	/////////////////////////////////////////////////////////////////
	//이유는 모름. 더미 커맨드를 몇개 보내야만 BAUDRATE가 제대로 바뀜
	// By Joe
	Request.cmd_code = DIAG_ESN_F;

	for (int i=0; i<10; i++)
	{
		nResult = AsyncTxRx(&Request, &Response, sizeof(diag_esn_req_type), 1000, false);
		if (nResult == 23){
			nResult = AsyncTxRx(&Request, &Response, sizeof(diag_esn_req_type), 1000, false);
			if (nResult == 1)	// 적어도 두번은 연속으로 나와야 바뀐 것으로 간주하죠. By Joe
				continue;
			break;
		}
	}

	if (i==10)
		return true;	// 이놈은 안바뀌는 놈이니 그냥 돌려 보냅니다. 메시지가 필요하면 넣으세요. By Joe

	m_SerialComm.SetComBaudRate(38400);	//PC의 Baud Rate를 변경.

	for (i=0; i<10; i++)
	{
		nResult = AsyncTxRx(&Request, &Response, sizeof(diag_esn_req_type), 1000, false);
		if (nResult == 1)
			return TRUE;
	}
	PortClose();
//	m_pProgressDlg->DestroyWindow();
//	DeteteProgressDlgPtr();
//	m_nErrorMessageNumber = ERROR_CHANGE_DM_MODE;	
//	DisplayEndOrErrorDialog(1); */
	return FALSE;
}

bool CPort::ChangeDataToDM(int Port)	
{
	int nResult;
	Request.cmd_code = DIAG_ESN_F;
		
	if(m_nBaudRate == CBR_38400 || m_nBaudRate == CBR_NONE)
	{
		m_SerialComm.SetComBaudRate(38400);	//PC의 Baud Rate를 변경.

		//by kok 02.11.23 DM 이 잘 안붙어서 여러번 보냄..
		nResult = AsyncTxRx(&Request, &Response, sizeof(diag_esn_req_type), 1500, false);
		nResult = AsyncTxRx(&Request, &Response, sizeof(diag_esn_req_type), 1500, false);
		nResult = AsyncTxRx(&Request, &Response, sizeof(diag_esn_req_type), 1500, false);

		if((nResult != RX_TIME_OUT) && (Request.cmd_code == Response.cmd_code))
		{	
			m_nBaudRate = CBR_38400;
			return TRUE;
		}
		else
		{
			char gobuff[20] = {0,};
			sprintf_s(gobuff,"AT$LGDMGO%c",0x0D);
			
			//폰에서 응답이 없으면 폰과 PC의 연결을 위해 다음 특수 명령 송신.
			m_SerialComm.SetComBaudRate(19200);	//Data Mode로 가정하고 
			m_SerialComm.SioSendS(gobuff,strlen(gobuff));
			Sleep(1000);

			m_SerialComm.SetComBaudRate(115200);
			m_SerialComm.SioSendS(gobuff,strlen(gobuff));
			Sleep(1000);

			PortClose();
			return FALSE;
		}
	}

	return TRUE;
}

UINT CPort::AsyncTxRx(diag_req_type *pReq, diag_rsp_type* pRsp, int nTxLen, int nWait, bool bDload)
{
	UINT	nResult;
	int		maxtry = 1; //2003.7.2


	if (!m_SerialComm.GetOpenFlag())
		return END_COMM;

	//g_cs.Lock();
	gPortTxRxEvent.Lock();


	for(int i=0; i < maxtry; i++)
	{
		nResult = m_SerialComm.GetPacket((diag_req_pkt_type*)pReq, (diag_rsp_pkt_type *)pRsp, nTxLen, nWait, bDload);
		
		if(nResult == RX_ACK)
		{
			if(bDload){// Download로 상태가 변경된 경우.
				if(pRsp->ack.cmd_code == DLOAD_ACK_F)
				{ 
					m_bRxOK = TRUE;
					TRACE("DLOAD ACK\n");
					//g_cs.Unlock();
					gPortTxRxEvent.SetEvent();
					return TRUE;
				}
				else if(pReq->cmd_code == pRsp->cmd_code) ///  DLOAD_MEM_READ_F 때문에 
				{
					//TRACE("pReq->cmd_code == pRsp->cmd_code\n");
					m_bRxOK = TRUE;
					//g_cs.Unlock();
					gPortTxRxEvent.SetEvent();
					return RX_ACK;
				} 
				else if(pReq->cmd_code == CMD_VERREQ && pRsp->cmd_code == CMD_VERRSP)
				{		
					m_bRxOK = TRUE;
					//g_cs.Unlock();
					gPortTxRxEvent.SetEvent();
					return RX_ACK;
				}
				else if(pRsp->ack.cmd_code == DLOAD_NAK_F)  // NACK
				{
					TRACE("DLOAD NACK\n");
					m_bRxOK = FALSE;
					Sleep(2000);//by kok 02.11.22
					// return FALSE;//by kok 02.11.25
				} 
				else
				{
					TRACE("DLOAD RX BAD\n");
					m_bRxOK = FALSE;
					//return FALSE;//by kok 02.11.25
				}
			}//if (bDload)
			else// DM Mode 인 경우.
			{
				if(pReq->cmd_code == pRsp->cmd_code)
				{		
					m_bRxOK = TRUE;
					//g_cs.Unlock();
					gPortTxRxEvent.SetEvent();
					return RX_ACK;
				} 
				else if(pReq->cmd_code == CMD_VERREQ && pRsp->cmd_code == CMD_VERRSP)
				{		
					m_bRxOK = TRUE;
					//g_cs.Unlock();
					gPortTxRxEvent.SetEvent();
					return RX_ACK;
				}
				else
				{
					m_bRxOK = FALSE;
				//	return FALSE;//by kok 02.11.25
				}
			}
		}
		else if(nResult == RX_TIME_OUT) // Time Out이 되었을 때
		{
			TRACE("time out");
			if( m_bEndCom )
			{
				PortClose();
				//g_cs.Unlock();
				gPortTxRxEvent.SetEvent();
				return RX_TIME_OUT;
			}
		}
	} // for
	m_bRxOK = FALSE;
	//g_cs.Unlock();
	gPortTxRxEvent.SetEvent();
	return END_COMM;
}

int CPort::SetPortInfo(short nProgramUseArea, WORD wPortMaskValue, short nUSBHub, short nUSBPort, short nUSBSeq)
{
	m_nDownArea = nProgramUseArea;
	m_nUSBHub = nUSBHub;
	m_nUSBPort = nUSBPort;
	m_nUSBSeq = nUSBSeq;

	m_nCurrPort = wPortMaskValue;

	return m_nCurrPort;
}

int CPort::GetPortMaskValue(WORD wPortMaskValue)
{
	if(wPortMaskValue & ((WORD)1 << COM1_MASK_VALUE))
		return 0;

	if(wPortMaskValue & ((WORD)1 << COM2_MASK_VALUE))
		return 1;
		
	if(wPortMaskValue & ((WORD)1 << COM3_MASK_VALUE))
		return 2;
		
	if(wPortMaskValue & ((WORD)1 << COM4_MASK_VALUE))
		return 3;
		
	if(wPortMaskValue & ((WORD)1 << COM5_MASK_VALUE))
		return 4;
		
	if(wPortMaskValue & ((WORD)1 << COM6_MASK_VALUE))
		return 5;
		
	if(wPortMaskValue & ((WORD)1 << COM7_MASK_VALUE))
		return 6;
		
	if(wPortMaskValue & ((WORD)1 << COM8_MASK_VALUE))
		return 7;
		
	if(wPortMaskValue & ((WORD)1 << COM9_MASK_VALUE))
		return 8;
		
	if(wPortMaskValue & ((WORD)1 << COM10_MASK_VALUE))
		return 9;
		
	if(wPortMaskValue & ((WORD)1 << COM11_MASK_VALUE))
		return 10;

	if(wPortMaskValue & ((WORD)1 << COM12_MASK_VALUE))
		return 11;

	if(wPortMaskValue & ((WORD)1 << COM13_MASK_VALUE))
		return 12;

	if(wPortMaskValue & ((WORD)1 << COM14_MASK_VALUE))
		return 13;

	if(wPortMaskValue & ((WORD)1 << COM15_MASK_VALUE))
		return 14;

	if(wPortMaskValue & ((WORD)1 << COM16_MASK_VALUE))
		return 15;
//##0809 test
	if(wPortMaskValue & ((WORD)1 << COM17_MASK_VALUE))
		return 16;

	if(wPortMaskValue & ((WORD)1 << COM18_MASK_VALUE))
		return 17;

	if(wPortMaskValue & ((WORD)1 << COM19_MASK_VALUE))
		return 18;

	if(wPortMaskValue & ((WORD)1 << COM20_MASK_VALUE))
		return 19;
	///////////////////////////////

	if(wPortMaskValue & ((WORD)1 << USB_MASK_VALUE))	//USB 2002.2.4 By Joe
		//return 15;										//USB 2002.2.4 By Joe
		return 14;										//USB 2002.3.11 By Joe

	return 0;
}


int CPort::SPCWrite()
{
	if(!SPCWriteProc())
	{
		AfxMessageBox(_T("Error occure int SPCWriteProc()!!"));
		return ERROR_SPCWRITE_SPCWRITEPROC;
	}	
	return PASS;
}
	
UINT CPort::SPCWriteProc()
{
	int i;
	m_bEndCom = false;

	//phone에 DIAG_SPC_F(Send the Service Prog. Code to allow SP)를 보냄.
	Request.spc_req.cmd_code = DIAG_SPC_F;
	
	for (i=0; i<6; i++)
		Request.spc_req.sec_code.digits[i] = cSPC[i]; //cSPC값은 이미 결정 "000000".
	
	//UINT nResult;
	UINT nResult = AsyncTxRx(&Request, &Response, sizeof(diag_spc_req_type), 2000, false); //"by BK"

    //일반적인 경우의 끝.
	if(nResult == END_COMM)
	{
		AfxMessageBox(_T("nResult == END_COMM"));
		return false;
	}
	
	if(!Response.spc_rsp.sec_code_ok) //sec_code_ok "The SPC was entered correctly or not"
	{
		AfxMessageBox(_T("it is not Response.spc_rsp.sec_code_ok"));
		return FALSE;
	}

	return TRUE;
}

//////////////////////////////////////////////////
// A_KEY등을 읽을수 있도록 한다 by LeeKH 2002.4.18
BOOL CPort::EnableReadAKey()
{
	m_Packet.ActKeyLock(HS_LOCK_F);
	Sleep(300);
	m_Packet.ActKey(HS_EAR_UP_K,FALSE);
    Sleep(300);
	m_Packet.ActKey(HS_END_K,FALSE);
    Sleep(300);
	m_Packet.ActKey(HS_3_K,FALSE);
    Sleep(300);
	m_Packet.ActKey(HS_7_K,FALSE);
    Sleep(300);
	m_Packet.ActKey(HS_3_K,FALSE);
    Sleep(300);
	m_Packet.ActKey(HS_3_K,FALSE);
    Sleep(300);
	m_Packet.ActKey(HS_9_K,FALSE);
    Sleep(300);
	m_Packet.ActKey(HS_2_K,FALSE);
    Sleep(300);
	m_Packet.ActKey(HS_9_K,FALSE);
    Sleep(300);
	m_Packet.ActKey(HS_END_K,FALSE);
    Sleep(300);
	return true;
}

//2002.5.9   sandman Data Mode에서 바로 115200 Baudrate으로 변경하는 함수 추가 
// 115200bps DM Mode로 전환한다 -> DB535C는 요것을 사용할  싶으이  #NEWADD 
WORD CPort::Change_DM_115K()
{
	char	szBuff[20];
	DWORD	start_time;

	//Packet 통신후 제대로 통신 되었는지 확인
	int nRet;

	start_time = GetTickCount();

	m_SerialComm.SetComBaudRate(19200);
	sprintf_s(szBuff, "%s%c", "AT$QCDMR=115200", 0x0d);
	
	m_SerialComm.SioSendS(szBuff, lstrlen(CA2T(szBuff)));
	Sleep(200);

	m_SerialComm.SetComBaudRate(115200);
	sprintf_s(szBuff, "%s%c", "AT$QCDMG", 0x0d);
	
	m_SerialComm.SioSendS(szBuff, lstrlen(CA2T(szBuff)));
	Sleep(200);
	
	m_SerialComm.SetComBaudRate(115200);

	Request.cmd_code = DIAG_ESN_F;

	nRet = AsyncTxRx(&Request, &Response, sizeof(diag_esn_req_type), 1500, false);

	TRACE("nRet is %d\n", nRet);
	if (nRet != RX_OVER_TIME_ERR)  
	{
		m_SerialComm.SetComBaudRate(115200);
		return nRet;
	}

	return nRet;
}

int CPort::ModeReset()
{
	int nRet;
	if((nRet = m_Packet.ModeReset()) != PASS)
		return ERROR_UPGRADE_MODERESET;	
	return nRet;
}

BOOL CPort::ModeOfflineD()
{
	if(!m_Packet.ModeOffline_D())
		return FALSE;
	else 
		return TRUE;
}

void CPort::RegistServiceMenu(CString strMDN, CString strVender)
{
	strVender.MakeUpper();
	m_Packet.ActKeyLock(HS_LOCK_F);
	Sleep(100);
	m_Packet.ActKey(HS_EAR_UP_K,FALSE);
    Sleep(50);
	m_Packet.ActKey(HS_END_K,FALSE);
    Sleep(50);

	if (strVender.GetAt(0) == 'S')
	{
		EntrySktServiceMenu();
		ClearRemainedDirNum();
		m_Packet.ActKey(HS_STO_K,FALSE);
		Sleep(50);
	}
	else if (strVender.GetAt(0) == 'K')
	{
		EntryKtfServiceMenu();
		ClearRemainedDirNum();
	}
	else if (strVender.GetAt(0) == 'L')
	{
		EntryLgtServiceMenu();
		ClearRemainedDirNum();
	}

	//input dir number
	int nCount = strMDN.GetLength();
	int nKeyNum;
	char cNum[NV_DIR_NUMB_PCS_SIZ];
	for (int j= 0; j < nCount; j++ ) {
//		nKeyNum = atoi((LPCTSTR)strMDN.GetAt(j));
		cNum[0] = strMDN.GetAt(j);
		nKeyNum = atoi(cNum);
		switch (nKeyNum)
		{
			case 0:
				m_Packet.ActKey(HS_0_K,FALSE);
				break;
			case 1:
				m_Packet.ActKey(HS_1_K,FALSE);
				break;
			case 2:
				m_Packet.ActKey(HS_2_K,FALSE);
				break;
			case 3:
				m_Packet.ActKey(HS_3_K,FALSE);
				break;
			case 4:
				m_Packet.ActKey(HS_4_K,FALSE);
				break;
			case 5:
				m_Packet.ActKey(HS_5_K,FALSE);
				break;
			case 6:
				m_Packet.ActKey(HS_6_K,FALSE);
				break;
			case 7:
				m_Packet.ActKey(HS_7_K,FALSE);
				break;
			case 8:
				m_Packet.ActKey(HS_8_K,FALSE);
				break;
			case 9:
				m_Packet.ActKey(HS_9_K,FALSE);
				break;
			default:
				Sleep(30);
		}
		Sleep(10);
	}
/*
//#define MSM5XXX 
#ifdef MSM5XXX
	m_Packet.ActKey(HS_MSM5xxx_OK_K,FALSE);
    Sleep(50);

	m_Packet.ActKey(HS_MSM5xxx_OK_K,FALSE);
    Sleep(50);
#else
	m_Packet.ActKey(HS_OK_DUNE_K,FALSE);
	Sleep(50);
#endif	

	if (strVender.GetAt(0) == 'S')
		m_Packet.ActKey(HS_OK_DUNE_K,FALSE);
	else
		m_Packet.ActKey(HS_END_K,FALSE);*/
    Sleep(50);

	return;
}

void CPort::EntrySktServiceMenu()
{
	m_Packet.ActKey(HS_POUND_K,FALSE);
    Sleep(50);
	m_Packet.ActKey(HS_7_K,FALSE);
    Sleep(50);
	m_Packet.ActKey(HS_5_K,FALSE);
    Sleep(50);
	m_Packet.ActKey(HS_8_K,FALSE);
    Sleep(50);
	m_Packet.ActKey(HS_3_K,FALSE);
    Sleep(50);
	m_Packet.ActKey(HS_5_K,FALSE);
    Sleep(50);
	m_Packet.ActKey(HS_3_K,FALSE);
    Sleep(50);
	m_Packet.ActKey(HS_2_K,FALSE);
    Sleep(50);
	m_Packet.ActKey(HS_6_K,FALSE);
    Sleep(50);
	m_Packet.ActKey(HS_6_K,FALSE);
    Sleep(50);

	m_Packet.ActKey(HS_POUND_K,FALSE);
    Sleep(50);

	m_Packet.ActKey(HS_6_K,FALSE);
    Sleep(50);
	m_Packet.ActKey(HS_4_K,FALSE);
    Sleep(50);
	m_Packet.ActKey(HS_6_K,FALSE);
    Sleep(50);
	
	m_Packet.ActKey(HS_POUND_K,FALSE);
    Sleep(50);
}

void CPort::EntryKtfServiceMenu()
{
	m_Packet.ActKey(HS_PF1_K,FALSE);
    Sleep(50);

	m_Packet.ActKey(HS_0_K,FALSE);
	Sleep(50);
	m_Packet.ActKey(HS_1_K,FALSE);
	Sleep(50);
	m_Packet.ActKey(HS_4_K,FALSE);
	Sleep(50);
	m_Packet.ActKey(HS_7_K,FALSE);
	Sleep(50);
	m_Packet.ActKey(HS_3_K,FALSE);
	Sleep(50);
	m_Packet.ActKey(HS_5_K,FALSE);
	Sleep(50);
	m_Packet.ActKey(HS_9_K,FALSE);
	Sleep(50);

	//m_Packet.ActKey(HS_OK_DUNE_K,FALSE);
	m_Packet.ActKey(HS_1_K,FALSE);
    Sleep(500);

	m_Packet.ActKey(HS_4_K,FALSE);
    Sleep(50);

	m_Packet.ActKey(HS_PF1_K,FALSE);
    Sleep(50);
}

void CPort::EntryLgtServiceMenu()
{
	m_Packet.ActKey(HS_PF1_K,FALSE);
    Sleep(50);

	m_Packet.ActKey(HS_0_K,FALSE);
	Sleep(50);

	for (int nUnlock=0;nUnlock<6;nUnlock++)
	{
		m_Packet.ActKey(HS_0_K,FALSE);
		Sleep(50);
	}

//	m_Packet.ActKey(HS_OK_DUNE_K,FALSE);
	m_Packet.ActKey(HS_1_K,FALSE);
    Sleep(500);

	m_Packet.ActKey(HS_3_K,FALSE);
    Sleep(50);

	m_Packet.ActKey(HS_PF1_K,FALSE);
    Sleep(50);
}

void CPort::ClearRemainedDirNum()
{
	for (int nClr=0;nClr<NV_DIR_NUMB_PCS_SIZ;nClr++)
	{
		m_Packet.ActKey(HS_CLR_K,FALSE);
		Sleep(30);
	}
}

