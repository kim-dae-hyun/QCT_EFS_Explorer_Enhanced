// ProtocolSetDlg.cpp : implementation file
//

#include "stdafx.h"
#include "ProtocolSetDlg.h"
#include "SysUtil.h"


#include "MainFrm.h"

#include "..\Communication\EnumSerial.h"
#include "..\Communication\Port.h"
#include "..\Communication\Diagpkt.h"
#include "..\Communication\Fs_fcntl.h"
#include "..\Communication\lgit_rf_diag.h"
#include "NvDumppingPopup.h"
#include "NvDumpDlg.h"

#define  DINAMIC_SELECT_FS ((CMainFrame*)AfxGetMainWnd())->bFS_efs_modem ? DIAG_SUBSYS_FS_MODEM : DIAG_SUBSYS_FS_ALTERNATE

#define GAP_HIGHT 30

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define CMNV_EFS_ID_LTE_BANDPREF "/nv/item_files/modem/mmode/lte_bandpref"

extern CPort	m_Port;
extern diag_req_type	Request;
extern diag_rsp_type	Response;
SysUtil	SysUtility;
extern CEvent g_PopUpDlgEvent;
extern CEvent g_event_port;

CEdit	m_editDisplay;
CEdit	m_editStatus;
CComboBox mMultiSim;
CComboBox	m_combo_nv_data_type;
int m_pre_nv_data_type;

CProtocolSetDlg* pProtocolSetDlg;

CCriticalSection g_usercancel_cs;

/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// CProtocolSetDlg dialog

CommandButtonEnumType PreActiveGetControlButton = NONE_BUTTON;

UINT ThreadNvDumpingPopup(LPVOID pParam);

typedef struct
{
	data_type_list index;
	char* TypeName;
}NV_Data_Type;

NV_Data_Type NV_Data_Type_Name[]={
	{DATA_TYPE_BIN8,		"BIN8(B)"	},
	{DATA_TYPE_UINT8,		"UINT8(D)"	},
	{DATA_TYPE_INT8,		"INT8(D)"	},
	{DATA_TYPE_BYTE_HEX,	"UINT8(H)"	},
	{DATA_TYPE_BIN16,		"BIN16(B)"	},
	{DATA_TYPE_UINT16,		"UINT16(D)"	},
	{DATA_TYPE_INT16,		"INT16(D)"	},
	{DATA_TYPE_WORD_HEX,	"UINT16(H)"	},
	{DATA_TYPE_BIN32,		"BIN32(B)"	},
	{DATA_TYPE_UINT32,		"UINT32(D)"	},
	{DATA_TYPE_INT32,		"INT32(D)"	},
	{DATA_TYPE_DWORD_HEX,	"UINT32(H)"	},
	{DATA_TYPE_BIN64,		"BIN64(B)"	},
	{DATA_TYPE_UINT64,		"UINT64(D)"	},
	{DATA_TYPE_INT64,		"INT64(D)"	},
	{DATA_TYPE_QWORD_HEX,	"UINT64(H)"	},
	{DATA_TYPE_STRING,		"STRING(S)"	}
};

int NV_Data_Type_Name_Length = sizeof(NV_Data_Type_Name)/sizeof(NV_Data_Type);

typedef enum
{
	EFS_TYPE,
	NV_TYPE
}Enum_ItemType;

typedef enum
{
	OPRT_READ,
	OPRT_WRITE
}Enum_OprtType;

typedef struct
{
	CString ButtonElement;
	int ctrl_id;
	Enum_ItemType ItemType;
	Enum_OprtType opert;
	CString ItemID;
	int Format;
	int Length;
}CustomButtonType;

CustomButtonType CustomButton[] = {

	{ "IDC_CUSTOM101",		IDC_CUSTOM101 },
	{ "IDC_CUSTOM102",		IDC_CUSTOM102 },
	{ "IDC_CUSTOM111",		IDC_CUSTOM111 },
	{ "IDC_CUSTOM112",		IDC_CUSTOM112 },
	{ "IDC_CUSTOM121",		IDC_CUSTOM121 },
	{ "IDC_CUSTOM122",		IDC_CUSTOM122 },
	{ "IDC_CUSTOM131",		IDC_CUSTOM131 },
	{ "IDC_CUSTOM132",		IDC_CUSTOM132 },
	{ "IDC_CUSTOM141",		IDC_CUSTOM141 },
	{ "IDC_CUSTOM142",		IDC_CUSTOM142 },
	{ "IDC_CUSTOM151",		IDC_CUSTOM151 },
	{ "IDC_CUSTOM152",		IDC_CUSTOM152 },
	{ "IDC_CUSTOM161",		IDC_CUSTOM161 },
	{ "IDC_CUSTOM162",		IDC_CUSTOM162 },
	{ "IDC_CUSTOM171",		IDC_CUSTOM171 },
	{ "IDC_CUSTOM172",		IDC_CUSTOM172 },
	{ "IDC_CUSTOM181",		IDC_CUSTOM181 },
	{ "IDC_CUSTOM182",		IDC_CUSTOM182 },
	{ "IDC_CUSTOM191",		IDC_CUSTOM191 },
	{ "IDC_CUSTOM192",		IDC_CUSTOM192 },

	{ "IDC_CUSTOM201",		IDC_CUSTOM201 },
	{ "IDC_CUSTOM202",		IDC_CUSTOM202 },
	{ "IDC_CUSTOM211",		IDC_CUSTOM211 },
	{ "IDC_CUSTOM212",		IDC_CUSTOM212 },
	{ "IDC_CUSTOM221",		IDC_CUSTOM221 },
	{ "IDC_CUSTOM222",		IDC_CUSTOM222 },
	{ "IDC_CUSTOM231",		IDC_CUSTOM231 },
	{ "IDC_CUSTOM232",		IDC_CUSTOM232 },
	{ "IDC_CUSTOM241",		IDC_CUSTOM241 },
	{ "IDC_CUSTOM242",		IDC_CUSTOM242 },
	{ "IDC_CUSTOM251",		IDC_CUSTOM251 },
	{ "IDC_CUSTOM252",		IDC_CUSTOM252 },
	{ "IDC_CUSTOM261",		IDC_CUSTOM261 },
	{ "IDC_CUSTOM262",		IDC_CUSTOM262 },
	{ "IDC_CUSTOM271",		IDC_CUSTOM271 },
	{ "IDC_CUSTOM272",		IDC_CUSTOM272 },
	{ "IDC_CUSTOM281",		IDC_CUSTOM281 },
	{ "IDC_CUSTOM282",		IDC_CUSTOM282 },
	{ "IDC_CUSTOM291",		IDC_CUSTOM291 },
	{ "IDC_CUSTOM292",		IDC_CUSTOM292 }
};

int CustomButton_Length = sizeof(CustomButton) / sizeof(CustomButtonType);



CProtocolSetDlg::CProtocolSetDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CProtocolSetDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CProtocolSetDlg)
	//}}AFX_DATA_INIT
	// Note that LoadIcon does not require a subsequent DestroyIcon in Win32
	m_nv_data = new byte[0xFFFF];
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
	m_hIconConnect = AfxGetApp()->LoadIcon(IDI_ICON_CONNECT);
	m_hIconDisconnect = AfxGetApp()->LoadIcon(IDI_ICON_DISCONNECT);
	StrMsgBox = _T("");
}

CProtocolSetDlg::~CProtocolSetDlg()
{
	delete[] m_nv_data;
}

void CProtocolSetDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CProtocolSetDlg)
	DDX_Control(pDX, IDC_COMBO_USB_PORT, m_combo_usb_port);
	DDX_Control(pDX, IDC_COMBO_NV_DATA_TYPE, m_combo_nv_data_type);
	DDX_Control(pDX, IDC_EDIT_NVITEM_ID, m_edit_nv_id);
	DDX_Control(pDX, IDC_CONNECT, m_btnConnect);
	DDX_Control(pDX, IDC_EDIT_INTERNAL_LOG, m_editDisplay);
	DDX_Control(pDX, IDC_EDIT_STATUS, m_editStatus);
	DDX_Control(pDX, IDC_TAB1, m_TabCtrl);
	//}}AFX_DATA_MAP
	DDX_Control(pDX, IDC_COMBO_MULTI_SIM, mMultiSim);
}

BEGIN_MESSAGE_MAP(CProtocolSetDlg, CDialog)
	//{{AFX_MSG_MAP(CProtocolSetDlg)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_CONNECT, OnConnect)
	ON_BN_CLICKED(IDC_Reset, OnReset)
	ON_WM_CLOSE()
	ON_BN_CLICKED(IDC_BUTTON_GET_NV, OnButtonGetNv)
	ON_BN_CLICKED(IDC_BUTTON_SET_NV, OnButtonSetNv)
	ON_CBN_SELENDOK(IDC_COMBO_NV_DATA_TYPE, OnSelendokComboNvDataType)
	ON_EN_CHANGE(IDC_EDIT_NVITEM_ID, OnChangeEditNvitemId)
	ON_WM_KEYDOWN()
	ON_BN_CLICKED(IDC_Factory, OnFactory)
	//}}AFX_MSG_MAP
	ON_NOTIFY(TCN_SELCHANGE, IDC_TAB1, &CProtocolSetDlg::OnTcnSelchangeTab)
	ON_BN_CLICKED(IDC_BUTTON_DUMP_NV, &CProtocolSetDlg::OnBnClickedButtonDumpNv)
	ON_CBN_DROPDOWN(IDC_COMBO_USB_PORT, &CProtocolSetDlg::OnDropdownComboUsbPort)
	ON_BN_CLICKED(IDC_BUTTON_EDIT_CUSTOM_MENU, &CProtocolSetDlg::OnBnClickedButtonEditCustomMenu)
	ON_BN_CLICKED(IDC_BUTTON_EDIT_NV_ITEM, &CProtocolSetDlg::OnBnClickedButtonEditNvItem)
	ON_MESSAGE(_PORT_WAS_DETACHED_, &CProtocolSetDlg::OnPortWasDetached)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CProtocolSetDlg message handlers


template<class T>
void QSortCArray(T& t, int(__cdecl *compare)(const void *elem1, const void *elem2))
{
	if (t.GetSize() <= 0)
	{
		return;
	}

	qsort(t.GetData(), t.GetSize(), sizeof(t[0]), compare);
}



int CompareNvID(const void *elem1, const void *elem2)
{
	nvim_item_info2_type* p1 = (nvim_item_info2_type*)elem1;
	nvim_item_info2_type* p2 = (nvim_item_info2_type*)elem2;

	if (p1->item_id > p2->item_id) return +1;
	if (p1->item_id < p2->item_id) return -1;

	return 0;
}

BOOL CProtocolSetDlg::OnInitDialog()
{
	int i;
	CDialog::OnInitDialog();
	
	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon
	
	// TODO: Add extra initialization here
	
	m_nUSBPort_ID = 0xFF;
	FlatButtonStyleInit();


	for(i =0; i < NV_Data_Type_Name_Length; i++)
		m_combo_nv_data_type.InsertString(NV_Data_Type_Name[i].index, NV_Data_Type_Name[i].TypeName);

	m_combo_nv_data_type.SetCurSel(3);
	m_pre_nv_data_type = 0;
	m_editDisplay.SetTabStops(11);
	ZeroMemory(m_nv_data, sizeof(m_nv_data));

	pProtocolSetDlg = this;
	CRect rect;
	m_TabCtrl.GetClientRect(&rect);
    	
	m_TabCtrl.InsertItem(0, _T("Basic"));
	m_dlgtab1.Create(IDD_DIALOG_TAB1, &m_TabCtrl);
	m_dlgtab1.SetWindowPos(NULL, 0, GAP_HIGHT, rect.Width() - 1, rect.Height() - GAP_HIGHT-1, SWP_SHOWWINDOW | SWP_NOZORDER);

	m_TabCtrl.InsertItem(1, _T("Custom1"));
	m_dlgtab2.Create(IDD_DIALOG_TAB2, &m_TabCtrl);
	m_dlgtab2.SetWindowPos(NULL, 0, GAP_HIGHT, rect.Width() - 1, rect.Height() - GAP_HIGHT - 1, SWP_HIDEWINDOW | SWP_NOZORDER);

	m_TabCtrl.InsertItem(2, _T("Custom2"));
	m_dlgtab3.Create(IDD_DIALOG_TAB3, &m_TabCtrl);
	m_dlgtab3.SetWindowPos(NULL, 0, GAP_HIGHT, rect.Width() - 1, rect.Height() - GAP_HIGHT - 1, SWP_HIDEWINDOW | SWP_NOZORDER);


	mMultiSim.SetCurSel(0);

	m_TabCtrl.SetCurSel(0);
	m_pPreDlgTab = &m_dlgtab1;
	

	OnRadioUsb();
	UpdateCustomButtonData();
	return TRUE;  // return TRUE  unless you set the focus to a control
}

void CProtocolSetDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
		CDialog::OnSysCommand(nID, lParam);
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CProtocolSetDlg::OnPaint() 
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, (WPARAM) dc.GetSafeHdc(), 0);

		// Center icon in client rectangle
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Draw the icon
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialog::OnPaint();
	}
	DrawConnectStatus();
}

// The system calls this to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CProtocolSetDlg::OnQueryDragIcon()
{
	return (HCURSOR) m_hIcon;
}

void CProtocolSetDlg::OnRadioUsb() 
{
	m_nUSBPort_ID = GetPortID();
	if(m_nUSBPort_ID == -1 )
	{
		m_Port.m_SerialComm.Close();
	}
	
	DrawConnectStatus();
}

void CProtocolSetDlg::OnRadioUart() 
{
	m_nUSBPort_ID = 0;
	m_Port.m_SerialComm.Close();
	m_combo_usb_port.ResetContent();
	DrawConnectStatus();

}


int CProtocolSetDlg::GetPortID()
{
	CArray<SSerInfo,SSerInfo&> asi;
	int comport_id = -1;
	int qct_comport_id = -1;
	int skt_comport_id = -1;
	int combo_index =0;
	int j;
	// Populate the list of serial ports.
	EnumSerialPorts(asi,FALSE);
	int nNum = asi.GetSize();
	CString CStrPort;
	CString CStrData;
	m_combo_usb_port.ResetContent();
	for(j = 0; j  < nNum ; j++)
	{
		if((asi[j].strFriendlyName.Find(_T("Android")) != -1)||(asi[j].strFriendlyName.Find(_T("CDMA")) != -1))	//COM Port 이름이 "LG CDMA...(COMx)" 이런것은 USB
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
		if(asi[j].strFriendlyName.Find(_T("COM")) != -1)
		{
			int nDigitPos = asi[j].strFriendlyName.Find(_T("COM")) + 3;
			int port_id = _ttoi(asi[j].strFriendlyName.Mid(nDigitPos));
			CStrData.Format(_T("COM%d"), port_id);
			m_combo_usb_port.InsertString(combo_index++, CStrData);
		}

	}

	if(comport_id == -1)
	{
		SSerInfo si;
		if(GetVirtualSerialPort(si))
		{
			int nDigitPos = si.strFriendlyName.Find(_T("COM")) + 3;
			skt_comport_id = _ttoi(si.strFriendlyName.Mid(nDigitPos)) - 1;
			CStrData.Format(_T("COM%d"), skt_comport_id + 1);
			m_combo_usb_port.InsertString(combo_index++, CStrData);
		}

		if(skt_comport_id != -1)
			comport_id = skt_comport_id;
		else if(qct_comport_id != -1)
			comport_id = qct_comport_id;
	}

	m_combo_usb_port.SetCurSel(m_combo_usb_port.GetCount() -1);
	if(comport_id == -1 && m_combo_usb_port.GetCount() > 0)
	{
		m_combo_usb_port.GetLBText(m_combo_usb_port.GetCurSel(), CStrPort);
		comport_id = _ttoi(CStrPort.Mid(3)) -1;
	}
	else
	{
		for( j = 0; j < m_combo_usb_port.GetCount(); j++)
		{
			int port_list_id;
			m_combo_usb_port.GetLBText(j, CStrPort);
			port_list_id = _ttoi(CStrPort.Mid(3)) -1;
			if(	comport_id == port_list_id)
			{
				m_combo_usb_port.SetCurSel(j);
				break;
			}
		}
	}
	return comport_id;
}

void CProtocolSetDlg::OnDisconnect()
{
//	StrMsgBox.LoadString("Port was closed!");
	m_Port.m_SerialComm.Close();
	m_editStatus.SetWindowText("Port was closed!");
	DrawConnectStatus();

//	for( i= 0; i< num_Setbutton; i++)
		//GetDlgItem(ControlSetbuttonarrary[i])->EnableWindow(false);
	//for( j= 0; j< num_Getbutton; j++)
		//GetDlgItem(ControlGetbuttonarrary[j])->EnableWindow(false);

}




void CProtocolSetDlg::OnReset() 
{
	((CMainFrame*)AfxGetMainWnd())->OnButtonReset();
	DrawConnectStatus();
}

void CProtocolSetDlg::FlatButtonStyleInit()
{
	m_btnConnect.OffsetColor(CButtonST::BTNST_COLOR_BK_IN, 30, true);
	m_btnConnect.SetRounded(true);
	m_btnConnect.SetIcon(m_hIconConnect);
}

void CProtocolSetDlg::DrawConnectStatus()
{
	if (m_Port.m_SerialComm.GetOpenFlag())
	{
		g_event_port.SetEvent();
		m_btnConnect.SetIcon(m_hIconConnect);
	}
	else
		m_btnConnect.SetIcon(m_hIconDisconnect);
}




bool CProtocolSetDlg::bubble_sort_long(unsigned long data[], int n)
{
	int i, j, s;
	unsigned long t;
	for( i=0 ; i <n-1; i++)
	{
		s=1;
		for(j=1;j<n-i;j++)
		{
			if(data[j-1] >data[j])
			{
				t=data[j-1];
				data[j-1]=data[j];
				data[j]=t;
				s=0;
			}
			if(data[j-1] == data[j])
				return false;
		}
		if(s==1)break;
	}
	return true;
}

bool CProtocolSetDlg::bubble_sort_short(unsigned short data[], int n)
{
	int i, j, s;
	short t;
	for( i=0 ; i <n-1; i++)
	{
		s=1;
		for(j=1;j<n-i;j++)
		{
			if(data[j-1] >data[j])
			{
				t=data[j-1];
				data[j-1]=data[j];
				data[j]=t;
				s=0;
			}
			if(data[j-1] == data[j])
				return false;
		}
		if(s==1)break;
	}
	return true;
}




void CProtocolSetDlg::UpdateControlButton(int idc_number)
{
	//for(i=0; i< num_Setbutton; i++)
	{
	//	if(idc_number == ControlSetbuttonarrary[i])
		//	GetDlgItem(ControlSetbuttonarrary[i])->EnableWindow(true);
		//else
			//GetDlgItem(ControlSetbuttonarrary[i])->EnableWindow(false);
	}
}

void CProtocolSetDlg::OnClose() 
{
	// TODO: Add your message handler code here and/or call default
	//m_Port.m_SerialComm.Close();
	CDialog::OnClose();
}

void CProtocolSetDlg::OnButtonGetNv() 
{
	int nRet = 0;
	CString CStrData, CStrTemp;
	byte *data_ptr;
	int length;

	nvim_item_info2_type* pNvim_Item;
	nvim_item_info2_type searchNvItem;
	if(!m_Port.m_SerialComm.GetOpenFlag())
	{
		m_Port.m_SerialComm.DispError();
		return;
	}

	m_editStatus.SetWindowText("");

	if(m_edit_nv_id.GetWindowTextLength() == 0)
	{
		AfxMessageBox(_T("NV ID Not Yet Set !!"));
		m_editStatus.SetWindowText(_T("First NV ID Set!"));
		return;
	}
	ZeroMemory(&Request, sizeof(diag_req_type));
	ZeroMemory(&Response, sizeof(diag_rsp_type));

	
	m_edit_nv_id.GetWindowText(CStrData);

	Request.subsys_cmd_req.hdr.command_code = DIAG_SUBSYS_CMD_F;
	Request.subsys_cmd_req.hdr.subsys_id = DIAG_SUBSYS_NV;
	Request.subsys_cmd_req.hdr.subsys_cmd_code = DIAG_SUBSYS_NV_READ_EXT_F;;
	Request.subsys_cmd_req.cmd.nv_read.context = mMultiSim.GetCurSel();

	Request.subsys_cmd_req.cmd.nv_read.item = _ttoi(CStrData);;
	if (Request.subsys_cmd_req.cmd.nv_read.item > 0xFFFF)
	{
		AfxMessageBox("NV Id is not availabel(0~65535)!", MB_ICONWARNING);
		return;
	}

	searchNvItem.item_id = Request.subsys_cmd_req.cmd.nv_read.item;

	pNvim_Item = (nvim_item_info2_type*)bsearch(&searchNvItem, nvim_item_info2_table.GetData(), nvim_item_info2_table.GetSize(), sizeof(nvim_item_info2_table[0]), CompareNvID);
	if (pNvim_Item != NULL)
		length = pNvim_Item->item_size;
	else
		length = sizeof(Response.subsys_cmd_rsp.cmd.nv_read.item_data);

	nRet = m_Port.AsyncTxRx(&Request, &Response, sizeof(DIAG_SUBSYS_CMD_F_REQ_TYPE), 1000, FALSE);

	data_ptr = (byte*)&Response.subsys_cmd_rsp.cmd.nv_read.item_data;
	
	if (nRet != RX_ACK || Response.cmd_code != DIAG_SUBSYS_CMD_F)
	{
		m_editStatus.SetWindowText(_T("Receive Packet Fail"));
		AfxMessageBox(_T("Receive Packet Fail"));
		return;
	}

	bool read_success = false;

	if (Response.subsys_cmd_rsp.cmd.nv_read.nv_stat == NV_NOTACTIVE_S)
	{
		memset(data_ptr, 0x00, sizeof(Response.nv_read.item_data));
		m_editStatus.SetWindowText(_T("NV Item NOTACTIVE Stauts"));
		AfxMessageBox(_T("NV Item is not Active status"));
	}
	else if (Response.subsys_cmd_rsp.cmd.nv_read.nv_stat == NV_DONE_S)
	{
		ZeroMemory(pProtocolSetDlg->m_nv_data, sizeof(pProtocolSetDlg->m_nv_data));
		memcpy(pProtocolSetDlg->m_nv_data, data_ptr, length);
		pProtocolSetDlg->m_nv_data_length = length;
		m_editStatus.SetWindowText(_T("Received Packet Success!!"));
		read_success = true;
	}
	else
	{
		memset(data_ptr, 0x00, sizeof(Response.nv_read.item_data));
		m_editStatus.SetWindowText(_T("Received Packet Failed!!"));
	}
	
	if (read_success)
	{
		if (length != 0)
			CStrData = ConvertDataFormat2String(m_combo_nv_data_type.GetCurSel(), pProtocolSetDlg->m_nv_data, length);
		else
			CStrData = ConvertDataFormat2String(m_combo_nv_data_type.GetCurSel(), pProtocolSetDlg->m_nv_data, sizeof(Response.nv_read.item_data));
		m_editDisplay.SetWindowText(CStrData);
		PreActiveGetControlButton = GET_NV_BUTTON;
	}
}

void CProtocolSetDlg::OnButtonSetNv() 
{
	int nRet = 0;
	CString CStrData, CStrTemp;
	int length;
	nvim_item_info2_type* pNvim_Item;
	nvim_item_info2_type searchNvItem;
	if(!m_Port.m_SerialComm.GetOpenFlag())
	{
		m_Port.m_SerialComm.DispError();
		return;
	}	

	m_editStatus.SetWindowText("");

	if(m_editDisplay.GetWindowTextLength() == 0  ||  m_editDisplay.GetWindowTextLength() == 0) {
		AfxMessageBox(_T("NV ID or NV Value Not Yet Set!!"));
		return;
	}

	if(PreActiveGetControlButton != GET_NV_BUTTON)
	{
		m_editStatus.SetWindowText(_T("First read NV and then modify it"));
		AfxMessageBox(_T("First Get item and then modify it!"));
		return;
	}
	

	ZeroMemory(&Request, sizeof(diag_req_type));
	ZeroMemory(&Response, sizeof(diag_rsp_type));

	Request.subsys_cmd_req.hdr.command_code = DIAG_SUBSYS_CMD_F;
	Request.subsys_cmd_req.hdr.subsys_id = DIAG_SUBSYS_NV;
	Request.subsys_cmd_req.hdr.subsys_cmd_code = DIAG_SUBSYS_NV_WRITE_EXT_F;;
	Request.subsys_cmd_req.cmd.nv_write.context = mMultiSim.GetCurSel();
	
	m_edit_nv_id.GetWindowText(CStrData);
	Request.subsys_cmd_req.cmd.nv_write.item = _ttoi(CStrData);

	if (Request.subsys_cmd_req.cmd.nv_read.item > 0xFFFF)
	{
		AfxMessageBox("NV Id is not availabel(0~65535)!", MB_ICONWARNING);
		return;
	}

	ZeroMemory(pProtocolSetDlg->m_nv_data, sizeof(pProtocolSetDlg->m_nv_data));
	
	searchNvItem.item_id = Request.subsys_cmd_req.cmd.nv_write.item;
	pNvim_Item = (nvim_item_info2_type*)bsearch(&searchNvItem, nvim_item_info2_table.GetData(), nvim_item_info2_table.GetSize(), sizeof(nvim_item_info2_table[0]), CompareNvID);
	if (pNvim_Item != NULL)
		length = pNvim_Item->item_size;
	else
		length = UpdateSetData();

	if (Request.subsys_cmd_req.cmd.nv_write.item < nvim_item_info2_table.GetAt(nvim_item_info2_table.GetCount()-1).item_id)
		length = nvim_item_info2_table[Request.subsys_cmd_req.cmd.nv_write.item].item_size;

	if (length == 0)
	{
		AfxMessageBox("Length is Zero!", MB_ICONWARNING);
		return;
	}

	memcpy((void*)&Request.subsys_cmd_req.cmd.nv_write.item_data, pProtocolSetDlg->m_nv_data, length);
	pProtocolSetDlg->m_nv_data_length = length;


	nRet =m_Port.AsyncTxRx(&Request, &Response, sizeof(DIAG_SUBSYS_CMD_F_REQ_TYPE), 1000, FALSE);


	if (nRet != RX_ACK || Response.cmd_code != DIAG_SUBSYS_CMD_F)
	{
		m_editStatus.SetWindowText(_T("Receive Packet Fail"));
		AfxMessageBox(_T("Receive Packet Fail"));
		return;
	}

	else if(Response.subsys_cmd_rsp.cmd.nv_write.nv_stat == NV_READONLY_S)
	{
		m_editStatus.SetWindowText(_T("NV Item is Read Only"));
		AfxMessageBox(_T("NV Item is Read Only"));
		return;
	}
	else if(Response.subsys_cmd_rsp.cmd.nv_write.nv_stat == NV_DONE_S)
	{
		m_editStatus.SetWindowText(_T("NV Item Wirte Success"));
		AfxMessageBox(_T("NV Item Wirte Success"));
		OnButtonGetNv();
		return;
	}
	else
	{
		OnButtonGetNv();
	}
}
int CProtocolSetDlg::ConvertString2DataFormat()
{
	CString CStrData, CStrTemp;
	int data_len;
	CStrData.Empty();
	char *char_ptr, *short_ptr, *int_ptr, *int64_ptr, *devide_ptr, *pContxtPtr;
	unsigned short *pShortNvData;
	unsigned int *pIntNvData;
	unsigned __int64 *pInt64NvData;

	if (m_editDisplay.GetWindowTextLength() == 0)
	{
		m_pre_nv_data_type = m_combo_nv_data_type.GetCurSel();
		return 0;
	}

	//	m_editDisplay.GetWindowText(CStrData);
	//	CStrData.Replace("\r\n", "");
	//CStrData(pProtocolSetDlg->m_nv_data);
	m_editDisplay.GetWindowTextA(CStrData);
	CStrData.Replace("\r\n", "");

	switch (m_pre_nv_data_type)
	{
	case DATA_TYPE_BIN8:
		data_len = 0;

		char_ptr = LPSTR(LPCTSTR(CStrData));
		devide_ptr = strtok_s(char_ptr, " ", &pContxtPtr);
		if (devide_ptr)
		{
			*(pProtocolSetDlg->m_nv_data + data_len) = (unsigned char)strtol(devide_ptr, NULL, 2);
			data_len++;
		}
		while (devide_ptr != NULL)
		{
			devide_ptr = strtok_s(NULL, " ", &pContxtPtr);
			if (devide_ptr)
			{
				*(pProtocolSetDlg->m_nv_data + data_len) = (unsigned char)strtol(devide_ptr, NULL, 2);
				data_len++;
			}
		}
		break;



	case DATA_TYPE_UINT8:
	case DATA_TYPE_INT8:
		data_len = 0;

		char_ptr = LPSTR(LPCTSTR(CStrData));
		devide_ptr = strtok_s(char_ptr, " ", &pContxtPtr);
		if (devide_ptr)
		{
			*(pProtocolSetDlg->m_nv_data + data_len) = (unsigned char)atoi(devide_ptr);
			data_len++;
		}

		while (devide_ptr != NULL)
		{
			devide_ptr = strtok_s(NULL, " ", &pContxtPtr);
			if (devide_ptr)
			{
				*(pProtocolSetDlg->m_nv_data + data_len) = (unsigned char)atoi(devide_ptr);
				data_len++;
			}
		}
		break;
	case DATA_TYPE_BYTE_HEX:
		data_len = 0;

		char_ptr = LPSTR(LPCTSTR(CStrData));
		devide_ptr = strtok_s(char_ptr, " ", &pContxtPtr);
		if (devide_ptr)
		{
			*(pProtocolSetDlg->m_nv_data + data_len) = (unsigned char)strtol(devide_ptr, NULL, 16);
			data_len++;
		}
		while (devide_ptr != NULL)
		{
			devide_ptr = strtok_s(NULL, " ", &pContxtPtr);
			if (devide_ptr)
			{
				*(pProtocolSetDlg->m_nv_data + data_len) = (unsigned char)strtol(devide_ptr, NULL, 16);
				data_len++;
			}
		}
		break;

	case DATA_TYPE_BIN16:
		pShortNvData = (unsigned short*)pProtocolSetDlg->m_nv_data;
		data_len = 0;

		short_ptr = LPSTR(LPCTSTR(CStrData));
		devide_ptr = strtok_s(short_ptr, " ", &pContxtPtr);
		if (devide_ptr)
			pShortNvData[data_len++] = (unsigned short)strtol(devide_ptr, NULL, 2);
		while (devide_ptr != NULL)
		{
			devide_ptr = strtok_s(NULL, " ", &pContxtPtr);
			if (devide_ptr)
				pShortNvData[data_len++] = (unsigned short)strtol(devide_ptr, NULL, 2);
		}
		data_len *= 2;
		break;


	case DATA_TYPE_UINT16:
	case DATA_TYPE_INT16:
		pShortNvData = (unsigned short*)pProtocolSetDlg->m_nv_data;
		data_len = 0;

		short_ptr = LPSTR(LPCTSTR(CStrData));
		devide_ptr = strtok_s(short_ptr, " ", &pContxtPtr);
		if (devide_ptr)
			pShortNvData[data_len++] = (unsigned short)strtoul(devide_ptr, NULL, 10);
		while (devide_ptr != NULL)
		{
			devide_ptr = strtok_s(NULL, " ", &pContxtPtr);
			if (devide_ptr)
				pShortNvData[data_len++] = (unsigned short)strtoul(devide_ptr, NULL, 10);
		}
		data_len *= 2;
		break;

	case DATA_TYPE_WORD_HEX:
		data_len = 0;
		pShortNvData = (unsigned short*)pProtocolSetDlg->m_nv_data;

		short_ptr = LPSTR(LPCTSTR(CStrData));
		devide_ptr = strtok_s(short_ptr, " ", &pContxtPtr);
		if (devide_ptr)
			pShortNvData[data_len++] = (unsigned short)strtoul(devide_ptr, NULL, 16);
		while (devide_ptr != NULL)
		{
			devide_ptr = strtok_s(NULL, " ", &pContxtPtr);
			if (devide_ptr)
				pShortNvData[data_len++] = (unsigned short)strtoul(devide_ptr, NULL, 16);
		}
		data_len *= 2;
		break;

	case DATA_TYPE_BIN32:
		pIntNvData = (unsigned int*)pProtocolSetDlg->m_nv_data;
		data_len = 0;

		int_ptr = LPSTR(LPCTSTR(CStrData));
		devide_ptr = strtok_s(int_ptr, " ", &pContxtPtr);
		if (devide_ptr)
			pIntNvData[data_len++] = (unsigned short)strtoul(devide_ptr, NULL, 16);
		while (devide_ptr != NULL)
		{
			devide_ptr = strtok_s(NULL, " ", &pContxtPtr);
			if (devide_ptr)
				pIntNvData[data_len++] = (unsigned short)strtoul(devide_ptr, NULL, 16);
		}
		data_len *= 4;
		break;


	case DATA_TYPE_UINT32:
	case DATA_TYPE_INT32:
		data_len = 0;
		pIntNvData = (unsigned int*)pProtocolSetDlg->m_nv_data;

		int_ptr = LPSTR(LPCTSTR(CStrData));
		devide_ptr = strtok_s(int_ptr, " ", &pContxtPtr);
		if (devide_ptr)
			pIntNvData[data_len++] = (unsigned int)strtoul(devide_ptr, NULL, 10);
		while (devide_ptr != NULL)
		{
			devide_ptr = strtok_s(NULL, " ", &pContxtPtr);
			if (devide_ptr)
				pIntNvData[data_len++] = (unsigned int)strtoul(devide_ptr, NULL, 10);
		}
		data_len *= 4;
		break;
	case DATA_TYPE_DWORD_HEX:
		data_len = 0;
		pIntNvData = (unsigned int*)pProtocolSetDlg->m_nv_data;

		int_ptr = LPSTR(LPCTSTR(CStrData));
		devide_ptr = strtok_s(int_ptr, " ", &pContxtPtr);
		if (devide_ptr)
			pIntNvData[data_len++] = (unsigned int)strtoul(devide_ptr, NULL, 16);
		while (devide_ptr != NULL)
		{
			devide_ptr = strtok_s(NULL, " ", &pContxtPtr);
			if (devide_ptr)
				pIntNvData[data_len++] = (unsigned int)strtoul(devide_ptr, NULL, 16);
		}
		data_len *= 4;
		break;

	case DATA_TYPE_BIN64:
		data_len = 0;
		pInt64NvData = (unsigned __int64*)pProtocolSetDlg->m_nv_data;

		int64_ptr = LPSTR(LPCTSTR(CStrData));
		devide_ptr = strtok_s(int64_ptr, " ", &pContxtPtr);
		if (devide_ptr)
			pInt64NvData[data_len++] = (unsigned __int64)_strtoui64(devide_ptr, NULL, 2);

		while (devide_ptr != NULL)
		{
			devide_ptr = strtok_s(NULL, " ", &pContxtPtr);
			if (devide_ptr)
				pInt64NvData[data_len++] = (unsigned __int64)_strtoui64(devide_ptr, NULL, 2);
		}
		data_len *= 8;
		break;

	case DATA_TYPE_UINT64:
	case DATA_TYPE_INT64:
		data_len = 0;
		pInt64NvData = (unsigned __int64*)pProtocolSetDlg->m_nv_data;

		int64_ptr = LPSTR(LPCTSTR(CStrData));
		devide_ptr = strtok_s(int64_ptr, " ", &pContxtPtr);
		if (devide_ptr)
			pInt64NvData[data_len++] = (unsigned __int64)_strtoui64(devide_ptr, NULL, 10);

		while (devide_ptr != NULL)
		{
			devide_ptr = strtok_s(NULL, " ", &pContxtPtr);
			if (devide_ptr)
				pInt64NvData[data_len++] = (unsigned __int64)_strtoui64(devide_ptr, NULL, 10);
		}
		data_len *= 8;
		break;

	case DATA_TYPE_QWORD_HEX:
		data_len = 0;
		pInt64NvData = (unsigned __int64*)pProtocolSetDlg->m_nv_data;

		int64_ptr = LPSTR(LPCTSTR(CStrData));
		devide_ptr = strtok_s(int64_ptr, " ", &pContxtPtr);
		if (devide_ptr)
			pInt64NvData[data_len++] = (unsigned __int64)_strtoui64(devide_ptr, NULL, 16);

		while (devide_ptr != NULL)
		{
			devide_ptr = strtok_s(NULL, " ", &pContxtPtr);
			if (devide_ptr)
				pInt64NvData[data_len++] = (unsigned __int64)_strtoui64(devide_ptr, NULL, 16);
		}
		data_len *= 8;
		break;

	case DATA_TYPE_STRING:
		memcpy(pProtocolSetDlg->m_nv_data, LPSTR(LPCTSTR(CStrData)), CStrData.GetLength());
		pProtocolSetDlg->m_nv_data_length = CStrData.GetLength();
		data_len = CStrData.GetLength();
		break;
	}
	return data_len;
}


int CProtocolSetDlg::UpdateSetData() 
{
	CString CStrData;
	int data_len;
	data_len = ConvertString2DataFormat();

	CStrData = ConvertDataFormat2String(m_combo_nv_data_type.GetCurSel(), pProtocolSetDlg->m_nv_data, data_len);
	m_editDisplay.SetWindowText(CStrData);
	m_pre_nv_data_type = m_combo_nv_data_type.GetCurSel();
	return data_len;
}

void CProtocolSetDlg::OnSelendokComboNvDataType() 
{
	CString CStrData, CStrTemp;
	CStrData.Empty();

	if ((PreActiveGetControlButton < IDC_CUSTOM111) || (PreActiveGetControlButton > IDC_BUTTON_SET_NV))
	 return;

	if(m_editDisplay.GetWindowTextLength() == 0 && m_pre_nv_data_type != DATA_TYPE_STRING)
	{
		m_pre_nv_data_type = m_combo_nv_data_type.GetCurSel();
		return;
	}

	CStrData = ConvertDataFormat2String(m_combo_nv_data_type.GetCurSel(), pProtocolSetDlg->m_nv_data, pProtocolSetDlg->m_nv_data_length);
	m_editDisplay.SetWindowTextA(CStrData);

	m_pre_nv_data_type = m_combo_nv_data_type.GetCurSel();
}

void CProtocolSetDlg::OnChangeEditNvitemId() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
	if(m_edit_nv_id.GetWindowTextLength() == 0)
	{
		UpdateControlButton(-1);
		return;
	}
	else
	{
//		UpdateControlButton(IDC_BUTTON_SET_NV);
	}
}

BOOL CProtocolSetDlg::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	if (pMsg->message == WM_KEYDOWN && pMsg->wParam == VK_RETURN)
	{
		if (GetFocus() == GetDlgItem(IDC_EDIT_NVITEM_ID))
			OnButtonGetNv();
		return TRUE;
	}
	
	return CDialog::PreTranslateMessage(pMsg);
}

CString CProtocolSetDlg::ConvertDataFormat2String(int data_type, byte* source, int length)
{
	CString CStrTemp;
	CString CStrTarget;
	int i, j;
	char* signed8_nv_data_ptr;
	unsigned char* unsigned8_nv_data_ptr;
	short* signed16_nv_data_ptr;
	unsigned short* unsigned16_nv_data_ptr;
	int* signed32_nv_data_ptr;
	unsigned int* unsigned32_nv_data_ptr;
	__int64 * signed64_nv_data_ptr;
	unsigned __int64 * unsigned64_nv_data_ptr;

	CStrTarget.Empty();

	m_combo_nv_data_type.SetCurSel(data_type);
	m_pre_nv_data_type = m_combo_nv_data_type.GetCurSel();

	switch (data_type)
	{
	case DATA_TYPE_BIN8:
		unsigned8_nv_data_ptr = (unsigned char*)source;
		for (i = 0; i< length; i++)
		{
			for (j = 0; j < 8; j++)
			{
				if (*(unsigned8_nv_data_ptr + i) & (0x80 >> j))
					CStrTarget += "1";
				else
					CStrTarget += "0";
			}
			CStrTarget += " ";
		}
		break;

	case DATA_TYPE_UINT8:
		unsigned8_nv_data_ptr = (unsigned char*)source;
		for (i = 0; i< length; i++)
		{
			CStrTemp.Format(_T("%u "), *(unsigned8_nv_data_ptr + i));
			CStrTarget += CStrTemp;
		}
		break;

	case DATA_TYPE_INT8:
		signed8_nv_data_ptr = (char*)source;
		for (i = 0; i< length; i++)
		{
			CStrTemp.Format(_T("%d "), *(signed8_nv_data_ptr + i));
			CStrTarget += CStrTemp;
		}
		break;

	case DATA_TYPE_BYTE_HEX:
		unsigned8_nv_data_ptr = (unsigned char*)source;
		for (i = 0; i< length; i++)
		{
			CStrTemp.Format(_T("%02X "), *(unsigned8_nv_data_ptr + i));
			CStrTarget += CStrTemp;
		}
		break;

	case DATA_TYPE_BIN16:
		unsigned16_nv_data_ptr = (unsigned short*)source;
		for (i = 0; i< length; i++)
		{
			for (j = 0; j < 16; j++)
			{
				if (*(unsigned16_nv_data_ptr + i) & (0x8000 >> j))
					CStrTarget += "1";
				else
					CStrTarget += "0";
			}
			CStrTarget += " ";
		}
		break;

	case DATA_TYPE_UINT16:
		unsigned16_nv_data_ptr = (unsigned short*)source;
		for (i = 0; i< length / 2; i++)
		{
			CStrTemp.Format(_T("%d "), *(unsigned16_nv_data_ptr + i));
			CStrTarget += CStrTemp;
		}
		break;

	case DATA_TYPE_INT16:
		signed16_nv_data_ptr = (short*)source;
		for (i = 0; i< length / 2; i++)
		{
			CStrTemp.Format(_T("%d "), *(signed16_nv_data_ptr + i));
			CStrTarget += CStrTemp;
		}
		break;

	case DATA_TYPE_WORD_HEX:
		unsigned16_nv_data_ptr = (unsigned short*)source;
		for (i = 0; i< length / 2; i++)
		{
			CStrTemp.Format(_T("%04X "), *(unsigned16_nv_data_ptr + i));
			CStrTarget += CStrTemp;
		}
		break;

	case DATA_TYPE_BIN32:
		unsigned32_nv_data_ptr = (unsigned int*)source;
		for (i = 0; i< length; i++)
		{
			for (j = 0; j < 32; j++)
			{
				if (*(unsigned32_nv_data_ptr + i) & (0x80000000 >> j))
					CStrTarget += "1";
				else
					CStrTarget += "0";
			}
			CStrTarget += " ";
		}
		break;

	case DATA_TYPE_UINT32:
		unsigned32_nv_data_ptr = (unsigned int*)source;
		for (i = 0; i< length / 4; i++)
		{
			CStrTemp.Format(_T("%u "), *(unsigned32_nv_data_ptr + i));
			CStrTarget += CStrTemp;
		}
		break;

	case DATA_TYPE_INT32:
		signed32_nv_data_ptr = (int*)source;
		for (i = 0; i< length / 4; i++)
		{
			CStrTemp.Format(_T("%d "), *(signed32_nv_data_ptr + i));
			CStrTarget += CStrTemp;
		}
		break;

	case DATA_TYPE_DWORD_HEX:
		unsigned32_nv_data_ptr = (unsigned int*)source;
		for (i = 0; i< length / 4; i++)
		{
			CStrTemp.Format(_T("%08X "), *(unsigned32_nv_data_ptr + i));
			CStrTarget += CStrTemp;
		}
		break;

	case DATA_TYPE_BIN64:
		unsigned64_nv_data_ptr = (unsigned __int64*)source;
		for (i = 0; i< length; i++)
		{
			for (j = 0; j < 64; j++)
			{
				if (*(unsigned64_nv_data_ptr + i) & (0x8000000000000000 >> j))
					CStrTarget += "1";
				else
					CStrTarget += "0";
			}
			CStrTarget += " ";
		}
		break;

	case DATA_TYPE_UINT64:
		unsigned64_nv_data_ptr = (unsigned __int64*)source;
		for (i = 0; i< length / 8; i++)
		{
			CStrTemp.Format(_T("%llu "), *(unsigned64_nv_data_ptr + i));
			CStrTarget += CStrTemp;
		}
		break;

	case DATA_TYPE_INT64:
		signed64_nv_data_ptr = (__int64*)source;
		for (i = 0; i< length / 8; i++)
		{
			CStrTemp.Format(_T("%lld "), *(signed64_nv_data_ptr + i));
			CStrTarget += CStrTemp;
		}
		break;

	case DATA_TYPE_QWORD_HEX:
		unsigned64_nv_data_ptr = (unsigned __int64*)source;
		for (i = 0; i< length / 8; i++)
		{
			CStrTemp.Format(_T("%016llX "), *(unsigned64_nv_data_ptr + i));
			CStrTarget += CStrTemp;
		}
		break;

	case DATA_TYPE_STRING:
		CStrTemp.Format(_T("%s"), source);
		CStrTarget += CStrTemp;
		break;
	}
	return CStrTarget;
}

void CProtocolSetDlg::OnFactory() 
{
	// TODO: Add your control notification handler code here
	((CMainFrame*)AfxGetMainWnd())->OnButtonReset();

	DrawConnectStatus();
}

void CProtocolSetDlg::OnTcnSelchangeTab(NMHDR *pNMHDR, LRESULT *pResult)
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int iSelect = m_TabCtrl.GetCurSel();
	if (m_pPreDlgTab != NULL)
	{
		m_pPreDlgTab->ShowWindow(SW_HIDE);
		m_pPreDlgTab = NULL;
	}
	
	switch (iSelect)
	{
	case 0:
		m_dlgtab1.ShowWindow(SW_SHOW);
		m_pPreDlgTab = &m_dlgtab1;
		break;

	case 1:
		m_dlgtab2.ShowWindow(SW_SHOW);
		m_pPreDlgTab = &m_dlgtab2;
		break;
	
	case 2:
		m_dlgtab3.ShowWindow(SW_SHOW);
		m_pPreDlgTab = &m_dlgtab3;
		break;
	}
	*pResult = 0;
}



void CProtocolSetDlg::UpdateCustomButtonData()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	extern CustomButtonType CustomButton[];
	extern int CustomButton_Length;
	tinyxml2::XMLDocument m_xmlDocument;
	tinyxml2::XMLNode *m_pNode;
	tinyxml2::XMLError m_error;
	tinyxml2::XMLElement* m_pElement;
	int index;
	CString CStrTemp;
	CString CStrError;
	CWnd *pWnd;

	m_error = m_xmlDocument.LoadFile("CustomMenu.xml");
	if (m_error == tinyxml2::XML_ERROR_FILE_NOT_FOUND)
	{
		AfxMessageBox("CustomMenu.xml could not be found!");
		return;
	}
	else if (m_error != tinyxml2::XML_SUCCESS)
	{
		AfxMessageBox("CustomMenu.xml could not be parsed!");
		return;
	}

	m_pNode = m_xmlDocument.FirstChild();
	if (m_pNode == NULL)
		return;

	for (index = 0; index < CustomButton_Length; index++)
	{
		m_pElement = m_pNode->FirstChildElement(CustomButton[index].ButtonElement);
		if (m_pElement != NULL)
		{
			pWnd = m_dlgtab2.GetDlgItem(CustomButton[index].ctrl_id);
			if (pWnd == NULL)
				pWnd = m_dlgtab3.GetDlgItem(CustomButton[index].ctrl_id);

			if (pWnd != NULL)
				pWnd->SetWindowText(m_pElement->Attribute("Desc"));

			CStrTemp = m_pElement->Attribute("Oprt");
			CStrTemp = CStrTemp.MakeUpper();
			if (!CStrTemp.Compare("GET"))
				CustomButton[index].opert = OPRT_READ;
			else if (!CStrTemp.Compare("SET"))
				CustomButton[index].opert = OPRT_WRITE;
			else
			{
				CStrError.Format("XML Data is Incorrect! %s", CStrTemp);
				AfxMessageBox(CStrError);
			}

			CStrTemp = m_pElement->Attribute("Item_Type");
			CStrTemp = CStrTemp.MakeUpper();
			if (!CStrTemp.Compare("EFS"))
				CustomButton[index].ItemType = EFS_TYPE;
			else if (!CStrTemp.Compare("NV"))
				CustomButton[index].ItemType = NV_TYPE;
			else
			{
				CStrError.Format("XML Data is Incorrect! %s", CStrTemp);
				AfxMessageBox(CStrError);
			}
			CustomButton[index].ItemID = m_pElement->Attribute("Item_ID");

			CStrTemp = m_pElement->Attribute("Length");
			if (!CStrTemp.IsEmpty())
				CustomButton[index].Length = _ttoi(CStrTemp);
			else
				CustomButton[index].Length = 0;

			CStrTemp = m_pElement->Attribute("Format");
			CStrTemp = CStrTemp.MakeUpper();
			if (!CStrTemp.Compare("BIN8"))
				CustomButton[index].Format = DATA_TYPE_BIN8;
			else if (!CStrTemp.Compare("UINT8"))
				CustomButton[index].Format = DATA_TYPE_UINT8;
			else if (!CStrTemp.Compare("INT8"))
				CustomButton[index].Format = DATA_TYPE_INT8;
			else if (!CStrTemp.Compare("BYTE_HEX"))
				CustomButton[index].Format = DATA_TYPE_BYTE_HEX;
			else if (!CStrTemp.Compare("BIN16"))
				CustomButton[index].Format = DATA_TYPE_BIN16;
			else if (!CStrTemp.Compare("UINT16"))
				CustomButton[index].Format = DATA_TYPE_UINT16;
			else if (!CStrTemp.Compare("INT16"))
				CustomButton[index].Format = DATA_TYPE_INT16;
			else if (!CStrTemp.Compare("WORD_HEX"))
				CustomButton[index].Format = DATA_TYPE_WORD_HEX;
			else if (!CStrTemp.Compare("BIN32"))
				CustomButton[index].Format = DATA_TYPE_BIN32;
			else if (!CStrTemp.Compare("UINT32"))
				CustomButton[index].Format = DATA_TYPE_UINT32;
			else if (!CStrTemp.Compare("INT32"))
				CustomButton[index].Format = DATA_TYPE_INT32;
			else if (!CStrTemp.Compare("DWORD_HEX"))
				CustomButton[index].Format = DATA_TYPE_DWORD_HEX;
			else if (!CStrTemp.Compare("BIN64"))
				CustomButton[index].Format = DATA_TYPE_BIN64;
			else if (!CStrTemp.Compare("UINT64"))
				CustomButton[index].Format = DATA_TYPE_UINT64;
			else if (!CStrTemp.Compare("INT64"))
				CustomButton[index].Format = DATA_TYPE_INT64;
			else if (!CStrTemp.Compare("QWORD_HEX"))
				CustomButton[index].Format = DATA_TYPE_QWORD_HEX;
			else if (!CStrTemp.Compare("STRING"))
				CustomButton[index].Format = DATA_TYPE_STRING;
			else
				CustomButton[index].Format = DATA_TYPE_BYTE_HEX;
		}
	}
	m_pElement = m_pNode->FirstChildElement("EDIT_TOOL");
	if (m_pElement != NULL)
		EditToolName = m_pElement->Attribute("tool");
	else
		EditToolName = "notepad.exe";

}


unsigned int CProtocolSetDlg::OpenFileHander(CString CurPath, unsigned int oflag)
{
	int nRet;
	Request.efs2_req.hdr.command_code = DIAG_SUBSYS_CMD_F;
	Request.efs2_req.hdr.subsys_id = DINAMIC_SELECT_FS;
	Request.efs2_req.hdr.subsys_cmd_code = EFS2_DIAG_OPEN;
	StrCpy(Request.efs2_req.open.path, CurPath);
	Request.efs2_req.open.oflag = oflag;
	Request.efs2_req.open.mode = oflag;
	int pkt_len = FPOS(efs2_diag_open_req_type, path) + CurPath.GetLength()+1; // sizeof(efs2_diag_open_req_type);
	memset(&Response, 0x00, sizeof(diag_rsp_type));

	nRet = m_Port.AsyncTxRx(&Request, &Response, pkt_len, 1000, FALSE);

	if (nRet != RX_ACK || Response.cmd_code != DIAG_SUBSYS_CMD_F)
	{
		//AfxMessageBox("Receive Packet Fail");
		return -1;
	}

	if (Response.efs2_rsp.open.diag_errno != ENOERR)
	{
		//AfxMessageBox("Open Dir was failed");
		return -1;
	}

	return Response.efs2_rsp.open.fd;
}

void CProtocolSetDlg::CloseFileHandle(int fd)
{
	int nRet;
	Request.efs2_req.hdr.command_code = DIAG_SUBSYS_CMD_F;
	Request.efs2_req.hdr.subsys_id = DINAMIC_SELECT_FS;
	Request.efs2_req.hdr.subsys_cmd_code = EFS2_DIAG_CLOSE;
	Request.efs2_req.close.fd = fd;
	int pkt_len = sizeof(efs2_diag_close_req_type);
	nRet = m_Port.AsyncTxRx(&Request, &Response, pkt_len, 1000, FALSE);
}


void CProtocolSetDlg::OnCustomBtnProcess(CommandButtonEnumType button_id)
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int nRet = 0;
	CString Cresult, Ctemp;
	CString CurPath;
	int fd;
	int offset;
	int32 bytes_left;
	int32 req_write_len;
	int buf_len;
	int pkt_len;
	int length;
	CommandButtonEnumType btn_id;
	static CString mPrevItemID = _T("");
	if (!m_Port.m_SerialComm.GetOpenFlag())
	{
		m_Port.m_SerialComm.DispError();
		return;
	}

	m_editStatus.SetWindowText("");
	btn_id = (CommandButtonEnumType)((int)button_id - 21);

	if (CustomButton[btn_id].ItemType == NV_TYPE)
	{
		if (CustomButton[btn_id].opert == OPRT_READ)
		{
			Request.subsys_cmd_req.hdr.command_code = DIAG_SUBSYS_CMD_F;
			Request.subsys_cmd_req.hdr.subsys_id = DIAG_SUBSYS_NV;
			Request.subsys_cmd_req.hdr.subsys_cmd_code = DIAG_SUBSYS_NV_READ_EXT_F;
			Request.subsys_cmd_req.cmd.nv_read.item = _ttoi(CustomButton[btn_id].ItemID);
			Request.subsys_cmd_req.cmd.nv_read.context = mMultiSim.GetCurSel();
			
			ZeroMemory(&Response.subsys_cmd_rsp.cmd.nv_read.item_data, sizeof(Response.subsys_cmd_rsp.cmd.nv_read.item_data));



			nRet = m_Port.AsyncTxRx(&Request, &Response, sizeof(DIAG_SUBSYS_CMD_F_REQ_TYPE), 1000, FALSE);
			if (nRet != RX_ACK || Response.subsys_cmd_rsp.hdr.command_code != DIAG_SUBSYS_CMD_F)
			{
				AfxMessageBox(_T("Receive Packet Fail"));
				return;
			}

			if (Response.subsys_cmd_rsp.cmd.nv_read.nv_stat == NV_DONE_S)
			{
 				mPrevItemID = CustomButton[btn_id].ItemID;
				if ((CustomButton[btn_id].Length <= 0) || CustomButton[btn_id].Length > sizeof(Response.subsys_cmd_rsp.cmd.nv_read))
					length = sizeof(Response.subsys_cmd_rsp.cmd.nv_read);
				else
					length = CustomButton[btn_id].Length;

				ZeroMemory(pProtocolSetDlg->m_nv_data, sizeof(pProtocolSetDlg->m_nv_data));
				memcpy(pProtocolSetDlg->m_nv_data, (unsigned char*)&Response.subsys_cmd_rsp.cmd.nv_read.item_data, length);
				pProtocolSetDlg->m_nv_data_length = length;
				CString Data = CProtocolSetDlg::ConvertDataFormat2String(CustomButton[btn_id].Format, (unsigned char*)&Response.subsys_cmd_rsp.cmd.nv_read.item_data, length);
				m_editDisplay.SetWindowText(Data);
				m_editStatus.SetWindowText(_T("Received Packet Success!!"));
			}
			else if (Response.subsys_cmd_rsp.cmd.nv_read.nv_stat == NV_NOTACTIVE_S)
			{
				Ctemp.Format("The status of NV %d is NOTACTIVE!", Request.subsys_cmd_req.cmd.nv_read.item);
				m_editStatus.SetWindowText(_T("NV Item NOTACTIVE Stauts"));
				AfxMessageBox(Ctemp, MB_ICONWARNING);
			}
			else
			{
				m_editStatus.SetWindowText(_T("Received Packet Failed!!"));
				AfxMessageBox(_T("Receive Packet Fail"));
				return;
			}

		}
		else if (CustomButton[btn_id].opert == OPRT_WRITE)
		{
			if (m_editDisplay.GetWindowTextLength() == 0 || m_editDisplay.GetWindowTextLength() == 0) {
				AfxMessageBox(_T("NV Value Not Yet Set!!"));
				return;
			}

			if (mPrevItemID != CustomButton[btn_id].ItemID)
			{
				int result = AfxMessageBox(_T("Write ID is different with previouse read operation ID?"), MB_ICONWARNING);
				if (result != IDYES)
				{
					m_editStatus.SetWindowText(_T("First read item and then modify it"));
					return;
				}
			}
			if (IDYES != AfxMessageBox(_T("Confirm to set data?"), MB_YESNO))
				return;


			Request.subsys_cmd_req.hdr.command_code = DIAG_SUBSYS_CMD_F; // 0x25, 39
			Request.subsys_cmd_req.hdr.subsys_id = DIAG_SUBSYS_NV;
			Request.subsys_cmd_req.hdr.subsys_cmd_code = DIAG_SUBSYS_NV_WRITE_EXT_F;;
			Request.subsys_cmd_req.cmd.nv_write.item = _ttoi(CustomButton[btn_id].ItemID);
			Request.subsys_cmd_req.cmd.nv_write.context = mMultiSim.GetCurSel();

			CProtocolSetDlg::UpdateSetData();

			nRet = m_Port.AsyncTxRx(&Request, &Response, sizeof(DIAG_SUBSYS_CMD_F_REQ_TYPE), 1000, FALSE);
			if (nRet != RX_ACK || Response.subsys_cmd_rsp.hdr.command_code != DIAG_SUBSYS_CMD_F)
			{
				AfxMessageBox(_T("Receive Packet Fail"));
				return;
			}

			if (Response.subsys_cmd_rsp.cmd.nv_write.nv_stat == NV_DONE_S)
			{
				mPrevItemID = CustomButton[btn_id].ItemID;
				if ((CustomButton[btn_id].Length <= 0) || CustomButton[btn_id].Length > sizeof(Response.subsys_cmd_rsp.cmd.nv_write))
					length = sizeof(Response.subsys_cmd_rsp.cmd.nv_write);
				else
					length = CustomButton[btn_id].Length;
				ZeroMemory(pProtocolSetDlg->m_nv_data,sizeof(pProtocolSetDlg->m_nv_data));
				memcpy(pProtocolSetDlg->m_nv_data, (unsigned char*)&Response.subsys_cmd_rsp.cmd.nv_read.item_data, length);
				pProtocolSetDlg->m_nv_data_length = length;
				CString Data = CProtocolSetDlg::ConvertDataFormat2String(CustomButton[btn_id].Format, (unsigned char*)&Response.subsys_cmd_rsp.cmd.nv_read.item_data, length);
				m_editDisplay.SetWindowText(Data);
				m_editStatus.SetWindowText(_T("Received Packet Success!!"));
			}
			else if (Response.subsys_cmd_rsp.cmd.nv_write.nv_stat == NV_READONLY_S)
			{
				m_editStatus.SetWindowText(_T("NV Item is Read Only"));
				AfxMessageBox(_T("NV Item is Read Only"));
				return;
			}
			else
			{
				m_editStatus.SetWindowText(_T("Received Packet Failed!!"));
				AfxMessageBox(_T("Receive Packet Fail"));
				return;
			}
		}
	}
	else if (CustomButton[btn_id].ItemType == EFS_TYPE)
	{
		if (CustomButton[btn_id].opert == OPRT_READ)
		{
			CurPath = CustomButton[btn_id].ItemID;
			fd = CProtocolSetDlg::OpenFileHander(CurPath, O_RDONLY);
			if (fd == -1)
			{
				Ctemp.Format("File Open Failed, %s may not exist!", CurPath);
				AfxMessageBox(Ctemp);
				return;
			}

			offset = 0;

			m_editDisplay.SetWindowTextA("");
			ZeroMemory(pProtocolSetDlg->m_nv_data, sizeof(pProtocolSetDlg->m_nv_data));
			do {
				Request.efs2_req.hdr.command_code = DIAG_SUBSYS_CMD_F;
				Request.efs2_req.hdr.subsys_id = DINAMIC_SELECT_FS;
				Request.efs2_req.hdr.subsys_cmd_code = EFS2_DIAG_READ;
				Request.efs2_req.read.fd = fd;
				Request.efs2_req.read.offset = offset;
				Request.efs2_req.read.nbyte = FS_DIAG_MAX_READ_REQ;

				int pkt_len = sizeof(efs2_diag_read_req_type);
				memset(&Response, 0x00, sizeof(diag_rsp_type));

				nRet = m_Port.AsyncTxRx(&Request, &Response, pkt_len, 1000, FALSE);

				if (nRet != RX_ACK || Response.cmd_code != DIAG_SUBSYS_CMD_F)
				{
					m_editStatus.SetWindowText(_T("Received Packet Failed!!"));
					AfxMessageBox("Receive Packet Fail", MB_ICONWARNING);
					break;;
				}
				if (Response.efs2_rsp.read.diag_errno == ENOERR && Response.efs2_rsp.read.bytes_read != -1)
				{
					memcpy(pProtocolSetDlg->m_nv_data + offset, Response.efs2_rsp.read.data, Response.efs2_rsp.read.bytes_read);
					pProtocolSetDlg->m_nv_data_length += Response.efs2_rsp.read.bytes_read;
					CString Data = ConvertDataFormat2String(CustomButton[btn_id].Format, (unsigned char*)Response.efs2_rsp.read.data, Response.efs2_rsp.read.bytes_read);
					length = m_editDisplay.GetWindowTextLength();
					m_editDisplay.SetSel(length, length);
					m_editDisplay.ReplaceSel(Data);
				}
				else
				{
					m_editStatus.SetWindowText(_T("Read File was Failed!!"));
					AfxMessageBox("Read File was Failed", MB_ICONWARNING);
					break;;
				}
				offset += Response.efs2_rsp.read.bytes_read;

			} while (Response.efs2_rsp.read.bytes_read >= FS_DIAG_MAX_READ_REQ);

			if (Response.efs2_rsp.read.diag_errno == ENOERR)
			{
				mPrevItemID = CustomButton[btn_id].ItemID;
				m_editStatus.SetWindowText(_T("Received Packet Success!!"));
			}

			CProtocolSetDlg::CloseFileHandle(fd);
		}
		else if (CustomButton[btn_id].opert == OPRT_WRITE)
		{

			if (m_editDisplay.GetWindowTextLength() == 0 || m_editDisplay.GetWindowTextLength() == 0) {
				m_editStatus.SetWindowText(_T("EFS Value Not Yet Set!!"));
				AfxMessageBox(_T("EFS Value Not Yet Set!!"));
				return;
			}

			if (mPrevItemID != CustomButton[btn_id].ItemID)
			{
				int result = AfxMessageBox(_T("Write ID is different with previouse read operation ID!"), MB_ICONWARNING);
				if (result != IDYES)
				{
					m_editStatus.SetWindowText(_T("First read item and then modify it"));
					return;
				}
			}

			if (IDYES != AfxMessageBox(_T("Confirm to set data?"), MB_YESNO))
				return;

			CurPath = CustomButton[btn_id].ItemID;
			fd = CProtocolSetDlg::OpenFileHander(CurPath, O_WRONLY);
			if (fd == -1)
			{
				Ctemp.Format("File Open Failed, %s may not exist!", CurPath);
				m_editStatus.SetWindowText(_T("File Open Failed, %s may not exist!"));
				AfxMessageBox(Ctemp);
				return;
			}

			ZeroMemory(pProtocolSetDlg->m_nv_data, sizeof(pProtocolSetDlg->m_nv_data));

			buf_len = CProtocolSetDlg::UpdateSetData();  //pProtocolSetDlg->m_nv_data 에 값이 Update 됨..

			offset = 0;
			bytes_left = buf_len;
			do {
				Request.efs2_req.hdr.command_code = DIAG_SUBSYS_CMD_F;
				Request.efs2_req.hdr.subsys_id = DINAMIC_SELECT_FS;
				Request.efs2_req.hdr.subsys_cmd_code = EFS2_DIAG_WRITE;
				Request.efs2_req.write.fd = fd;
				Request.efs2_req.write.offset = offset;

				req_write_len = (bytes_left > FS_DIAG_MAX_WRITE_REQ) ? FS_DIAG_MAX_WRITE_REQ : bytes_left;

				memcpy(Request.efs2_req.write.data, pProtocolSetDlg->m_nv_data + offset, req_write_len);
				pProtocolSetDlg->m_nv_data_length += req_write_len;
				pkt_len = req_write_len + FPOS(efs2_diag_write_req_type, data);

				nRet = m_Port.AsyncTxRx(&Request, &Response, pkt_len, 1000, FALSE);

				if (nRet != RX_ACK || Response.cmd_code != DIAG_SUBSYS_CMD_F)
				{
					//	AfxMessageBox("Receive Packet Fail");
					m_editStatus.SetWindowText(_T("Receive Packet Fail"));
					break;
				}
				if (Response.efs2_rsp.write.diag_errno != NOERROR || Response.efs2_rsp.write.bytes_written == -1)
				{
					m_editStatus.SetWindowText(_T("Write File was Failed!"));
					AfxMessageBox("Write File was Failed", MB_ICONWARNING);
					break;;
				}

				offset += Response.efs2_rsp.write.bytes_written;
				bytes_left = buf_len - offset;

			} while (bytes_left > 0);

			CProtocolSetDlg::CloseFileHandle(fd);
			if (Response.efs2_rsp.write.diag_errno == NOERROR && bytes_left == 0)
			{
				mPrevItemID = CustomButton[btn_id].ItemID;
				m_editStatus.SetWindowText(_T("Write Packet Success!!"));
			}
		}

	}

	PreActiveGetControlButton = btn_id;
}

void CProtocolSetDlg::OnBnClickedButtonDumpNv()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int i,j;
	int nRet;
	CFile f;
	CArchive *ar = NULL;
	CString strIndex;
	CString StrTemp;
	BOOL bGetSuccess = FALSE;

	nvim_item_info2_type nvim_item;
	if (!m_Port.m_SerialComm.GetOpenFlag())
	{
		m_Port.m_SerialComm.DispError();
		return;
	}


	CNVDumpDlg dumpnvdlg(this);
	if (IDOK != dumpnvdlg.DoModal())
		return;

	if (NvDumpPcPath.IsEmpty())
	{
		AfxMessageBox("Path is not available!", MB_ICONWARNING);
		return;
	}
	
	if (!GetAndSortNvDataFromXML())
	{
		return;
	}

	::AfxBeginThread(ThreadNvDumpingPopup, this, THREAD_PRIORITY_HIGHEST);
	
	Request.subsys_cmd_req.hdr.command_code = DIAG_SUBSYS_CMD_F;
	Request.subsys_cmd_req.hdr.subsys_id = DIAG_SUBSYS_NV;
	Request.subsys_cmd_req.hdr.subsys_cmd_code = DIAG_SUBSYS_NV_READ_EXT_F;
	Request.subsys_cmd_req.cmd.nv_read.context = mMultiSim.GetCurSel();


	bCanceledByUser = FALSE;
	NvDumpNvID = 0;
	NvDumpPcFileName.Empty();
	
	g_PopUpDlgEvent.Lock();
	::PostMessage(HndNvDumpPopupDlg, _PROGRESS_UPDATE_, 0, 0);


	for (i = 0; i < nvim_item_info2_table.GetCount(); i++)
	{
		g_usercancel_cs.Lock();
		if (bCanceledByUser)
		{
			g_usercancel_cs.Unlock();
			break;
		}
		g_usercancel_cs.Unlock();

		nvim_item = nvim_item_info2_table.GetAt(i);
		if (!nvim_item.is_present)
			continue;

		Request.subsys_cmd_req.cmd.nv_read.item = nvim_item.item_id;
		Request.subsys_cmd_req.cmd.nv_read.context = mMultiSim.GetCurSel();

		if ((nvim_item.array_size == 0) || (bIncludeArrayItem == FALSE))
		{
			Request.subsys_cmd_req.cmd.nv_read.item_data.pref_mode.nam = 0;
			ZeroMemory(&Response.subsys_cmd_rsp.cmd.nv_read.item_data, sizeof(Response.subsys_cmd_rsp.cmd.nv_read.item_data));
			nRet = m_Port.AsyncTxRx(&Request, &Response, sizeof(DIAG_SUBSYS_CMD_F_REQ_TYPE), 1000, TRUE);
			if (nRet != RX_ACK || Response.subsys_cmd_rsp.hdr.command_code != DIAG_SUBSYS_CMD_F)
			{
				//	AfxMessageBox(_T("Receive Packet Fail"));
				//	return;
			}
			else if (Response.subsys_cmd_rsp.cmd.nv_read.nv_stat == NV_DONE_S)
			{
				NvDumpNvID = nvim_item.item_id;
				if (strlen(nvim_item.name) > 0)
					strIndex.Format("%05d(%s)", NvDumpNvID, nvim_item.name);
				else
					strIndex.Format("%05d", NvDumpNvID);

				NvDumpPcFileName = NvDumpPcPath + "\\" + strIndex;

				if (f.Open(NvDumpPcFileName, CFile::modeCreate | CFile::modeWrite))
				{
					if (nvim_item.item_size > 0)
						f.Write((const void*)&Response.subsys_cmd_rsp.cmd.nv_read.item_data, nvim_item.item_size);
					else
						f.Write((const void*)&Response.subsys_cmd_rsp.cmd.nv_read.item_data, sizeof(Response.subsys_cmd_rsp.cmd.nv_read.item_data));
					f.Close();
					bGetSuccess = TRUE;
				}
			}
			else if (Response.subsys_cmd_rsp.cmd.nv_read.nv_stat == NV_NOTACTIVE_S)
			{
				//m_editStatus.SetWindowText(_T("NV Item NOTACTIVE Stauts"));
			}
			else
			{
				//	AfxMessageBox(_T("Receive Packet Fail"));
				//	m_editStatus.SetWindowText(_T("Received Packet Failed!!"));
				//return;
			}
		}//if ((array_size == 0) || (dumpnvdlg.mArrayItem.GetCheck() == FALSE))
		else //arrary_size > 0
		{
			for (j = 0; j < nvim_item.array_size; j++)
			{
				Request.subsys_cmd_req.cmd.nv_read.item_data.pref_mode.nam = j;

				ZeroMemory(&Response.subsys_cmd_rsp.cmd.nv_read.item_data, sizeof(Response.subsys_cmd_rsp.cmd.nv_read.item_data));

				nRet = m_Port.AsyncTxRx(&Request, &Response, sizeof(DIAG_SUBSYS_CMD_F_REQ_TYPE), 1000, FALSE);
				if (nRet != RX_ACK || Response.subsys_cmd_rsp.hdr.command_code != DIAG_SUBSYS_CMD_F)
				{
					//	AfxMessageBox(_T("Receive Packet Fail"));
					//	return;
				}
				else if (Response.subsys_cmd_rsp.cmd.nv_read.nv_stat == NV_DONE_S)
				{
					NvDumpNvID = nvim_item.item_id;
					if (strlen(nvim_item.name) > 0)
						strIndex.Format("%05d_%d(%s)", NvDumpNvID, j, nvim_item.name);
					else
						strIndex.Format("%05d_%d", NvDumpNvID, j);

					NvDumpPcFileName = NvDumpPcPath + "\\" + strIndex;

					if (f.Open(NvDumpPcFileName, CFile::modeCreate | CFile::modeWrite))
					{
						if (nvim_item.item_size > 0)
							f.Write((const void*)&Response.subsys_cmd_rsp.cmd.nv_read.item_data, nvim_item.item_size);
						else
							f.Write((const void*)&Response.subsys_cmd_rsp.cmd.nv_read.item_data, sizeof(Response.subsys_cmd_rsp.cmd.nv_read.item_data));
						f.Close();
						bGetSuccess = TRUE;
					}
				}
				else if (Response.subsys_cmd_rsp.cmd.nv_read.nv_stat == NV_NOTACTIVE_S)
				{
					//m_editStatus.SetWindowText(_T("NV Item NOTACTIVE Stauts"));
				}
				else
				{
					//m_editStatus.SetWindowText(_T("Received Packet Failed!!"));
					//AfxMessageBox(_T("Receive Packet Fail"));
					//return;
				}
			} //j array_size
		}//else //arrary_size > 0
		if (bGetSuccess)
		{
			::PostMessage(HndNvDumpPopupDlg, _PROGRESS_UPDATE_, i, 0);
			bGetSuccess = FALSE;
		}
	}//for (i = 0; i < nvim_item_info2_table.GetCount(); i++)

	::PostMessage(HndNvDumpPopupDlg, _PROGRESS_CLOSE_, 0, 0);

	if(pProtocolSetDlg->bCanceledByUser)
		AfxMessageBox("NV Dump Job was canceled by User!!", MB_ICONERROR);
	else
	{
		//AfxMessageBox("NV Dump Job Finished");
		if (bOpenDumpFolder)
		{
			StrTemp.Format("explorer.exe %s", NvDumpPcPath);
			WinExec(StrTemp, SW_NORMAL);
		}
	}
}



UINT ThreadNvDumpingPopup(LPVOID pParam)
{
	CWnd* pWind = (CWnd*)pParam;
	NvDumppingPopup dlg(pWind);
	dlg.DoModal();
	return 0;
}



BOOL CProtocolSetDlg::GetAndSortNvDataFromXML()
{
	tinyxml2::XMLDocument m_xmlDocument;
	tinyxml2::XMLNode *m_pNode;
	tinyxml2::XMLError m_error;
	tinyxml2::XMLElement* m_pElement;
	CString CStrTemp;
	CString strItemName;

	nvim_item_info2_type nvim_item;
	nvim_item_info2_table.RemoveAll();

	m_error = m_xmlDocument.LoadFile("NvItemData.xml");
	if (m_error == tinyxml2::XML_ERROR_FILE_NOT_FOUND)
	{
		AfxMessageBox("NVItemData.xml could not be found!");
		return FALSE;
	}
	else if (m_error != tinyxml2::XML_SUCCESS)
	{
		AfxMessageBox("NVItemData.xml could not be parsed!");
		return FALSE;
	}
	m_pNode = m_xmlDocument.FirstChild();
	if (m_pNode == NULL)
	{
		AfxMessageBox("NVItemData.xml could not be parsed!");
		return FALSE;
	}
	m_pElement = m_pNode->FirstChildElement("NvItem");
	
	while (m_pElement != NULL){
		CStrTemp = m_pElement->Attribute("is_present");
		nvim_item.is_present = _ttoi(CStrTemp);
		CStrTemp = m_pElement->Attribute("id");
		nvim_item.item_id = _ttoi(CStrTemp);
		CStrTemp = m_pElement->Attribute("ItemSize");
		nvim_item.item_size = _ttoi(CStrTemp);
		CStrTemp = m_pElement->Attribute("array_size");
		nvim_item.array_size = _ttoi(CStrTemp);
		strcpy_s(nvim_item.name, m_pElement->Attribute("name"));

		nvim_item_info2_table.Add(nvim_item);

		m_pElement = m_pElement->NextSiblingElement();
	}
	QSortCArray(nvim_item_info2_table, CompareNvID);
	return TRUE;
}


void CProtocolSetDlg::OnDropdownComboUsbPort()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_nUSBPort_ID = GetPortID();
	if (m_nUSBPort_ID == -1)
	{
		OnDisconnect();
	}
}
void CProtocolSetDlg::OnConnect()
{
	CString CStrPort;
	int CurSelId;

	if (m_Port.m_SerialComm.GetOpenFlag())
	{
		OnDisconnect();
		return;
	}

	if (m_combo_usb_port.GetCount() == 0)
	{
		AfxMessageBox("Port is not selected");
		m_editStatus.SetWindowText("Port is not selected");
		return;
	}

	CurSelId = m_combo_usb_port.GetCurSel();
	if(m_nUSBPort_ID >= 0xFF)
	{
		AfxMessageBox("Port is not selected");
		m_editStatus.SetWindowText("Port is not selected");
		return;
	}

	m_combo_usb_port.GetLBText(CurSelId, CStrPort);
	m_nUSBPort_ID = _ttoi(CStrPort.Mid(3)) -1;

	if(m_Port.m_SerialComm.GetOpenFlag())
	{
		m_editStatus.SetWindowText("Already Opened");
		return;
	}
	

	m_Port.m_SerialComm.SetPort((COMM_PORT)m_nUSBPort_ID);
	m_Port.m_SerialComm.SetBaudRate(38400);
	if (!m_Port.m_SerialComm.Open()) 
	{	
		AfxMessageBox("Port open was failed");
		m_editStatus.SetWindowText("Port open was failed");
		return;
	}

	//AfxMessageBox(_T("Comport Open Success!!");
	m_editStatus.SetWindowText("Comport Open Success!!");
	DrawConnectStatus();

	//for(int j= 0; j< num_Getbutton; j++)
//		GetDlgItem(ControlGetbuttonarrary[j])->EnableWindow(true);

}

void CProtocolSetDlg::OnBnClickedButtonEditCustomMenu()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	//ShellExecute(NULL, "open", "notepad.exe \"NVCustomMenu.xml\"", NULL, NULL, SW_SHOW);
	CString CmdString;
	CmdString.Format("%s CustomMenu.xml", EditToolName);
	WinExec(CmdString, SW_SHOW);
}


void CProtocolSetDlg::OnBnClickedButtonEditNvItem()
{
	// TODO: Add your control notification handler code here
	CString CmdString;
	CmdString.Format("%s NvItemData.xml", EditToolName);
	WinExec(CmdString, SW_SHOW);
}


afx_msg LRESULT CProtocolSetDlg::OnPortWasDetached(WPARAM wParam, LPARAM lParam)
{
	DrawConnectStatus();
	return 0;
}
