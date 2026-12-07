// DlgTab1.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "DlgTab1.h"
#include "afxdialogex.h"
#include "Resource.h"

#include "SysUtil.h"

#include "..\Communication\EnumSerial.h"
#include "..\Communication\Port.h"
#include "..\Communication\PacketProcess.h"

#include "tinyxml2.h"

extern CPort	m_Port;
extern CPacketProcess	m_Packet;

extern diag_req_type	Request;
extern diag_rsp_type	Response;
extern SysUtil			SysUtility;
extern CEdit	m_editDisplay;
extern CEdit	m_editStatus;
extern int PreActiveGetControlButton;
extern CComboBox mMultiSim;
// TAB1 대화 상자입니다.


int ControlSetbuttonarrary[] = { IDC_SET_MODE_PREF,
IDC_SET_NET_SEL_MODE_PREF,
IDC_SET_ACQ_ORDER_PREF,
IDC_SET_SVC_DOMAIN_PREF,
IDC_SET_SECURITY,
IDC_SET_BAND_PREF,
IDC_SET_GCF_FLAG,
IDC_SET_RX_DIVERSITY,
IDC_SET_LTE_BAND,
IDC_BUTTON_SET_NV
};


int num_Setbutton = sizeof(ControlSetbuttonarrary) / sizeof(int);


int ControlGetbuttonarrary[] = { IDC_GET_MODE_PREF,
IDC_GET_NET_SEL_MODE_PREF,
IDC_GET_ACQ_ORDER_PREF,
IDC_GET_SVC_DOMAIN_PREF,
IDC_GET_SECURITY,
IDC_GET_BAND_PREF,
IDC_GET_GCF_FLAG,
IDC_GET_RX_DIVERSITY,
IDC_GET_LTE_BAND,
IDC_BUTTON_GET_NV,
IDC_Reset,
IDC_Factory
};

int num_Getbutton = sizeof(ControlGetbuttonarrary) / sizeof(int);


IMPLEMENT_DYNAMIC(CDlgTab1, CDialogEx)

CDlgTab1::CDlgTab1(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_DIALOG_TAB1, pParent)
{
	int i, j;
//	for( i= 0; i< num_Setbutton; i++)
//		GetDlgItem(ControlSetbuttonarrary[i])->EnableWindow(false);
//	for( j= 0; j< num_Getbutton; j++)
		//GetDlgItem(ControlGetbuttonarrary[j])->EnableWindow(false);

}

CDlgTab1::~CDlgTab1()
{
}

void CDlgTab1::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CDlgTab1, CDialog)
	ON_BN_CLICKED(IDC_GET_MODE_PREF, &CDlgTab1::OnBnClickedGetModePref)
	ON_BN_CLICKED(IDC_SET_MODE_PREF, &CDlgTab1::OnBnClickedSetModePref)
	ON_BN_CLICKED(IDC_GET_ACQ_ORDER_PREF, &CDlgTab1::OnBnClickedGetAcqOrderPref)
	ON_BN_CLICKED(IDC_SET_ACQ_ORDER_PREF, &CDlgTab1::OnBnClickedSetAcqOrderPref)
	ON_BN_CLICKED(IDC_GET_NET_SEL_MODE_PREF, &CDlgTab1::OnBnClickedGetNetSelModePref)
	ON_BN_CLICKED(IDC_SET_NET_SEL_MODE_PREF, &CDlgTab1::OnBnClickedSetNetSelModePref)
	ON_BN_CLICKED(IDC_GET_SVC_DOMAIN_PREF, &CDlgTab1::OnBnClickedGetSvcDomainPref)
	ON_BN_CLICKED(IDC_SET_SVC_DOMAIN_PREF, &CDlgTab1::OnBnClickedSetSvcDomainPref)
	ON_BN_CLICKED(IDC_GET_SECURITY, &CDlgTab1::OnBnClickedGetSecurity)
	ON_BN_CLICKED(IDC_SET_SECURITY, &CDlgTab1::OnBnClickedSetSecurity)
	ON_BN_CLICKED(IDC_GET_BAND_PREF, &CDlgTab1::OnBnClickedGetBandPref)
	ON_BN_CLICKED(IDC_SET_BAND_PREF, &CDlgTab1::OnBnClickedSetBandPref)
	ON_BN_CLICKED(IDC_GET_GCF_FLAG, &CDlgTab1::OnBnClickedGetGcfFlag)
	ON_BN_CLICKED(IDC_SET_GCF_FLAG, &CDlgTab1::OnBnClickedSetGcfFlag)
	ON_BN_CLICKED(IDC_GET_RX_DIVERSITY, &CDlgTab1::OnBnClickedGetRxDiversity)
	ON_BN_CLICKED(IDC_SET_RX_DIVERSITY, &CDlgTab1::OnBnClickedSetRxDiversity)
	ON_BN_CLICKED(IDC_GET_LTE_BAND, &CDlgTab1::OnBnClickedGetLTEBandPref)
	ON_BN_CLICKED(IDC_SET_LTE_BAND, &CDlgTab1::OnBnClickedSetLTEBandPref)
END_MESSAGE_MAP()


// CDlgTab1 메시지 처리기입니다.




void CDlgTab1::OnBnClickedGetModePref()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	int nRet = 0;
	CString Cresult, Ctemp;
	word mode_pref,mode_pref_sub1;
	CFile helpfile;
	int len;
	TCHAR *help_buf;
	
	m_editStatus.SetWindowText("");

	if (!m_Port.m_SerialComm.GetOpenFlag())
	{
		AfxMessageBox(_T("Comport Not Yet Opened. First Connect Comport!"));
		return;
	}

	Request.subsys_cmd_req.hdr.command_code = DIAG_SUBSYS_CMD_F;
	Request.subsys_cmd_req.hdr.subsys_id = DIAG_SUBSYS_NV;
	Request.subsys_cmd_req.hdr.subsys_cmd_code = DIAG_SUBSYS_NV_READ_EXT_F;;

		

	Request.subsys_cmd_req.cmd.nv_read.item = NV_PREF_MODE_I;
	Request.subsys_cmd_req.cmd.nv_read.context = mMultiSim.GetCurSel();
	
	nRet = m_Port.AsyncTxRx(&Request, &Response, sizeof(DIAG_SUBSYS_CMD_F_REQ_TYPE), 3000, FALSE);

	if (nRet != RX_ACK || Response.subsys_cmd_rsp.hdr.command_code != DIAG_SUBSYS_CMD_F)
	{
		m_editStatus.SetWindowText("Receive Packet Fail");
		AfxMessageBox(_T("Receive Packet Fail"));
		return;
	}

	if (Response.subsys_cmd_rsp.cmd.nv_read.nv_stat == NV_DONE_S)
	{
		mode_pref_sub1 = Response.subsys_cmd_rsp.cmd.nv_read.item_data.pref_mode.mode;
		Ctemp.Format(_T("mode_pref_sub%d = %d\r\n"), mMultiSim.GetCurSel(),mode_pref_sub1);
		Cresult += Ctemp;
	}
	else if(Response.subsys_cmd_rsp.cmd.nv_read.nv_stat == NV_NOTACTIVE_S)
	{
		Ctemp.Format(_T("mode_pref_sub%d = NOACTIVE\r\n"), mMultiSim.GetCurSel());
		Cresult += Ctemp;
	}
	else
	{
		m_editStatus.SetWindowText("Receive Packet Fail");
		AfxMessageBox(_T("Receive Packet Fail"));		
		return;
	}

	Ctemp = GetHelpStringFromXml("HELP_PREF_MODE");
	if(Ctemp)
		Cresult += Ctemp;

	m_editStatus.SetWindowText(_T("Received Packet Success!!"));
	m_editDisplay.SetWindowText(Cresult);

	//UpdateControlButton(IDC_SET_MODE_PREF);
	PreActiveGetControlButton = IDC_GET_MODE_PREF;


}





void CDlgTab1::OnBnClickedSetModePref()
{
	int nRet = 0;
	unsigned short mode_pref;
	char *search_ptr, *temp_ptr;

	diag_req_type Request;
	diag_rsp_type Response;
	CString Crequest, Ctemp, Cresult;

	m_editDisplay.GetWindowText(Crequest);

	search_ptr = LPSTR(LPCTSTR(Crequest));

	m_editStatus.SetWindowText("");

	if (PreActiveGetControlButton != IDC_GET_MODE_PREF)
	{
		m_editStatus.SetWindowText(_T("First read NV and then modify it"));
		AfxMessageBox(_T("First Get item and then modify it!"));
		return;
	}
	Ctemp.Format(_T("mode_pref_sub%d ="), mMultiSim.GetCurSel());
	
	search_ptr = strstr(search_ptr, Ctemp);
	if (search_ptr == NULL)
	{
		AfxMessageBox(_T("잘못된 문자열이 있습니다"));
		return;
	}
	search_ptr += strlen(Ctemp);
	temp_ptr = strstr(search_ptr, "\r\n");
	if (temp_ptr == NULL)
	{
		AfxMessageBox(_T("잘못된 문자열이 있습니다"));
		return;
	}
	*temp_ptr = 0;
	*(temp_ptr + 1) = 0;
	mode_pref = atoi(search_ptr);


	Request.subsys_cmd_req.hdr.command_code = DIAG_SUBSYS_CMD_F; // 0x25, 39
	Request.subsys_cmd_req.hdr.subsys_id = DIAG_SUBSYS_NV;
	Request.subsys_cmd_req.hdr.subsys_cmd_code = DIAG_SUBSYS_NV_WRITE_EXT_F;;
	Request.subsys_cmd_req.cmd.nv_write.item = NV_PREF_MODE_I;
	Request.subsys_cmd_req.cmd.nv_write.context = mMultiSim.GetCurSel();
	Request.subsys_cmd_req.cmd.nv_write.item_data.pref_mode.mode = mode_pref;

	nRet = m_Port.AsyncTxRx(&Request, &Response, sizeof(DIAG_SUBSYS_CMD_F_REQ_TYPE), 3000, FALSE);

	if (nRet != RX_ACK || Response.subsys_cmd_rsp.hdr.command_code != DIAG_SUBSYS_CMD_F || Response.subsys_cmd_rsp.cmd.nv_write.nv_stat != NV_DONE_S)
	{
		m_editStatus.SetWindowText(_T("Receive Packet Fail"));
		AfxMessageBox(_T("Receive Packet Fail"));
		return;
	}
	AfxMessageBox(_T("Wirte Complete Succefully !   "));

}


void CDlgTab1::OnBnClickedGetAcqOrderPref()
{
	int nRet = 0;
	CString Cresult, Ctemp;
	word acq_order;
	CFile helpfile;
	int len;
	char *help_buf;

	if (!m_Port.m_SerialComm.GetOpenFlag())
	{
		AfxMessageBox(_T("Comport Not Yet Opened. First Connect Comport!"));
		return;
	}
	m_editStatus.SetWindowText("");

	Request.subsys_cmd_req.hdr.command_code = DIAG_SUBSYS_CMD_F;
	Request.subsys_cmd_req.hdr.subsys_id = DIAG_SUBSYS_NV;
	Request.subsys_cmd_req.hdr.subsys_cmd_code = DIAG_SUBSYS_NV_READ_EXT_F;;

	
	Request.subsys_cmd_req.cmd.nv_read.item = NV_ACQ_ORDER_PREF_I;
	Request.subsys_cmd_req.cmd.nv_read.context = mMultiSim.GetCurSel();

	nRet = m_Port.AsyncTxRx(&Request, &Response, sizeof(DIAG_SUBSYS_CMD_F_REQ_TYPE), 3000, FALSE);

	if (nRet != RX_ACK || Response.subsys_cmd_rsp.hdr.command_code != DIAG_SUBSYS_CMD_F)
	{
		m_editStatus.SetWindowText(_T("Receive Packet Fail"));
		AfxMessageBox(_T("Receive Packet Fail"));
		return;
	}
	if (Response.subsys_cmd_rsp.cmd.nv_read.nv_stat == NV_DONE_S)
	{
		acq_order = Response.subsys_cmd_rsp.cmd.nv_read.item_data.acq_order_pref.acq_order;
		Ctemp.Format(_T("acq_order_sub%d = %d\r\n"), mMultiSim.GetCurSel(), acq_order);
		Cresult += Ctemp;
	}
	else if (Response.subsys_cmd_rsp.cmd.nv_read.nv_stat == NV_NOTACTIVE_S)
	{
		Ctemp.Format(_T("acq_order_sub%d = NOACTIVE\r\n"), mMultiSim.GetCurSel());
		Cresult += Ctemp;
	}
	else
	{
		m_editStatus.SetWindowText("Receive Packet Fail");
		AfxMessageBox(_T("Receive Packet Fail"));
		return;
	}

	Ctemp = GetHelpStringFromXml("HELP_PREF_ACQ");
	if (Ctemp)
		Cresult += Ctemp;


	m_editStatus.SetWindowText(_T("Received Packet Success!!"));
	m_editDisplay.SetWindowText(Cresult);



	//UpdateControlButton(IDC_SET_ACQ_ORDER_PREF);
	PreActiveGetControlButton = IDC_GET_ACQ_ORDER_PREF;

}


void CDlgTab1::OnBnClickedSetAcqOrderPref()
{
	int nRet = 0;
	unsigned short acq_order;
	char *search_ptr, *temp_ptr;

	diag_req_type Request;
	diag_rsp_type Response;
	CString Crequest, Ctemp, Cresult;

	m_editStatus.SetWindowText("");

	if (PreActiveGetControlButton != IDC_GET_ACQ_ORDER_PREF)
	{
		AfxMessageBox(_T("First Get item and then modify it!"));
		m_editStatus.SetWindowText(_T("First read NV and then modify it"));
		return;
	}
	Ctemp.Format(_T("acq_order_sub%d ="), mMultiSim.GetCurSel());

	m_editDisplay.GetWindowText(Crequest);

	search_ptr = LPSTR(LPCTSTR(Crequest));

	search_ptr = strstr(search_ptr, Ctemp);
	if (search_ptr == NULL)
	{
		AfxMessageBox(_T("잘못된 문자열이 있습니다"));
		return;
	}
	search_ptr += strlen(Ctemp);
	temp_ptr = strstr(search_ptr, "\r\n");
	if (temp_ptr == NULL)
	{
		AfxMessageBox(_T("잘못된 문자열이 있습니다"));
		return;
	}
	*temp_ptr = 0;
	*(temp_ptr + 1) = 0;
	acq_order = atoi(search_ptr);

	Request.subsys_cmd_req.hdr.command_code = DIAG_SUBSYS_CMD_F; // 0x25, 39
	Request.subsys_cmd_req.hdr.subsys_id = DIAG_SUBSYS_NV;
	Request.subsys_cmd_req.hdr.subsys_cmd_code = DIAG_SUBSYS_NV_WRITE_EXT_F;;
	Request.subsys_cmd_req.cmd.nv_write.item = NV_ACQ_ORDER_PREF_I;
	Request.subsys_cmd_req.cmd.nv_write.context = mMultiSim.GetCurSel();
	Request.subsys_cmd_req.cmd.nv_write.item_data.acq_order_pref.acq_order = acq_order;


	nRet = m_Port.AsyncTxRx(&Request, &Response, sizeof(DIAG_SUBSYS_CMD_F_REQ_TYPE), 3000, FALSE);

	if (nRet != RX_ACK || Response.subsys_cmd_rsp.hdr.command_code != DIAG_SUBSYS_CMD_F || Response.subsys_cmd_rsp.cmd.nv_write.nv_stat != NV_DONE_S)
	{
		m_editStatus.SetWindowText(_T("Receive Packet Fail"));
		AfxMessageBox(_T("Receive Packet Fail"));
		return;
	}
	AfxMessageBox(_T("Wirte Complete Succefully !   "));
}


void CDlgTab1::OnBnClickedGetNetSelModePref()
{
	int nRet = 0;
	CString Cresult, Ctemp;
	word network_selection_mode;
	CFile helpfile;
	int len;
	char *help_buf;
	if (!m_Port.m_SerialComm.GetOpenFlag())
	{
		AfxMessageBox(_T("Comport Not Yet Opened. First Connect Comport!"));
		return;
	}

	m_editStatus.SetWindowText("");

	Request.subsys_cmd_req.hdr.command_code = DIAG_SUBSYS_CMD_F;
	Request.subsys_cmd_req.hdr.subsys_id = DIAG_SUBSYS_NV;
	Request.subsys_cmd_req.hdr.subsys_cmd_code = DIAG_SUBSYS_NV_READ_EXT_F;;


	Request.subsys_cmd_req.cmd.nv_read.item = NV_NET_SEL_MODE_PREF_I;
	Request.subsys_cmd_req.cmd.nv_read.context = mMultiSim.GetCurSel();

	nRet = m_Port.AsyncTxRx(&Request, &Response, sizeof(DIAG_SUBSYS_CMD_F_REQ_TYPE), 3000, FALSE);

	if (nRet != RX_ACK || Response.subsys_cmd_rsp.hdr.command_code != DIAG_SUBSYS_CMD_F)
	{
		m_editStatus.SetWindowText(_T("Receive Packet Fail"));
		AfxMessageBox(_T("Receive Packet Fail"));
		return;
	}
	if (Response.subsys_cmd_rsp.cmd.nv_read.nv_stat == NV_DONE_S)
	{
		network_selection_mode = Response.subsys_cmd_rsp.cmd.nv_read.item_data.net_sel_mode_pref.net_sel_mode;
		Ctemp.Format(_T("network_selection_mode_sub%d = %d\r\n"), mMultiSim.GetCurSel(), network_selection_mode);
		Cresult += Ctemp;
	}
	else if (Response.subsys_cmd_rsp.cmd.nv_read.nv_stat == NV_NOTACTIVE_S)
	{
		Ctemp.Format(_T("network_selection_mode_sub%d = NOACTIVE\r\n"), mMultiSim.GetCurSel());
		Cresult += Ctemp;
	}
	else
	{
		m_editStatus.SetWindowText("Receive Packet Fail");
		AfxMessageBox(_T("Receive Packet Fail"));
		return;
	}


	Ctemp = GetHelpStringFromXml("HELP_NETSEL_MODE");
	if (Ctemp)
		Cresult += Ctemp;


	m_editStatus.SetWindowText(_T("Received Packet Success!!"));
	m_editDisplay.SetWindowText(Cresult);


	//UpdateControlButton(IDC_SET_NET_SEL_MODE_PREF);
	PreActiveGetControlButton = IDC_GET_NET_SEL_MODE_PREF;

}


void CDlgTab1::OnBnClickedSetNetSelModePref()
{
	int nRet = 0;
	word network_selection_mode;
	char *search_ptr, *temp_ptr, *noactive_ptr;

	diag_req_type Request;
	diag_rsp_type Response;
	CString Crequest, Ctemp, Cresult;

	m_editStatus.SetWindowText("");

	if (PreActiveGetControlButton != IDC_GET_NET_SEL_MODE_PREF)
	{
		m_editStatus.SetWindowText(_T("First read NV and then modify it"));
		AfxMessageBox(_T("First Get item and then modify it!"));
		return;
	}
	Ctemp.Format(_T("network_selection_mode_sub%d ="), mMultiSim.GetCurSel());

	m_editDisplay.GetWindowText(Crequest);

	search_ptr = LPSTR(LPCTSTR(Crequest));

	search_ptr = strstr(search_ptr, Ctemp);
	if (search_ptr == NULL)
	{
		AfxMessageBox(_T("잘못된 문자열이 있습니다"));
		return;
	}
	search_ptr += strlen(Ctemp);
	temp_ptr = strstr(search_ptr, "\r\n");
	if (temp_ptr == NULL)
	{
		AfxMessageBox(_T("잘못된 문자열이 있습니다"));
		return;
	}
	*temp_ptr = 0;
	*(temp_ptr + 1) = 0;
	noactive_ptr = strstr(search_ptr, "NOACTIVE");
	if (noactive_ptr == NULL)
	{
		network_selection_mode = atoi(search_ptr);

		Request.subsys_cmd_req.hdr.command_code = DIAG_SUBSYS_CMD_F;
		Request.subsys_cmd_req.hdr.subsys_id = DIAG_SUBSYS_NV;
		Request.subsys_cmd_req.hdr.subsys_cmd_code = DIAG_SUBSYS_NV_WRITE_EXT_F;;


		Request.subsys_cmd_req.cmd.nv_write.item = NV_NET_SEL_MODE_PREF_I;
		Request.subsys_cmd_req.cmd.nv_write.context = mMultiSim.GetCurSel();

		Request.subsys_cmd_req.cmd.nv_write.item_data.net_sel_mode_pref.net_sel_mode = network_selection_mode;

		nRet = m_Port.AsyncTxRx(&Request, &Response, sizeof(DIAG_SUBSYS_CMD_F_REQ_TYPE), 3000, FALSE);

		if (nRet != RX_ACK || Response.subsys_cmd_rsp.hdr.command_code != DIAG_SUBSYS_CMD_F || Response.subsys_cmd_rsp.cmd.nv_write.nv_stat != NV_DONE_S)
		{
			m_editStatus.SetWindowText(_T("Receive Packet Fail"));
			AfxMessageBox(_T("Receive Packet Fail"));
			return;
		}
	}
	else
	{


	}
	AfxMessageBox(_T("Wirte Complete Succefully !   "));
}


void CDlgTab1::OnBnClickedGetSvcDomainPref()
{
	int nRet = 0;
	CString Cresult, Ctemp;
	word srv_domain;
	CFile helpfile;
	int len;
	char *help_buf;
	if (!m_Port.m_SerialComm.GetOpenFlag())
	{
		AfxMessageBox(_T("Comport Not Yet Opened. First Connect Comport!"));
		return;
	}

	m_editStatus.SetWindowText("");

	Request.subsys_cmd_req.hdr.command_code = DIAG_SUBSYS_CMD_F;
	Request.subsys_cmd_req.hdr.subsys_id = DIAG_SUBSYS_NV;
	Request.subsys_cmd_req.hdr.subsys_cmd_code = DIAG_SUBSYS_NV_READ_EXT_F;;


	Request.subsys_cmd_req.cmd.nv_read.item = NV_SERVICE_DOMAIN_PREF_I;
	Request.subsys_cmd_req.cmd.nv_read.context = mMultiSim.GetCurSel();

	nRet = m_Port.AsyncTxRx(&Request, &Response, sizeof(DIAG_SUBSYS_CMD_F_REQ_TYPE), 3000, FALSE);

	if (nRet != RX_ACK || Response.subsys_cmd_rsp.hdr.command_code != DIAG_SUBSYS_CMD_F)
	{
		m_editStatus.SetWindowText(_T("Receive Packet Fail"));
		AfxMessageBox(_T("Receive Packet Fail"));
		return;
	}
	if (Response.subsys_cmd_rsp.cmd.nv_read.nv_stat == NV_DONE_S)
	{
		srv_domain = Response.subsys_cmd_rsp.cmd.nv_read.item_data.service_domain_pref.srv_domain;
		Ctemp.Format(_T("srv_domain_sub%d = %d\r\n"), mMultiSim.GetCurSel(), srv_domain);
		Cresult += Ctemp;
	}
	else if (Response.subsys_cmd_rsp.cmd.nv_read.nv_stat == NV_NOTACTIVE_S)
	{
		Ctemp.Format(_T("srv_domain_sub%d = NOACTIVE\r\n"), mMultiSim.GetCurSel());
		Cresult += Ctemp;
	}
	else
	{
		m_editStatus.SetWindowText("Receive Packet Fail");
		AfxMessageBox(_T("Receive Packet Fail"));
		return;
	}


	Ctemp = GetHelpStringFromXml("HELP_SRV_DOMAIN");
	if (Ctemp)
		Cresult += Ctemp;

	
	m_editStatus.SetWindowText(_T("Received Packet Success!!"));
	m_editDisplay.SetWindowText(Cresult);


	//UpdateControlButton(IDC_SET_SVC_DOMAIN_PREF);
	PreActiveGetControlButton = IDC_GET_SVC_DOMAIN_PREF;

}


void CDlgTab1::OnBnClickedSetSvcDomainPref()
{
	int nRet = 0;
	word srv_domain;
	char *search_ptr, *temp_ptr,*noactive_ptr;

	diag_req_type Request;
	diag_rsp_type Response;
	CString Crequest, Ctemp, Cresult;

	m_editStatus.SetWindowText("");

	if (PreActiveGetControlButton != IDC_GET_SVC_DOMAIN_PREF)
	{
		m_editStatus.SetWindowText(_T("First read NV and then modify it"));
		AfxMessageBox(_T("First Get item and then modify it!"));
		return;
	}

	Ctemp.Format(_T("srv_domain_sub%d ="), mMultiSim.GetCurSel());

	m_editDisplay.GetWindowText(Crequest);

	search_ptr = LPSTR(LPCTSTR(Crequest));

	search_ptr = strstr(search_ptr, Ctemp);
	if (search_ptr == NULL)
	{
		AfxMessageBox(_T("잘못된 문자열이 있습니다"));
		return;
	}
	search_ptr += strlen(Ctemp);
	temp_ptr = strstr(search_ptr, "\r\n");
	if (temp_ptr == NULL)
	{
		AfxMessageBox(_T("잘못된 문자열이 있습니다"));
		return;
	}
	*temp_ptr = 0;
	*(temp_ptr + 1) = 0;

	noactive_ptr = strstr(search_ptr, "NOACTIVE");
	if (noactive_ptr == NULL)
	{
		srv_domain = atoi(search_ptr);
		Request.subsys_cmd_req.hdr.command_code = DIAG_SUBSYS_CMD_F;
		Request.subsys_cmd_req.hdr.subsys_id = DIAG_SUBSYS_NV;
		Request.subsys_cmd_req.hdr.subsys_cmd_code = DIAG_SUBSYS_NV_WRITE_EXT_F;;


		Request.subsys_cmd_req.cmd.nv_write.item = NV_SERVICE_DOMAIN_PREF_I;
		Request.subsys_cmd_req.cmd.nv_write.context = mMultiSim.GetCurSel();

		Request.subsys_cmd_req.cmd.nv_write.item_data.service_domain_pref.srv_domain = srv_domain;

		nRet = m_Port.AsyncTxRx(&Request, &Response, sizeof(DIAG_SUBSYS_CMD_F_REQ_TYPE), 3000, FALSE);

		if (nRet != RX_ACK || Response.subsys_cmd_rsp.hdr.command_code != DIAG_SUBSYS_CMD_F || Response.subsys_cmd_rsp.cmd.nv_write.nv_stat != NV_DONE_S)
		{
			m_editStatus.SetWindowText(_T("Receive Packet Fail"));
			AfxMessageBox(_T("Receive Packet Fail"));
			return;
		}
	}
	AfxMessageBox(_T("Wirte Complete Succefully !   "));
}


void CDlgTab1::OnBnClickedGetSecurity()
{
	int nRet = 0;
	CString Cresult, Ctemp;
	byte rrc_integrity_enabled;
	byte rrc_ciphering_enabled;
	byte rrc_fake_security_enabled;
	CFile helpfile;
	int len;
	char *help_buf;

	if (!m_Port.m_SerialComm.GetOpenFlag())
	{
		AfxMessageBox(_T("Comport Not Yet Opened. First Connect Comport!"));
		return;
	}

	m_editStatus.SetWindowText("");

	Request.subsys_cmd_req.hdr.command_code = DIAG_SUBSYS_CMD_F;
	Request.subsys_cmd_req.hdr.subsys_id = DIAG_SUBSYS_NV;
	Request.subsys_cmd_req.hdr.subsys_cmd_code = DIAG_SUBSYS_NV_READ_EXT_F;;


	Request.subsys_cmd_req.cmd.nv_read.item = NV_RRC_INTEGRITY_ENABLED_I;
	Request.subsys_cmd_req.cmd.nv_read.context = mMultiSim.GetCurSel();

	nRet = m_Port.AsyncTxRx(&Request, &Response, sizeof(DIAG_SUBSYS_CMD_F_REQ_TYPE), 3000, FALSE);

	if (nRet != RX_ACK || Response.subsys_cmd_rsp.hdr.command_code != DIAG_SUBSYS_CMD_F)
	{
		m_editStatus.SetWindowText(_T("Receive Packet Fail"));
		AfxMessageBox(_T("Receive Packet Fail"));
		return;
	}
	if (Response.subsys_cmd_rsp.cmd.nv_read.nv_stat == NV_DONE_S)
	{
		rrc_integrity_enabled = Response.subsys_cmd_rsp.cmd.nv_read.item_data.rrc_integrity_enabled;
		Ctemp.Format(_T("rrc_integrity_enabled_sub%d = %d\r\n"), mMultiSim.GetCurSel(), rrc_integrity_enabled);
		Cresult += Ctemp;
	}
	else if (Response.subsys_cmd_rsp.cmd.nv_read.nv_stat == NV_NOTACTIVE_S)
	{
		Ctemp.Format(_T("rrc_integrity_enabled_sub%d = NOACTIVE\r\n"), mMultiSim.GetCurSel());
		Cresult += Ctemp;
	}
	else
	{
		m_editStatus.SetWindowText("Receive Packet Fail");
		AfxMessageBox(_T("Receive Packet Fail"));
		return;
	}


	/////////////////////////////////////////////////////////////////////////////////////////////

	Request.subsys_cmd_req.cmd.nv_read.item = NV_RRC_CIPHERING_ENABLED_I;
	Request.subsys_cmd_req.cmd.nv_read.context = mMultiSim.GetCurSel();

	nRet = m_Port.AsyncTxRx(&Request, &Response, sizeof(DIAG_SUBSYS_CMD_F_REQ_TYPE), 3000, FALSE);

	if (nRet != RX_ACK || Response.subsys_cmd_rsp.hdr.command_code != DIAG_SUBSYS_CMD_F)
	{
		m_editStatus.SetWindowText(_T("Receive Packet Fail"));
		AfxMessageBox(_T("Receive Packet Fail"));
		return;
	}
	if (Response.subsys_cmd_rsp.cmd.nv_read.nv_stat == NV_DONE_S)
	{
		rrc_ciphering_enabled = Response.subsys_cmd_rsp.cmd.nv_read.item_data.rrc_ciphering_enabled;
		Ctemp.Format(_T("rrc_ciphering_enabled_sub%d = %d\r\n"), mMultiSim.GetCurSel(), rrc_ciphering_enabled);
		Cresult += Ctemp;
	}
	else if (Response.subsys_cmd_rsp.cmd.nv_read.nv_stat == NV_NOTACTIVE_S)
	{
		Ctemp.Format(_T("rrc_ciphering_enabled_sub%d = NOACTIVE\r\n"), mMultiSim.GetCurSel());
		Cresult += Ctemp;
	}
	else
	{
		m_editStatus.SetWindowText("Receive Packet Fail");
		AfxMessageBox(_T("Receive Packet Fail"));
		return;
	}

	/////////////////////////////////////////////////////////////////////////////////////////////
	Request.subsys_cmd_req.cmd.nv_read.item = NV_RRC_FAKE_SECURITY_ENABLED_I;
	Request.subsys_cmd_req.cmd.nv_read.context = mMultiSim.GetCurSel();

	nRet = m_Port.AsyncTxRx(&Request, &Response, sizeof(DIAG_SUBSYS_CMD_F_REQ_TYPE), 3000, FALSE);

	if (nRet != RX_ACK || Response.subsys_cmd_rsp.hdr.command_code != DIAG_SUBSYS_CMD_F)
	{
		m_editStatus.SetWindowText(_T("Receive Packet Fail"));
		AfxMessageBox(_T("Receive Packet Fail"));
		return;
	}
	if (Response.subsys_cmd_rsp.cmd.nv_read.nv_stat == NV_DONE_S)
	{
		rrc_fake_security_enabled = Response.subsys_cmd_rsp.cmd.nv_read.item_data.rrc_fake_security_enabled;
		Ctemp.Format(_T("rrc_fake_security_enabled_sub%d = %d\r\n"), mMultiSim.GetCurSel(), rrc_fake_security_enabled);
		Cresult += Ctemp;
	}
	else if (Response.subsys_cmd_rsp.cmd.nv_read.nv_stat == NV_NOTACTIVE_S)
	{
		Ctemp.Format(_T("rrc_fake_security_enabled_sub%d = NOACTIVE\r\n"), mMultiSim.GetCurSel());
		Cresult += Ctemp;
	}
	else
	{
		m_editStatus.SetWindowText("Receive Packet Fail");
		AfxMessageBox(_T("Receive Packet Fail"));
		return;
	}


	Ctemp = GetHelpStringFromXml("HELP_SECURITY");
	if (Ctemp)
		Cresult += Ctemp;
	
	m_editStatus.SetWindowText(_T("Received Packet Success!!"));
	m_editDisplay.SetWindowText(Cresult);


	//UpdateControlButton(IDC_SET_SECURITY);
	PreActiveGetControlButton = IDC_GET_SECURITY;
}


void CDlgTab1::OnBnClickedSetSecurity()
{
	int nRet = 0;
	char *search_ptr, *temp_ptr, *noactive_ptr;
	byte rrc_integrity_enabled;
	byte rrc_ciphering_enabled;
	byte rrc_fake_security_enabled;

	CString Crequest, Cresult,Ctemp;

	m_editStatus.SetWindowText("");

	if (PreActiveGetControlButton != IDC_GET_SECURITY)
	{
		AfxMessageBox(_T("First Get item and then modify it!"));
		m_editStatus.SetWindowText(_T("First read NV and then modify it"));
		return;
	}
	Ctemp.Format(_T("rrc_integrity_enabled_sub%d ="), mMultiSim.GetCurSel());
	m_editDisplay.GetWindowText(Crequest);

	search_ptr = LPSTR(LPCTSTR(Crequest));

	///////////////////////////////////////////////////////////////////
	search_ptr = strstr(search_ptr, Ctemp);
	if (search_ptr == NULL)
	{
		AfxMessageBox(_T("잘못된 문자열이 있습니다"));
		return;
	}
	search_ptr += strlen(Ctemp);
	temp_ptr = strstr(search_ptr, "\r\n");
	if (temp_ptr == NULL)
	{
		AfxMessageBox(_T("잘못된 문자열이 있습니다"));
		return;
	}
	*temp_ptr = 0;
	*(temp_ptr + 1) = 0;	

	noactive_ptr = strstr(search_ptr, "NOACTIVE");
	if (noactive_ptr == NULL)
	{
		rrc_integrity_enabled = atoi(search_ptr);
		Request.subsys_cmd_req.hdr.command_code = DIAG_SUBSYS_CMD_F;
		Request.subsys_cmd_req.hdr.subsys_id = DIAG_SUBSYS_NV;
		Request.subsys_cmd_req.hdr.subsys_cmd_code = DIAG_SUBSYS_NV_WRITE_EXT_F;;
		Request.subsys_cmd_req.cmd.nv_write.context = mMultiSim.GetCurSel();

		Request.subsys_cmd_req.cmd.nv_write.item = NV_RRC_INTEGRITY_ENABLED_I;
		Request.subsys_cmd_req.cmd.nv_write.item_data.rrc_integrity_enabled = rrc_integrity_enabled;


		nRet = m_Port.AsyncTxRx(&Request, &Response, sizeof(DIAG_SUBSYS_CMD_F_REQ_TYPE), 3000, FALSE);

		if (nRet != RX_ACK || Response.subsys_cmd_rsp.hdr.command_code != DIAG_SUBSYS_CMD_F || Response.subsys_cmd_rsp.cmd.nv_write.nv_stat != NV_DONE_S)
		{
			m_editStatus.SetWindowText(_T("Receive Packet Fail"));
			AfxMessageBox(_T("Receive Packet Fail"));
			return;
		}
	}
	else
	{
		Request.fs_op.header.cmd_code = DIAG_FS_OP_F;
		Request.fs_op.header.op = FS_DIAG_REMOVE_FILE;
		sprintf_s(Request.fs_op.rmfile.filename.file, "nvm/%05d", NV_RRC_INTEGRITY_ENABLED_I);
		Request.fs_op.rmfile.filename.len = (uint8)strlen(Request.fs_op.rmfile.filename.file) + 1;
		int pkt_len = Request.fs_op.rmfile.filename.len + sizeof(fs_diag_rmfile_req_type) - sizeof(Request.fs_op.rmfile.filename.file);
		memset(&Response, 0x00, sizeof(diag_rsp_type));

		nRet = m_Port.AsyncTxRx(&Request, &Response, pkt_len, 3000, FALSE);

		if (nRet != RX_ACK || Response.cmd_code != DIAG_FS_OP_F)
		{
			m_editStatus.SetWindowText(_T("Receive Packet Fail"));
			AfxMessageBox(_T("Receive Packet Fail"));
			return;
		}
		if (Response.fs_op.rmfile.header.status == EFS1_OKAY_S)
		{
			m_editStatus.SetWindowText(_T("Received Packet Success!!"));
			m_editDisplay.SetWindowText(Cresult);			
		}
				
	}
	///////////////////////////////////////////////////////////////////
	search_ptr = temp_ptr + 2;
	Ctemp.Format(_T("rrc_ciphering_enabled_sub%d ="), mMultiSim.GetCurSel());
	
	search_ptr = strstr(search_ptr, Ctemp);
	if (search_ptr == NULL)
	{
		AfxMessageBox(_T("잘못된 문자열이 있습니다"));
		return;
	}
	search_ptr += strlen(Ctemp);
	temp_ptr = strstr(search_ptr, "\r\n");
	if (temp_ptr == NULL)
	{
		AfxMessageBox(_T("잘못된 문자열이 있습니다"));
		return;
	}
	*temp_ptr = 0;
	*(temp_ptr + 1) = 0;


	noactive_ptr = strstr(search_ptr, "NOACTIVE");
	if (noactive_ptr == NULL)
	{
		rrc_ciphering_enabled = atoi(search_ptr);
		Request.subsys_cmd_req.cmd.nv_write.item = NV_RRC_CIPHERING_ENABLED_I;
		Request.subsys_cmd_req.cmd.nv_write.item_data.rrc_ciphering_enabled = rrc_ciphering_enabled;

		nRet = m_Port.AsyncTxRx(&Request, &Response, sizeof(DIAG_SUBSYS_CMD_F_REQ_TYPE), 3000, FALSE);

		if (nRet != RX_ACK || Response.subsys_cmd_rsp.hdr.command_code != DIAG_SUBSYS_CMD_F || Response.subsys_cmd_rsp.cmd.nv_write.nv_stat != NV_DONE_S)
		{
			m_editStatus.SetWindowText(_T("Receive Packet Fail"));
			AfxMessageBox(_T("Receive Packet Fail"));
			return;
		}
	}
	///////////////////////////////////////////////////////////////////
	search_ptr = temp_ptr + 2;
	Ctemp.Format(_T("rrc_fake_security_enabled_sub%d ="), mMultiSim.GetCurSel());

	search_ptr = strstr(search_ptr, Ctemp);
	if (search_ptr == NULL)
	{
		AfxMessageBox(_T("잘못된 문자열이 있습니다"));
		return;
	}
	search_ptr += strlen(Ctemp);
	temp_ptr = strstr(search_ptr, "\r\n");
	if (temp_ptr == NULL)
	{
		AfxMessageBox(_T("잘못된 문자열이 있습니다"));
		return;
	}
	*temp_ptr = 0;
	*(temp_ptr + 1) = 0;

	noactive_ptr = strstr(search_ptr, "NOACTIVE");

	if (noactive_ptr == NULL)
	{
		rrc_fake_security_enabled = atoi(search_ptr);
		Request.subsys_cmd_req.cmd.nv_write.item = NV_RRC_FAKE_SECURITY_ENABLED_I;
		Request.subsys_cmd_req.cmd.nv_write.item_data.rrc_fake_security_enabled = rrc_fake_security_enabled;

		nRet = m_Port.AsyncTxRx(&Request, &Response, sizeof(DIAG_SUBSYS_CMD_F_REQ_TYPE), 3000, FALSE);

		if (nRet != RX_ACK || Response.subsys_cmd_rsp.hdr.command_code != DIAG_SUBSYS_CMD_F || Response.subsys_cmd_rsp.cmd.nv_write.nv_stat != NV_DONE_S)
		{
			m_editStatus.SetWindowText(_T("Receive Packet Fail"));
			AfxMessageBox(_T("Receive Packet Fail"));
			return;
		}
	}
	AfxMessageBox(_T("Wirte Complete Succefully !   "));
}


void CDlgTab1::OnBnClickedGetBandPref()
{
	int nRet = 0;
	CString Cresult, Ctemp;

	word       band_pref;
	word       band_pref_16_31;
	uint32 band_pref_32_63;
	uint64 lte_bc_config;
	uint64 lte_bc_config_ext;
	uint64 lte_bc_config_div;
	uint64 lte_bc_config_div_ext;

	CFile helpfile;
	int len;
	char *help_buf;
	if (!m_Port.m_SerialComm.GetOpenFlag())
	{
		AfxMessageBox(_T("Comport Not Yet Opened. First Connect Comport!"));
		return;
	}

	m_editStatus.SetWindowText("");

	Request.subsys_cmd_req.hdr.command_code = DIAG_SUBSYS_CMD_F;
	Request.subsys_cmd_req.hdr.subsys_id = DIAG_SUBSYS_NV;
	Request.subsys_cmd_req.hdr.subsys_cmd_code = DIAG_SUBSYS_NV_READ_EXT_F;;
	Request.subsys_cmd_req.cmd.nv_read.context = mMultiSim.GetCurSel();

	Request.subsys_cmd_req.cmd.nv_read.item = NV_BAND_PREF_I;
	nRet = m_Port.AsyncTxRx(&Request, &Response, sizeof(DIAG_SUBSYS_CMD_F_REQ_TYPE), 3000, FALSE);

	if (nRet != RX_ACK || Response.subsys_cmd_rsp.hdr.command_code != DIAG_SUBSYS_CMD_F)
	{
		m_editStatus.SetWindowText(_T("Receive Packet Fail"));
		AfxMessageBox(_T("Receive Packet Fail"));
		return;
	}
	if (Response.subsys_cmd_rsp.cmd.nv_read.nv_stat == NV_DONE_S)
	{
		band_pref = Response.subsys_cmd_rsp.cmd.nv_read.item_data.band_pref.band;
		Cresult.Format(_T("band_pref_sub%d = 0x%04X\r\n"), mMultiSim.GetCurSel(), band_pref);
	}
	else if (Response.subsys_cmd_rsp.cmd.nv_read.nv_stat == NV_NOTACTIVE_S)
	{
		Cresult.Format(_T("band_pref_sub%d = NOACTIVE\r\n"), mMultiSim.GetCurSel());
	}
	else
	{
		m_editStatus.SetWindowText("Receive Packet Fail");
		AfxMessageBox(_T("Receive Packet Fail"));
		return;
	}

	/////////////////////////////////////////////////////////////////////////////////////////////

	Request.subsys_cmd_req.cmd.nv_read.item = NV_BAND_PREF_16_31_I;
	nRet = m_Port.AsyncTxRx(&Request, &Response, sizeof(DIAG_SUBSYS_CMD_F_REQ_TYPE), 3000, FALSE);

	if (nRet != RX_ACK || Response.subsys_cmd_rsp.hdr.command_code != DIAG_SUBSYS_CMD_F)
	{
		m_editStatus.SetWindowText(_T("Receive Packet Fail"));
		AfxMessageBox(_T("Receive Packet Fail"));
		return;
	}
	if (Response.subsys_cmd_rsp.cmd.nv_read.nv_stat == NV_DONE_S)
	{
		band_pref_16_31 = Response.subsys_cmd_rsp.cmd.nv_read.item_data.band_pref_16_31.band;
		Cresult.AppendFormat(_T("band_pref_16_31_sub%d = 0x%04X\r\n"), mMultiSim.GetCurSel(), band_pref_16_31);
	}
	else if (Response.subsys_cmd_rsp.cmd.nv_read.nv_stat == NV_NOTACTIVE_S)
	{
		Cresult.AppendFormat(_T("band_pref_16_31_sub%d = NOACTIVE\r\n"), mMultiSim.GetCurSel());
		Cresult += Ctemp;
	}
	else
	{
		m_editStatus.SetWindowText("Receive Packet Fail");
		AfxMessageBox(_T("Receive Packet Fail"));
		return;
	}
	

	/////////////////////////////////////////////////////////////////////////////////////////////
	Request.subsys_cmd_req.cmd.nv_read.item = NV_BAND_PREF_32_63_I;
	nRet = m_Port.AsyncTxRx(&Request, &Response, sizeof(DIAG_SUBSYS_CMD_F_REQ_TYPE), 3000, FALSE);

	if (nRet != RX_ACK || Response.subsys_cmd_rsp.hdr.command_code != DIAG_SUBSYS_CMD_F)
	{
		m_editStatus.SetWindowText(_T("Receive Packet Fail"));
		AfxMessageBox(_T("Receive Packet Fail"));
		return;
	}
	if (Response.subsys_cmd_rsp.cmd.nv_read.nv_stat == NV_DONE_S)
	{
		band_pref_32_63 = Response.subsys_cmd_rsp.cmd.nv_read.item_data.band_pref_32_63.band;
		Cresult.AppendFormat(_T("band_pref_32_63_sub%d = 0x%08X\r\n"), mMultiSim.GetCurSel(), band_pref_32_63);
	}
	else if (Response.subsys_cmd_rsp.cmd.nv_read.nv_stat == NV_NOTACTIVE_S)
	{
		Cresult.AppendFormat(_T("band_pref_32_63_sub%d = NOACTIVE\r\n"), mMultiSim.GetCurSel());
	}
	else
	{
		m_editStatus.SetWindowText("Receive Packet Fail");
		AfxMessageBox(_T("Receive Packet Fail"));
		return;
	}

	Ctemp = GetHelpStringFromXml("HELP_BAND_PREF");
	if (Ctemp)
		Cresult += Ctemp;
	
	m_editStatus.SetWindowText(_T("Received Packet Success!!"));
	m_editDisplay.SetWindowText(Cresult);



	//UpdateControlButton(IDC_SET_BAND_PREF);
	PreActiveGetControlButton = IDC_GET_BAND_PREF;
}


void CDlgTab1::OnBnClickedSetBandPref()
{
	int nRet = 0;
	char *search_ptr, *temp_ptr;
	word       band_pref;
	word       band_pref_16_31;
	uint32 band_pref_32_63;

	CString Crequest, Cresult,Ctemp;

	m_editStatus.SetWindowText("");

	if (PreActiveGetControlButton != IDC_GET_BAND_PREF)
	{
		m_editStatus.SetWindowText(_T("First read NV and then modify it"));
		AfxMessageBox(_T("First Get item and then modify it!"));
		return;
	}

	Ctemp.Format(_T("band_pref_sub%d ="), mMultiSim.GetCurSel());

	m_editDisplay.GetWindowText(Crequest);

	search_ptr = LPSTR(LPCTSTR(Crequest));

	///////////////////////////////////////////////////////////////////
	search_ptr = strstr(search_ptr, Ctemp);
	if (search_ptr == NULL)
	{
		AfxMessageBox(_T("잘못된 문자열이 있습니다"));
		return;
	}
	search_ptr += strlen(Ctemp);
	temp_ptr = strstr(search_ptr, "\r\n");
	if (temp_ptr == NULL)
	{
		AfxMessageBox(_T("잘못된 문자열이 있습니다"));
		return;
	}
	*temp_ptr = 0;
	*(temp_ptr + 1) = 0;
	band_pref = SysUtility.StrToHex(search_ptr);
	search_ptr = temp_ptr + 2;


	Request.subsys_cmd_req.hdr.command_code = DIAG_SUBSYS_CMD_F;
	Request.subsys_cmd_req.hdr.subsys_id = DIAG_SUBSYS_NV;
	Request.subsys_cmd_req.hdr.subsys_cmd_code = DIAG_SUBSYS_NV_WRITE_EXT_F;;
	Request.subsys_cmd_req.cmd.nv_write.context = mMultiSim.GetCurSel();

	Request.subsys_cmd_req.cmd.nv_write.item = NV_BAND_PREF_I;
	Request.subsys_cmd_req.cmd.nv_write.item_data.band_pref.band = band_pref;

	nRet = m_Port.AsyncTxRx(&Request, &Response, sizeof(DIAG_SUBSYS_CMD_F_REQ_TYPE), 3000, FALSE);

	if (nRet != RX_ACK || Response.subsys_cmd_rsp.hdr.command_code != DIAG_SUBSYS_CMD_F || Response.subsys_cmd_rsp.cmd.nv_write.nv_stat != NV_DONE_S)
	{
		m_editStatus.SetWindowText(_T("Receive Packet Fail"));
		AfxMessageBox(_T("Receive Packet Fail"));
		return;
	}

	///////////////////////////////////////////////////////////////////
	Ctemp.Format(_T("band_pref_16_31_sub%d ="), mMultiSim.GetCurSel());
	search_ptr = strstr(search_ptr, Ctemp);
	if (search_ptr == NULL)
	{
		AfxMessageBox(_T("잘못된 문자열이 있습니다"));
		return;
	}
	search_ptr += strlen(Ctemp);
	temp_ptr = strstr(search_ptr, "\r\n");
	if (temp_ptr == NULL)
	{
		AfxMessageBox(_T("잘못된 문자열이 있습니다"));
		return;
	}
	*temp_ptr = 0;
	*(temp_ptr + 1) = 0;
	band_pref_16_31 = SysUtility.StrToHex(search_ptr);
	search_ptr = temp_ptr + 2;


	Request.subsys_cmd_req.cmd.nv_write.item = NV_BAND_PREF_16_31_I;
	Request.subsys_cmd_req.cmd.nv_write.item_data.band_pref_16_31.band = band_pref_16_31;

	nRet = m_Port.AsyncTxRx(&Request, &Response, sizeof(DIAG_SUBSYS_CMD_F_REQ_TYPE), 3000, FALSE);

	if (nRet != RX_ACK || Response.subsys_cmd_rsp.hdr.command_code != DIAG_SUBSYS_CMD_F || Response.subsys_cmd_rsp.cmd.nv_write.nv_stat != NV_DONE_S)
	{
		m_editStatus.SetWindowText(_T("Receive Packet Fail"));
		AfxMessageBox(_T("Receive Packet Fail"));
		return;
	}

	///////////////////////////////////////////////////////////////////
	Ctemp.Format(_T("band_pref_32_63_sub%d ="), mMultiSim.GetCurSel());
	search_ptr = strstr(search_ptr, Ctemp);
	if (search_ptr == NULL)
	{
		AfxMessageBox(_T("잘못된 문자열이 있습니다"));
		return;
	}
	search_ptr += strlen(Ctemp);
	temp_ptr = strstr(search_ptr, "\r\n");
	if (temp_ptr == NULL)
	{
		AfxMessageBox(_T("잘못된 문자열이 있습니다"));
		return;
	}
	*temp_ptr = 0;
	*(temp_ptr + 1) = 0;
	band_pref_32_63 = SysUtility.StrToHex(search_ptr);


	Request.subsys_cmd_req.cmd.nv_write.item = NV_BAND_PREF_32_63_I;
	Request.subsys_cmd_req.cmd.nv_write.item_data.band_pref_32_63.band = band_pref_32_63;

	nRet = m_Port.AsyncTxRx(&Request, &Response, sizeof(DIAG_SUBSYS_CMD_F_REQ_TYPE), 3000, FALSE);

	if (nRet != RX_ACK || Response.subsys_cmd_rsp.hdr.command_code != DIAG_SUBSYS_CMD_F || Response.subsys_cmd_rsp.cmd.nv_write.nv_stat != NV_DONE_S)
	{
		m_editStatus.SetWindowText(_T("Receive Packet Fail"));
		AfxMessageBox(_T("Receive Packet Fail"));
		return;
	}

	///////////////////////////////////////////////////////////////////////////////
	
	AfxMessageBox(_T("Wirte Complete Succefully !   "));
}


void CDlgTab1::OnBnClickedGetGcfFlag()
{
	int nRet = 0;
	CString Cresult, Ctemp;

	BOOL                 bGCF_Flag;// 2번 

	CFile helpfile;
	int len;
	char *help_buf;
	if (!m_Port.m_SerialComm.GetOpenFlag())
	{
		AfxMessageBox(_T("Comport Not Yet Opened. First Connect Comport!"));
		return;
	}

	m_editStatus.SetWindowText("");

	Request.subsys_cmd_req.hdr.command_code = DIAG_SUBSYS_CMD_F;
	Request.subsys_cmd_req.hdr.subsys_id = DIAG_SUBSYS_NV;
	Request.subsys_cmd_req.hdr.subsys_cmd_code = DIAG_SUBSYS_NV_READ_EXT_F;;
	Request.subsys_cmd_req.cmd.nv_read.context = mMultiSim.GetCurSel();

	Request.subsys_cmd_req.cmd.nv_read.item = NV_GPRS_ANITE_GCF_I;
	nRet = m_Port.AsyncTxRx(&Request, &Response, sizeof(DIAG_SUBSYS_CMD_F_REQ_TYPE), 3000, FALSE);

	if (nRet != RX_ACK || Response.subsys_cmd_rsp.hdr.command_code != DIAG_SUBSYS_CMD_F)
	{
		m_editStatus.SetWindowText(_T("Receive Packet Fail"));
		AfxMessageBox(_T("Receive Packet Fail"));
		return;
	}
	if (Response.subsys_cmd_rsp.cmd.nv_read.nv_stat == NV_DONE_S)
	{
		bGCF_Flag = Response.subsys_cmd_rsp.cmd.nv_read.item_data.gprs_anite_gcf;
		Cresult.Format(_T("GCF_Flag_sub%d = %d\r\n"), mMultiSim.GetCurSel(), bGCF_Flag);
	}
	else if (Response.subsys_cmd_rsp.cmd.nv_read.nv_stat == NV_NOTACTIVE_S)
	{
		Cresult.Format(_T("GCF_Flag_sub%d = NOACTIVE\r\n"), mMultiSim.GetCurSel());
	}
	else
	{
		m_editStatus.SetWindowText("Receive Packet Fail");
		AfxMessageBox(_T("Receive Packet Fail"));
		return;
	}

	Ctemp = GetHelpStringFromXml("HELP_GCF");
	if (Ctemp)
		Cresult += Ctemp;
	

	m_editStatus.SetWindowText(_T("Received Packet Success!!"));
	m_editDisplay.SetWindowText(Cresult);

	//UpdateControlButton(IDC_SET_WCDMA_CH);
	PreActiveGetControlButton = IDC_GET_GCF_FLAG;
}


void CDlgTab1::OnBnClickedSetGcfFlag()
{
	int nRet = 0;
	char *search_ptr, *temp_ptr;
	BOOL                 bGCF_Flag;// 2번 


	CString Crequest, Cresult, Ctemp;

	m_editStatus.SetWindowText("");

	if (PreActiveGetControlButton != IDC_GET_GCF_FLAG)
	{
		m_editStatus.SetWindowText(_T("First read NV and then modify it"));
		AfxMessageBox(_T("First Get item and then modify it!"));
		return;
	}
	m_editDisplay.GetWindowText(Crequest);

	search_ptr = LPSTR(LPCTSTR(Crequest));

	///////////////////////////////////////////////////////////////////
	Ctemp.Format(_T("GCF_Flag_sub%d ="), mMultiSim.GetCurSel());
	search_ptr = strstr(search_ptr, Ctemp);
	if (search_ptr == NULL)
	{
		AfxMessageBox(_T("잘못된 문자열이 있습니다"));
		return;
	}
	search_ptr += strlen(Ctemp);
	temp_ptr = strstr(search_ptr, "\r\n");
	if (temp_ptr == NULL)
	{
		AfxMessageBox(_T("잘못된 문자열이 있습니다"));
		return;
	}
	*temp_ptr = 0;
	*(temp_ptr + 1) = 0;
	bGCF_Flag = atoi(search_ptr);


	Request.subsys_cmd_req.hdr.command_code = DIAG_SUBSYS_CMD_F;
	Request.subsys_cmd_req.hdr.subsys_id = DIAG_SUBSYS_NV;
	Request.subsys_cmd_req.hdr.subsys_cmd_code = DIAG_SUBSYS_NV_WRITE_EXT_F;;
	Request.subsys_cmd_req.cmd.nv_write.context = mMultiSim.GetCurSel();

	Request.subsys_cmd_req.cmd.nv_write.item = NV_GPRS_ANITE_GCF_I;
	Request.subsys_cmd_req.cmd.nv_write.item_data.gprs_anite_gcf = bGCF_Flag;

	nRet = m_Port.AsyncTxRx(&Request, &Response, sizeof(DIAG_SUBSYS_CMD_F_REQ_TYPE), 3000, FALSE);

	if (nRet != RX_ACK || Response.subsys_cmd_rsp.hdr.command_code != DIAG_SUBSYS_CMD_F || Response.subsys_cmd_rsp.cmd.nv_write.nv_stat != NV_DONE_S)
	{
		m_editStatus.SetWindowText(_T("Receive Packet Fail"));
		AfxMessageBox(_T("Receive Packet Fail"));
		return;
	}

	///////////////////////////////////////////////////////////////////////////////

	AfxMessageBox(_T("Wirte Complete Succefully !   "));
}


void CDlgTab1::OnBnClickedGetRxDiversity()
{
	int nRet = 0;
	CString Cresult, Ctemp;

	uint8  wcdma_rx_diversity_ctrl;

	CFile helpfile;
	int len;
	char *help_buf;

	if (!m_Port.m_SerialComm.GetOpenFlag())
	{
		AfxMessageBox(_T("Comport Not Yet Opened. First Connect Comport!"));
		return;
	}

	m_editStatus.SetWindowText("");

	Request.subsys_cmd_req.hdr.command_code = DIAG_SUBSYS_CMD_F;
	Request.subsys_cmd_req.hdr.subsys_id = DIAG_SUBSYS_NV;
	Request.subsys_cmd_req.hdr.subsys_cmd_code = DIAG_SUBSYS_NV_READ_EXT_F;;
	Request.subsys_cmd_req.cmd.nv_read.context = mMultiSim.GetCurSel();

	Request.subsys_cmd_req.cmd.nv_read.item = NV_WCDMA_RX_DIVERSITY_CTRL_I;
	nRet = m_Port.AsyncTxRx(&Request, &Response, sizeof(DIAG_SUBSYS_CMD_F_REQ_TYPE), 3000, FALSE);

	if (nRet != RX_ACK || Response.subsys_cmd_rsp.hdr.command_code != DIAG_SUBSYS_CMD_F)
	{
		m_editStatus.SetWindowText(_T("Receive Packet Fail"));
		AfxMessageBox(_T("Receive Packet Fail"));
		return;
	}
	if (Response.subsys_cmd_rsp.cmd.nv_read.nv_stat == NV_DONE_S)
	{
		wcdma_rx_diversity_ctrl = Response.subsys_cmd_rsp.cmd.nv_read.item_data.wcdma_rx_diversity_ctrl;
		Cresult.Format(_T("wcdma_rx_diversity_ctrl_sub%d = %d\r\n"), mMultiSim.GetCurSel(), wcdma_rx_diversity_ctrl);
	}
	else if (Response.subsys_cmd_rsp.cmd.nv_read.nv_stat == NV_NOTACTIVE_S)
	{
		Cresult.Format(_T("wcdma_rx_diversity_ctrl_sub%d = NOACTIVE\r\n"), mMultiSim.GetCurSel());
	}
	else
	{
		m_editStatus.SetWindowText("Receive Packet Fail");
		AfxMessageBox(_T("Receive Packet Fail"));
		return;
	}

	Ctemp = GetHelpStringFromXml("HELP_RX_DIVERSITY");
	if (Ctemp)
		Cresult += Ctemp;

	
	m_editStatus.SetWindowText(_T("Received Packet Success!!"));
	m_editDisplay.SetWindowText(Cresult);

	//UpdateControlButton(IDC_SET_RX_DIVERSITY);
	PreActiveGetControlButton = IDC_GET_RX_DIVERSITY;

}


void CDlgTab1::OnBnClickedSetRxDiversity()
{
	int nRet = 0;
	char *search_ptr, *temp_ptr;
	uint8  wcdma_rx_diversity_ctrl;

	CString Crequest, Cresult;

	m_editStatus.SetWindowText("");

	if (PreActiveGetControlButton != IDC_GET_RX_DIVERSITY)
	{
		m_editStatus.SetWindowText(_T("First read NV and then modify it"));
		AfxMessageBox(_T("First Get item and then modify it!"));
		return;
	}
	m_editDisplay.GetWindowText(Crequest);

	search_ptr = LPSTR(LPCTSTR(Crequest));

	///////////////////////////////////////////////////////////////////
	search_ptr = strstr(search_ptr, "wcdma_rx_diversity_ctrl = ");
	if (search_ptr == NULL)
	{
		AfxMessageBox(_T("잘못된 문자열이 있습니다"));
		return;
	}
	search_ptr += strlen("wcdma_rx_diversity_ctrl =");
	temp_ptr = strstr(search_ptr, "\r\n");
	if (temp_ptr == NULL)
	{
		AfxMessageBox(_T("잘못된 문자열이 있습니다"));
		return;
	}
	*temp_ptr = 0;
	*(temp_ptr + 1) = 0;
	wcdma_rx_diversity_ctrl = atoi(search_ptr);

	Request.nv_write.cmd_code = DIAG_SUBSYS_CMD_F; // 0x26, 38
	Request.nv_write.item = NV_WCDMA_RX_DIVERSITY_CTRL_I; // NV_ESN_I

	Request.nv_write.item_data.wcdma_rx_diversity_ctrl = wcdma_rx_diversity_ctrl;

	nRet = m_Port.AsyncTxRx(&Request, &Response, sizeof(DIAG_SUBSYS_CMD_F_REQ_TYPE), 3000, FALSE);

	 if (nRet != RX_ACK || Response.subsys_cmd_rsp.hdr.command_code != DIAG_SUBSYS_CMD_F || Response.subsys_cmd_rsp.cmd.nv_write.nv_stat != NV_DONE_S)
	{
		 m_editStatus.SetWindowText(_T("Receive Integrity Packet Fail"));
		 AfxMessageBox(_T("Receive Packet Fail"));
		return;
	}
	AfxMessageBox(_T("Wirte Complete Succefully !   "));
}


void CDlgTab1::OnBnClickedGetLTEBandPref()
{
	int nRet = 0;
	CString Cresult, Ctemp;
	CFile helpfile;
	int len;
	char *help_buf;
	int i, count;
	__int64 mask = 0x0000000000000001;

	if (!m_Port.m_SerialComm.GetOpenFlag())
	{
		AfxMessageBox(_T("Comport Not Yet Opened. First Connect Comport!"));
		return;
	}

	m_editStatus.SetWindowText("");

	Request.subsys_cmd_req.hdr.command_code = DIAG_SUBSYS_CMD_F;
	Request.subsys_cmd_req.hdr.subsys_id = DIAG_SUBSYS_NV;
	Request.subsys_cmd_req.hdr.subsys_cmd_code = DIAG_SUBSYS_NV_READ_EXT_F;;
	Request.subsys_cmd_req.cmd.nv_read.context = mMultiSim.GetCurSel();

	Request.subsys_cmd_req.cmd.nv_read.item = NV_LTE_BC_CONFIG_I;
	nRet = m_Port.AsyncTxRx(&Request, &Response, sizeof(DIAG_SUBSYS_CMD_F_REQ_TYPE), 3000, FALSE);

	if (nRet != RX_ACK || Response.subsys_cmd_rsp.hdr.command_code != DIAG_SUBSYS_CMD_F)
	{
		m_editStatus.SetWindowText(_T("Receive Packet Fail"));
		AfxMessageBox(_T("Receive Packet Fail"));
		return;
	}
	if (Response.subsys_cmd_rsp.cmd.nv_read.nv_stat == NV_DONE_S)
	{
		Ctemp.Format(_T("LTE_Band_sub%d      = 0x%016llX\r\n"), mMultiSim.GetCurSel(), Response.subsys_cmd_rsp.cmd.nv_read.item_data.lte_bc_config.lte_bc_config);
		Cresult += Ctemp;
		Cresult += "================================================\r\n";
		Ctemp.Empty();
		count = 0;
		for (i = 0; i < 64; i++)
		{
			if (Response.subsys_cmd_rsp.cmd.nv_read.item_data.lte_bc_config.lte_bc_config & (mask << i))
			{
				count++;
				Ctemp.Format("%02d,", (i + 1));
				Cresult += Ctemp;
				if (count % 16 == 0)
					Cresult += "\r\n";
			}
		}
		Cresult.SetAt(Cresult.GetLength() - 1, ' ');
		Cresult += "\r\n";
		Cresult += "================================================\r\n";
	}

	else if (Response.subsys_cmd_rsp.cmd.nv_read.nv_stat == NV_NOTACTIVE_S)
	{
		Cresult.AppendFormat(_T("LTE_Band_sub%d           = NOACTIVE\r\n"), mMultiSim.GetCurSel());
	}
	else
	{
		m_editStatus.SetWindowText("Receive Packet Fail");
		AfxMessageBox(_T("Receive Packet Fail"));
		return;
	}


	Request.subsys_cmd_req.cmd.nv_read.item = NV_LTE_BC_CONFIG_DIV_I;
	nRet = m_Port.AsyncTxRx(&Request, &Response, sizeof(DIAG_SUBSYS_CMD_F_REQ_TYPE), 3000, FALSE);

	if (nRet != RX_ACK || Response.subsys_cmd_rsp.hdr.command_code != DIAG_SUBSYS_CMD_F)
	{
		AfxMessageBox(_T("Receive Packet Fail"));
		m_editStatus.SetWindowText(_T("Receive Packet Fail"));
		return;
	}
	if (Response.subsys_cmd_rsp.cmd.nv_read.nv_stat == NV_DONE_S)
	{
		Ctemp.Format(_T("LTE_Band_Div_sub%d      = 0x%016llX\r\n"), mMultiSim.GetCurSel(), Response.subsys_cmd_rsp.cmd.nv_read.item_data.lte_bc_config_div.lte_bc_config_div);
		Cresult += Ctemp;
		Cresult += "================================================\r\n";
		Ctemp.Empty();
		count = 0;
		for (i = 0; i < 64; i++)
		{
			if (Response.subsys_cmd_rsp.cmd.nv_read.item_data.lte_bc_config_div.lte_bc_config_div & (mask << i))
			{
				count++;
				Ctemp.Format("%02d,", (i + 1));
				Cresult += Ctemp;
				if (count % 16 == 0)
					Cresult += "\r\n";
			}
		}
		Cresult.SetAt(Cresult.GetLength() - 1, ' ');
		Cresult += "\r\n";
		Cresult += "================================================\r\n";
	}

	else if (Response.subsys_cmd_rsp.cmd.nv_read.nv_stat == NV_NOTACTIVE_S)
	{
		Cresult.AppendFormat(_T("LTE_Band_Div_sub%d     = NOACTIVE\r\n"), mMultiSim.GetCurSel());
	}
	else
	{
		m_editStatus.SetWindowText("Receive Packet Fail");
		AfxMessageBox(_T("Receive Packet Fail"));
		return;
	}

	Ctemp = GetHelpStringFromXml("HELP_LTE_BAND_PREF");
	if (Ctemp)
		Cresult += Ctemp;
	
	m_editStatus.SetWindowText(_T("Received Packet Success!!"));
	m_editDisplay.SetWindowText(Cresult);

	PreActiveGetControlButton = IDC_GET_LTE_BAND;
}


void CDlgTab1::OnBnClickedSetLTEBandPref()
{
	// TODO: Add your control notification handler code here
	int nRet = 0;
	char *search_ptr, *temp_ptr;
	unsigned __int64 lte_band;
	unsigned __int64 lte_band_div;
	CString Crequest, Cresult;

	m_editStatus.SetWindowText("");

	if (PreActiveGetControlButton != IDC_GET_LTE_BAND)
	{
		m_editStatus.SetWindowText(_T("First read NV and then modify it"));
		AfxMessageBox(_T("First Get item and then modify it!"));
		return;
	}
	m_editDisplay.GetWindowText(Crequest);

	search_ptr = LPSTR(LPCTSTR(Crequest));

	///////////////////////////////////////////////////////////////////
	search_ptr = strstr(search_ptr, "LTE_Band         =");
	if (search_ptr == NULL)
	{
		AfxMessageBox(_T("잘못된 문자열이 있습니다"));
		return;
	}
	search_ptr += strlen("LTE_Band         =");
	temp_ptr = strstr(search_ptr, "\r\n");
	if (temp_ptr == NULL)
	{
		AfxMessageBox(_T("잘못된 문자열이 있습니다"));
		return;
	}
	*temp_ptr = 0;
	*(temp_ptr + 1) = 0;
	lte_band = (unsigned __int64)_strtoui64(search_ptr, NULL, 16);
	search_ptr = temp_ptr + 2;
	///////////////////////////////////////////////////////////////////////////////
	search_ptr = strstr(search_ptr, "LTE_Band_Div   =");
	if (search_ptr == NULL)
	{
		AfxMessageBox(_T("잘못된 문자열이 있습니다"));
		return;
	}
	search_ptr += strlen("LTE_Band_Div   =");
	temp_ptr = strstr(search_ptr, "\r\n");
	if (temp_ptr == NULL)
	{
		AfxMessageBox(_T("잘못된 문자열이 있습니다"));
		return;
	}
	*temp_ptr = 0;
	*(temp_ptr + 1) = 0;
	lte_band_div = (unsigned __int64)_strtoui64(search_ptr, NULL, 16);
		


	Request.nv_write.cmd_code = DIAG_SUBSYS_CMD_F; // 0x26, 38
	Request.nv_write.item = NV_LTE_BC_CONFIG_I; // 

	Request.nv_write.item_data.lte_bc_config.lte_bc_config = lte_band;
	Request.nv_write.item_data.lte_bc_config.lte_bc_config_ext = 0;

	nRet = m_Port.AsyncTxRx(&Request, &Response, sizeof(DIAG_SUBSYS_CMD_F_REQ_TYPE), 3000, FALSE);

	 if (nRet != RX_ACK || Response.subsys_cmd_rsp.hdr.command_code != DIAG_SUBSYS_CMD_F || Response.subsys_cmd_rsp.cmd.nv_write.nv_stat != NV_DONE_S)
	{
		 m_editStatus.SetWindowText(_T("Receive LTE_BC_Config Fail"));
		 AfxMessageBox(_T("Receive Packet Fail"));
		return;
	}

	Request.nv_write.cmd_code = DIAG_SUBSYS_CMD_F; // 0x26, 38
	Request.nv_write.item = NV_LTE_BC_CONFIG_DIV_I; // 

	Request.nv_write.item_data.lte_bc_config_div.lte_bc_config_div = lte_band_div;
	Request.nv_write.item_data.lte_bc_config_div.lte_bc_config_div_ext = 0;

	nRet = m_Port.AsyncTxRx(&Request, &Response, sizeof(DIAG_SUBSYS_CMD_F_REQ_TYPE), 3000, FALSE);

	 if (nRet != RX_ACK || Response.subsys_cmd_rsp.hdr.command_code != DIAG_SUBSYS_CMD_F || Response.subsys_cmd_rsp.cmd.nv_write.nv_stat != NV_DONE_S)
	{
		 m_editStatus.SetWindowText(_T("Receive LTE_BC_DIV Config  Fail"));
		 AfxMessageBox(_T("Receive Packet Fail"));
		return;
	}
	
	AfxMessageBox(_T("Wirte Complete Succefully !   "));
}


BOOL CDlgTab1::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	if (pMsg->message == WM_KEYDOWN && pMsg->wParam == VK_ESCAPE)
		return TRUE;

	return CDialogEx::PreTranslateMessage(pMsg);
}

CString CDlgTab1::GetHelpStringFromXml(CString strElement)
{
	tinyxml2::XMLDocument m_xmlDocument;
	tinyxml2::XMLNode *m_pNode;
	tinyxml2::XMLError m_error;
	tinyxml2::XMLElement* m_pElement;
	int index;
	CString CStrHelp;
	CString CStrError;
	CWnd *pWnd;

	m_error = m_xmlDocument.LoadFile("CustomMenu.xml");
	if (m_error == tinyxml2::XML_ERROR_FILE_NOT_FOUND)
	{
		AfxMessageBox("CustomMenu.xml could not be found!");
		return NULL;
	}
	else if (m_error != tinyxml2::XML_SUCCESS)
	{
		AfxMessageBox("CustomMenu.xml could not be parsed!");
		return NULL;
	}

	m_pNode = m_xmlDocument.FirstChild();
	if (m_pNode == NULL)
		return NULL;
	m_pElement = m_pNode->FirstChildElement(strElement);
	if (m_pElement != NULL)
		return m_pElement->Attribute("Desc");
	else
		return NULL;
}