// ComPortDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "ComPortDlg.h"
#include "afxdialogex.h"
#include "Resource.h"


#include "..\Communication\EnumSerial.h"
#include "..\Communication\Port.h"
#include "..\Communication\PacketProcess.h"
#include "..\Communication\Fs_fcntl.h"

#include "MainFrm.h"

extern CPort	m_Port;
extern diag_req_type	Request;
extern diag_rsp_type	Response;

extern CEvent g_event_port;

#define  DINAMIC_SELECT_FS ((CMainFrame*)AfxGetMainWnd())->bFS_efs_modem ? DIAG_SUBSYS_FS_MODEM : DIAG_SUBSYS_FS_ALTERNATE

// CComPortDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CComPortDlg, CDialogEx)

CComPortDlg::CComPortDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_DIALOG_COMPORT, pParent)
{

	m_hIconConnect = AfxGetApp()->LoadIcon(IDI_ICON_CONNECT);
	m_hIconDisconnect = AfxGetApp()->LoadIcon(IDI_ICON_DISCONNECT);
	m_nUSBPort_ID = 0;
}

CComPortDlg::~CComPortDlg()
{
}

void CComPortDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_COMBO_COMPORT, m_combo_usb_port);
	DDX_Control(pDX, IDC_CONNECT2, m_bnt_connect);
}


BEGIN_MESSAGE_MAP(CComPortDlg, CDialogEx)
//	ON_WM_CREATE()
ON_WM_PAINT()
ON_BN_CLICKED(IDC_PORT_OPEN, &CComPortDlg::OnBnClickedPortOpen)
ON_BN_CLICKED(IDC_PORT_CLOSE, &CComPortDlg::OnBnClickedPortClose)
ON_BN_CLICKED(IDC_SCAN_BTN, &CComPortDlg::OnBnClickedScan)
ON_BN_CLICKED(IDC_CONNECT2, &CComPortDlg::OnBnClickedConnect2)
ON_CBN_DROPDOWN(IDC_COMBO_COMPORT, &CComPortDlg::OnDropdownComboComport)
ON_BN_CLICKED(IDC_SCAN_BTN_MODEM, &CComPortDlg::OnBnClickedScanBtnModem)
ON_BN_CLICKED(IDC_SCAN_BTN_APP, &CComPortDlg::OnBnClickedScanBtnApp)
END_MESSAGE_MAP()


// CComPortDlg 메시지 처리기입니다.

BOOL CComPortDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	FlatButtonStyleInit();
	m_nUSBPort_ID = GetPortID();
	if (m_nUSBPort_ID == -1)
	{
		OnBnClickedPortClose();
	}
	return TRUE;  // return TRUE unless you set the focus to a control
				  // 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


int CComPortDlg::GetPortID()
{
	CArray<SSerInfo, SSerInfo&> asi;
	int comport_id = -1;
	int qct_comport_id = -1;
	int skt_comport_id = -1;
	int combo_index = 0;
	int j;
	// Populate the list of serial ports.
	EnumSerialPorts(asi, FALSE);
	int nNum = asi.GetSize();
	CString CStrPort;
	CString CStrData;
	m_combo_usb_port.ResetContent();
	for (j = 0; j < nNum; j++)
	{
		if ((asi[j].strFriendlyName.Find(_T("Android")) != -1) || (asi[j].strFriendlyName.Find(_T("CDMA")) != -1))	//COM Port 이름이 "LG CDMA...(COMx)" 이런것은 USB
		{
			int nDigitPos = asi[j].strFriendlyName.Find(_T("COM")) + 3;
			comport_id = _ttoi(asi[j].strFriendlyName.Mid(nDigitPos)) - 1;
		}
		else if ((asi[j].strFriendlyName.Find(_T("Diag")) != -1))	//COM Port 이름이 "LG CDMA...(COMx)" 이런것은 USB
		{
			int nDigitPos = asi[j].strFriendlyName.Find(_T("COM")) + 3;
			comport_id = _ttoi(asi[j].strFriendlyName.Mid(nDigitPos)) - 1;
		}
		/*
		else if((asi[j].strFriendlyName.Find(_T("LGE CDMA") != -1)||(asi[j].strFriendlyName.Find(_T("LG CDMA USB Modem") != -1))	//COM Port 이름이 "LG CDMA...(COMx)" 이런것은 USB
		{
		int nDigitPos = asi[j].strFriendlyName.Find(_T("COM") + 3;
		comport_id = _ttoi(asi[j].strFriendlyName.Mid(nDigitPos)) - 1;
		}
		else if((asi[j].strFriendlyName.Find(_T("LGE Android Platform USB Serial") != -1))	//COM Port 이름이 "LG CDMA...(COMx)" 이런것은 USB
		{
		int nDigitPos = asi[j].strFriendlyName.Find(_T("COM") + 3;
		comport_id = _ttoi(asi[j].strFriendlyName.Mid(nDigitPos)) - 1;
		}
		else if((asi[j].strFriendlyName.Find(_T("Qualcomm") != -1)||(asi[j].strFriendlyName.Find(_T("QCT") != -1))
		{
		int nDigitPos = asi[j].strFriendlyName.Find(_T("COM") + 3;
		qct_comport_id = _ttoi(asi[j].strFriendlyName.Mid(nDigitPos)) - 1;
		}
		*/
		if (asi[j].strFriendlyName.Find(_T("COM")) != -1)
		{
			int nDigitPos = asi[j].strFriendlyName.Find(_T("COM")) + 3;
			int port_id = _ttoi(asi[j].strFriendlyName.Mid(nDigitPos));
			CStrData.Format(_T("COM%d"), port_id);
			m_combo_usb_port.InsertString(combo_index++, CStrData);
		}

	}

	if (comport_id == -1)
	{
		SSerInfo si;
		if (GetVirtualSerialPort(si))
		{
			int nDigitPos = si.strFriendlyName.Find(_T("COM")) + 3;
			skt_comport_id = _ttoi(si.strFriendlyName.Mid(nDigitPos)) - 1;
			CStrData.Format(_T("COM%d"), skt_comport_id + 1);
			m_combo_usb_port.InsertString(combo_index++, CStrData);
		}

		if (skt_comport_id != -1)
			comport_id = skt_comport_id;
		else if (qct_comport_id != -1)
			comport_id = qct_comport_id;
	}

	m_combo_usb_port.SetCurSel(m_combo_usb_port.GetCount() - 1);
	if (comport_id == -1 && m_combo_usb_port.GetCount() > 0)
	{
		m_combo_usb_port.GetLBText(m_combo_usb_port.GetCurSel(), CStrPort);
		comport_id = _ttoi(CStrPort.Mid(3)) - 1;
	}
	else
	{
		for (j = 0; j < m_combo_usb_port.GetCount(); j++)
		{
			int port_list_id;
			m_combo_usb_port.GetLBText(j, CStrPort);
			port_list_id = _ttoi(CStrPort.Mid(3)) - 1;
			if (comport_id == port_list_id)
			{
				m_combo_usb_port.SetCurSel(j);
				break;
			}
		}
	}
	return comport_id;
}

int CComPortDlg::GetPortID(CComboBox* p_combo_usb_port)
{
	CArray<SSerInfo, SSerInfo&> asi;
	int comport_id = -1;
	int qct_comport_id = -1;
	int skt_comport_id = -1;
	int combo_index = 0;
	int j;
	// Populate the list of serial ports.
	EnumSerialPorts(asi, FALSE);
	int nNum = asi.GetSize();
	CString CStrPort;
	CString CStrData;
	p_combo_usb_port->ResetContent();
	for (j = 0; j < nNum; j++)
	{
		if ((asi[j].strFriendlyName.Find(_T("Android")) != -1) || (asi[j].strFriendlyName.Find(_T("CDMA")) != -1))	//COM Port 이름이 "LG CDMA...(COMx)" 이런것은 USB
		{
			int nDigitPos = asi[j].strFriendlyName.Find(_T("COM")) + 3;
			comport_id = _ttoi(asi[j].strFriendlyName.Mid(nDigitPos)) - 1;
		}
		
		else if((asi[j].strFriendlyName.Find(_T("Diag")) != -1))	//COM Port 이름이 "LG CDMA...(COMx)" 이런것은 USB
		{
			int nDigitPos = asi[j].strFriendlyName.Find(_T("COM")) + 3;
			comport_id = _ttoi(asi[j].strFriendlyName.Mid(nDigitPos)) - 1;
		}
		/*		
		else if((asi[j].strFriendlyName.Find(_T("LGE Android Platform USB Serial") != -1))	//COM Port 이름이 "LG CDMA...(COMx)" 이런것은 USB
		{
		int nDigitPos = asi[j].strFriendlyName.Find(_T("COM") + 3;
		comport_id = _ttoi(asi[j].strFriendlyName.Mid(nDigitPos)) - 1;
		}
		else if((asi[j].strFriendlyName.Find(_T("Qualcomm") != -1)||(asi[j].strFriendlyName.Find(_T("QCT") != -1))
		{
		int nDigitPos = asi[j].strFriendlyName.Find(_T("COM") + 3;
		qct_comport_id = _ttoi(asi[j].strFriendlyName.Mid(nDigitPos)) - 1;
		}
		*/
		if (asi[j].strFriendlyName.Find(_T("COM")) != -1)
		{
			int nDigitPos = asi[j].strFriendlyName.Find(_T("COM")) + 3;
			int port_id = _ttoi(asi[j].strFriendlyName.Mid(nDigitPos));
			CStrData.Format(_T("COM%d"), port_id);
			p_combo_usb_port->InsertString(combo_index++, CStrData);
		}

	}

	if (comport_id == -1)
	{
		SSerInfo si;
		if (GetVirtualSerialPort(si))
		{
			int nDigitPos = si.strFriendlyName.Find(_T("COM")) + 3;
			skt_comport_id = _ttoi(si.strFriendlyName.Mid(nDigitPos)) - 1;
			CStrData.Format(_T("COM%d"), skt_comport_id + 1);
			p_combo_usb_port->InsertString(combo_index++, CStrData);
		}

		if (skt_comport_id != -1)
			comport_id = skt_comport_id;
		else if (qct_comport_id != -1)
			comport_id = qct_comport_id;
	}

	p_combo_usb_port->SetCurSel(p_combo_usb_port->GetCount() - 1);
	if (comport_id == -1 && p_combo_usb_port->GetCount() > 0)
	{
		p_combo_usb_port->GetLBText(p_combo_usb_port->GetCurSel(), CStrPort);
		comport_id = _ttoi(CStrPort.Mid(3)) - 1;
	}
	else
	{
		for (j = 0; j < p_combo_usb_port->GetCount(); j++)
		{
			int port_list_id;
			p_combo_usb_port->GetLBText(j, CStrPort);
			port_list_id = _ttoi(CStrPort.Mid(3)) - 1;
			if (comport_id == port_list_id)
			{
				p_combo_usb_port->SetCurSel(j);
				break;
			}
		}
	}
	return comport_id;
}



void CComPortDlg::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CDialogEx::OnPaint()을(를) 호출하지 마십시오.
	DrawConnectStatus();
}


void CComPortDlg::OnBnClickedPortOpen()
{
	CString CStrPort;
	int CurSelId;

	CurSelId = m_combo_usb_port.GetCurSel();

	m_combo_usb_port.GetLBText(CurSelId, CStrPort);
	m_nUSBPort_ID = atoi(CStrPort.Mid(3)) - 1;

	if (m_nUSBPort_ID >= 0xFFFF || m_nUSBPort_ID < 0)
	{
		AfxMessageBox("Comport Not Selected!!");
		return;
	}


	if (m_Port.m_SerialComm.GetOpenFlag())
	{
		return;
	}


	m_Port.m_SerialComm.SetPort((COMM_PORT)m_nUSBPort_ID);
	m_Port.m_SerialComm.SetBaudRate(38400);
	if (!m_Port.m_SerialComm.Open())
	{
		AfxMessageBox("Comport Open failed. First Close Comport!!");
		return;
	}
	DrawConnectStatus();
	g_event_port.SetEvent();
	CloseDirHandle();
}


void CComPortDlg::OnBnClickedPortClose()
{
	int i, j;
	m_Port.m_SerialComm.Close();
	g_event_port.ResetEvent();
	DrawConnectStatus();
}


void CComPortDlg::OnBnClickedScan()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	g_event_port.SetEvent();
	OnOK();
}


void CComPortDlg::CloseDirHandle()
{
	int dirp;
	int nRet;
	int i;
	dirp = EFS2_DIAG_CLOSEDIR;
	for (i = 1; i <= FS_DIAG_MAX_OPEN_DIRS; i++)
	{
		Request.efs2_req.hdr.command_code = DIAG_SUBSYS_CMD_F;
		Request.efs2_req.hdr.subsys_id = DINAMIC_SELECT_FS;
		Request.efs2_req.hdr.subsys_cmd_code = EFS2_DIAG_CLOSEDIR;
		Request.efs2_req.closedir.dirp = i;
		int pkt_len = sizeof(efs2_diag_closedir_req_type);
		nRet = m_Port.AsyncTxRx(&Request, &Response, pkt_len, 3000, FALSE);
	};

	for ( i = 0; i < FS_DIAG_MAX_FDS; i++)
	{
		Request.efs2_req.hdr.command_code = DIAG_SUBSYS_CMD_F;
		Request.efs2_req.hdr.subsys_id = DINAMIC_SELECT_FS;
		Request.efs2_req.hdr.subsys_cmd_code = EFS2_DIAG_CLOSE;
		Request.efs2_req.close.fd = i;
		int pkt_len = sizeof(efs2_diag_close_req_type);
		nRet = m_Port.AsyncTxRx(&Request, &Response, pkt_len, 3000, FALSE);
	};

}


void CComPortDlg::OnBnClickedConnect2()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString CStrPort;
	int CurSelId;

	CurSelId = m_combo_usb_port.GetCurSel();

	m_combo_usb_port.GetLBText(CurSelId, CStrPort);
	m_nUSBPort_ID = atoi(CStrPort.Mid(3)) - 1;

	if (m_nUSBPort_ID >= 0xFFFF || m_nUSBPort_ID < 0)
	{
		AfxMessageBox("Comport Not Selected!!");
		return;
	}

	if (m_Port.m_SerialComm.GetOpenFlag())
	{
		m_Port.m_SerialComm.Close();
		DrawConnectStatus();
		return;
	}

	m_Port.m_SerialComm.SetPort((COMM_PORT)m_nUSBPort_ID);
	m_Port.m_SerialComm.SetBaudRate(38400);
	if (!m_Port.m_SerialComm.Open())
	{
		AfxMessageBox("Comport Open failed. First Close Comport!!");
		return;
	}
	DrawConnectStatus();

	CloseDirHandle();
}



void CComPortDlg::FlatButtonStyleInit()
{
	m_bnt_connect.OffsetColor(CButtonST::BTNST_COLOR_BK_IN, 30, true);
	m_bnt_connect.SetRounded(true);
//	m_bnt_connect.SetIcon(m_hIconConnect);

}

void CComPortDlg::DrawConnectStatus()
{
	if (m_Port.m_SerialComm.GetOpenFlag())
		m_bnt_connect.SetIcon(m_hIconConnect);
	else
		m_bnt_connect.SetIcon(m_hIconDisconnect);
}


void CComPortDlg::OnDropdownComboComport()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_nUSBPort_ID = GetPortID();
	if (m_nUSBPort_ID == -1)
	{
		OnBnClickedPortClose();
	}
}


void CComPortDlg::OnBnClickedScanBtnModem()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	g_event_port.SetEvent();
	((CMainFrame*)AfxGetMainWnd())->bFS_efs_modem = TRUE;
	OnOK();
}


void CComPortDlg::OnBnClickedScanBtnApp()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	g_event_port.SetEvent();
	((CMainFrame*)AfxGetMainWnd())->bFS_efs_modem = FALSE;
	OnOK();
}
