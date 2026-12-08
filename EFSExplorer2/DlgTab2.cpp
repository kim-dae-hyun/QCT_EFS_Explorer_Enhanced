// DlgTab2.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "DlgTab2.h"
#include "afxdialogex.h"


#include "Resource.h"

#include "..\Communication\EnumSerial.h"
#include "..\Communication\Port.h"
#include "..\Communication\Diagpkt.h"
#include "..\Communication\Fs_fcntl.h"
#include "ProtocolSetDlg.h"

#define  DINAMIC_SELECT_FS ((CMainFrame*)AfxGetMainWnd())->bFS_efs_modem ? DIAG_SUBSYS_FS_MODEM : DIAG_SUBSYS_FS_ALTERNATE

extern CPort	m_Port;
extern diag_req_type	Request;
extern diag_rsp_type	Response;

extern CEdit	m_editDisplay;
extern CEdit	m_editStatus;
extern CommandButtonEnumType PreActiveGetControlButton;
extern CComboBox mMultiSim;
// CDlgTab2 대화 상자입니다.
extern CProtocolSetDlg* pProtocolSetDlg;

IMPLEMENT_DYNAMIC(CDlgTab2, CDialogEx)

CDlgTab2::CDlgTab2(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_DIALOG_TAB2, pParent)
{
	memset(&Request, 0x00, sizeof(diag_req_type));
}

CDlgTab2::~CDlgTab2()
{
}

void CDlgTab2::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CDlgTab2, CDialogEx)
	ON_BN_CLICKED(IDC_CUSTOM111, &CDlgTab2::OnBnClickedCustom111)
	ON_BN_CLICKED(IDC_CUSTOM112, &CDlgTab2::OnBnClickedCustom112)
	ON_BN_CLICKED(IDC_CUSTOM121, &CDlgTab2::OnBnClickedCustom121)
	ON_BN_CLICKED(IDC_CUSTOM122, &CDlgTab2::OnBnClickedCustom122)
	ON_BN_CLICKED(IDC_CUSTOM131, &CDlgTab2::OnBnClickedCustom131)
	ON_BN_CLICKED(IDC_CUSTOM132, &CDlgTab2::OnBnClickedCustom132)
	ON_BN_CLICKED(IDC_CUSTOM141, &CDlgTab2::OnBnClickedCustom141)
	ON_BN_CLICKED(IDC_CUSTOM142, &CDlgTab2::OnBnClickedCustom142)
	ON_BN_CLICKED(IDC_CUSTOM151, &CDlgTab2::OnBnClickedCustom151)
	ON_BN_CLICKED(IDC_CUSTOM152, &CDlgTab2::OnBnClickedCustom152)
	ON_BN_CLICKED(IDC_CUSTOM161, &CDlgTab2::OnBnClickedCustom161)
	ON_BN_CLICKED(IDC_CUSTOM162, &CDlgTab2::OnBnClickedCustom162)
	ON_BN_CLICKED(IDC_CUSTOM171, &CDlgTab2::OnBnClickedCustom171)
	ON_BN_CLICKED(IDC_CUSTOM172, &CDlgTab2::OnBnClickedCustom172)
	ON_BN_CLICKED(IDC_CUSTOM181, &CDlgTab2::OnBnClickedCustom181)
	ON_BN_CLICKED(IDC_CUSTOM182, &CDlgTab2::OnBnClickedCustom182)
	ON_BN_CLICKED(IDC_CUSTOM191, &CDlgTab2::OnBnClickedCustom191)
	ON_BN_CLICKED(IDC_CUSTOM192, &CDlgTab2::OnBnClickedCustom192)
	ON_BN_CLICKED(IDC_CUSTOM101, &CDlgTab2::OnBnClickedCustom101)
	ON_BN_CLICKED(IDC_CUSTOM102, &CDlgTab2::OnBnClickedCustom102)
END_MESSAGE_MAP()


// CDlgTab2 메시지 처리기입니다.

BOOL CDlgTab2::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	if (pMsg->message == WM_KEYDOWN && pMsg->wParam == VK_ESCAPE)
		return TRUE;
	return CDialogEx::PreTranslateMessage(pMsg);
}


#if 0
void CDlgTab2::OnBnClickedGetLteCategory()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	int nRet = 0;
	CString Cresult, Ctemp;
	uint8 lte_category;
	CFile helpfile;
	int pkt_len;
	int fd;
	int offset;
	CString CurPath;
	if (!m_Port.m_SerialComm.GetOpenFlag())
	{
		m_Port.m_SerialComm.DispError();
		return;
	}
	CurPath.SetString("/nv/item_files/modem/lte/common/lte_category");
	fd = CProtocolSetDlg::OpenFileHander(CurPath, O_RDONLY);
	if (fd == -1)
	{
		Ctemp.Format("File Open Failed, %s may not exist!", CurPath);
		AfxMessageBox(Ctemp);
		return;
	}

	offset = 0;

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
			AfxMessageBox("Receive Packet Fail", MB_ICONWARNING);
			return;
		}
		if (Response.efs2_rsp.read.diag_errno == ENOERR && Response.efs2_rsp.read.bytes_read != -1)
		{
			lte_category = Response.efs2_rsp.read.data[0];
			Ctemp.Format(_T("lte_category = %d\r\n"), lte_category);
			Cresult += Ctemp;
		}
		else
		{
			AfxMessageBox("Read File was Failed", MB_ICONWARNING);
			return;
		}

	}while (Response.efs2_rsp.read.bytes_read >= FS_DIAG_MAX_READ_REQ);

	CProtocolSetDlg::CloseFileHandle(fd);


#if 0
	Request.fs_op.header.cmd_code = DIAG_FS_OP_F;
	Request.fs_op.header.op= FS_DIAG_READ_FILE;
	StrCpy(Request.fs_op.read.filename.file, _T("/nv/item_files/modem/lte/common/lte_category"));
	Request.fs_op.read.filename.len = (uint8)strlen(Request.fs_op.read.filename.file)+1;
	Request.fs_op.read.seq_num = 0;
	pkt_len = Request.fs_op.read.filename.len + sizeof(fs_diag_read_req_type) - sizeof(Request.fs_op.read.filename.file);
	memset(&Response, 0x00, sizeof(diag_rsp_type));

	nRet = m_Port.AsyncTxRx(&Request, &Response, pkt_len, 1000, FALSE);
	
	if (nRet != RX_ACK || Response.cmd_code != DIAG_FS_OP_F)
	{
		AfxMessageBox(_T("Receive Packet Fail"));
		m_editStatus.SetWindowText(_T("Receive Packet Fail"));
		return;
	}
	if (Response.fs_op.fread.header.status == EFS1_OKAY_S)
	{
		lte_category = Response.fs_op.fread.block.data[0];
		Ctemp.Format(_T("lte_category = %d\r\n"), lte_category);
		Cresult += Ctemp;
	}

#endif

	m_editStatus.SetWindowText(_T("Received Packet Success!!"));
	m_editDisplay.SetWindowText(Cresult);
	PreActiveGetControlButton = IDC_GET_LTE_CATEGORY;
	//UpdateControlButton(IDC_SET_MODE_PREF);

}


void CDlgTab2::OnBnClickedSetLteCategory()
{
	int nRet = 0;
	uint8 lte_category;
	char *search_ptr, *temp_ptr;
	int pkt_len;
	fs_diag_data_block *pDataBlock;

	CString Crequest, Ctemp, Cresult;
	CString CurPath;
	int fd;
	int offset;
	int32 bytes_left;
	int32 req_write_len;
	unsigned char buffer[1];
	int buf_len;
	if (!m_Port.m_SerialComm.GetOpenFlag())
	{
		m_Port.m_SerialComm.DispError();
		return;
	}


	m_editDisplay.GetWindowText(Crequest);
	Crequest += _T("\r\n");

	search_ptr = LPSTR(LPCTSTR(Crequest));

	search_ptr = strstr(search_ptr, "lte_category =");
	if (search_ptr == NULL)
	{
		AfxMessageBox(_T("잘못된 문자열이 있습니다"));
		return;
	}
	search_ptr += strlen("lte_category =");
	temp_ptr = strstr(search_ptr, "\r\n");
	if (temp_ptr == NULL)
	{
		AfxMessageBox(_T("잘못된 문자열이 있습니다"));
		return;
	}
	*temp_ptr = 0;
	*(temp_ptr + 1) = 0;
	lte_category = atoi(search_ptr);

	buffer[0] = lte_category;
	buf_len = 1;

	CurPath.SetString("/nv/item_files/modem/lte/common/lte_category");
	fd = CProtocolSetDlg::OpenFileHander(CurPath, O_WRONLY);
	if (fd == -1)
	{
		Ctemp.Format("File Open Failed, %s may not exist!", CurPath);
		AfxMessageBox(Ctemp);
		return;
	}

	offset = 0;

	bytes_left = buf_len;

	do {
		Request.efs2_req.hdr.command_code = DIAG_SUBSYS_CMD_F;
		Request.efs2_req.hdr.subsys_id = DINAMIC_SELECT_FS;
		Request.efs2_req.hdr.subsys_cmd_code = EFS2_DIAG_WRITE;
		Request.efs2_req.write.fd = fd;
		Request.efs2_req.write.offset = offset;

		req_write_len = (bytes_left > FS_DIAG_MAX_WRITE_REQ) ? FS_DIAG_MAX_WRITE_REQ : bytes_left;

		memcpy(Request.efs2_req.write.data, buffer + offset, req_write_len);
		pkt_len = req_write_len + FPOS(efs2_diag_write_req_type, data);

		nRet = m_Port.AsyncTxRx(&Request, &Response, pkt_len, 1000, FALSE);

		if (nRet != RX_ACK || Response.cmd_code != DIAG_SUBSYS_CMD_F)
		{
			//	AfxMessageBox("Receive Packet Fail");
			break;
		}
		if (Response.efs2_rsp.write.diag_errno != NOERROR || Response.efs2_rsp.write.bytes_written == -1)
		{
			break;
		}

		offset += Response.efs2_rsp.write.bytes_written;
		bytes_left = buf_len - offset;

	} while (bytes_left > 0);

	CProtocolSetDlg::CloseFileHandle(fd);

#if 0
	Request.fs_op.header.cmd_code = DIAG_FS_OP_F;
	Request.fs_op.header.op = FS_DIAG_WRITE_FILE;
	StrCpy(Request.fs_op.fwrite.filename.file, "/nv/item_files/modem/lte/common/lte_category");
	Request.fs_op.fwrite.filename.len = (uint8)strlen(Request.fs_op.fwrite.filename.file) + 1;
	pDataBlock = (fs_diag_data_block*)(&Request.fs_op.fwrite.filename.file[0] + Request.fs_op.fwrite.filename.len);
	pDataBlock->len = sizeof(lte_category);
	pDataBlock->data[0] = lte_category;

	Request.fs_op.fwrite.seq_num = 0;
	Request.fs_op.fwrite.more = 0;
	Request.fs_op.fwrite.truncate = 1;
	Request.fs_op.fwrite.file_size = 1;
	
	pkt_len = sizeof(fs_diag_write_first_req_type) + Request.fs_op.fwrite.filename.len - sizeof(Request.fs_op.fwrite.filename.file) + pDataBlock->len + sizeof(pDataBlock->len);


	nRet = m_Port.AsyncTxRx(&Request, &Response, pkt_len, 1000, FALSE);

	if (nRet != RX_ACK || Response.cmd_code != DIAG_FS_OP_F || Response.fs_op.write.header.status != EFS1_OKAY_S)
	{
		AfxMessageBox(_T("Receive Packet Fail"));
		m_editStatus.SetWindowText(_T("Receive Packet Fail"));
		return;
	}
#endif
	
	AfxMessageBox(_T("Wirte Complete Succefully !"));

}

#endif

void CDlgTab2::OnBnClickedCustom101()
{
	CProtocolSetDlg::OnCustomBtnProcess(CUSTOM101_BUTTON);
}


void CDlgTab2::OnBnClickedCustom102()
{
	CProtocolSetDlg::OnCustomBtnProcess(CUSTOM102_BUTTON);
}


void CDlgTab2::OnBnClickedCustom111()
{
	CProtocolSetDlg::OnCustomBtnProcess(CUSTOM111_BUTTON);
}


void CDlgTab2::OnBnClickedCustom112()
{
 CProtocolSetDlg::OnCustomBtnProcess(CUSTOM112_BUTTON);
}


void CDlgTab2::OnBnClickedCustom121()
{
 CProtocolSetDlg::OnCustomBtnProcess(CUSTOM121_BUTTON);
}


void CDlgTab2::OnBnClickedCustom122()
{
 CProtocolSetDlg::OnCustomBtnProcess(CUSTOM122_BUTTON);
}


void CDlgTab2::OnBnClickedCustom131()
{
 CProtocolSetDlg::OnCustomBtnProcess(CUSTOM131_BUTTON);
}


void CDlgTab2::OnBnClickedCustom132()
{
 CProtocolSetDlg::OnCustomBtnProcess(CUSTOM132_BUTTON);
}


void CDlgTab2::OnBnClickedCustom141()
{
 CProtocolSetDlg::OnCustomBtnProcess(CUSTOM141_BUTTON);
}


void CDlgTab2::OnBnClickedCustom142()
{
	//CProtocolSetDlg::OnCustomBtnProcess(CUSTOM142_BUTTON);
}


void CDlgTab2::OnBnClickedCustom151()
{
 CProtocolSetDlg::OnCustomBtnProcess(CUSTOM151_BUTTON);
}


void CDlgTab2::OnBnClickedCustom152()
{
 CProtocolSetDlg::OnCustomBtnProcess(CUSTOM152_BUTTON);
}


void CDlgTab2::OnBnClickedCustom161()
{
 CProtocolSetDlg::OnCustomBtnProcess(CUSTOM161_BUTTON);
}


void CDlgTab2::OnBnClickedCustom162()
{
 CProtocolSetDlg::OnCustomBtnProcess(CUSTOM162_BUTTON);
}


void CDlgTab2::OnBnClickedCustom171()
{
 CProtocolSetDlg::OnCustomBtnProcess(CUSTOM171_BUTTON);
}


void CDlgTab2::OnBnClickedCustom172()
{
 CProtocolSetDlg::OnCustomBtnProcess(CUSTOM172_BUTTON);
}


void CDlgTab2::OnBnClickedCustom181()
{
 CProtocolSetDlg::OnCustomBtnProcess(CUSTOM181_BUTTON);
}


void CDlgTab2::OnBnClickedCustom182()
{
 CProtocolSetDlg::OnCustomBtnProcess(CUSTOM182_BUTTON);
}


void CDlgTab2::OnBnClickedCustom191()
{
 CProtocolSetDlg::OnCustomBtnProcess(CUSTOM191_BUTTON);
}


void CDlgTab2::OnBnClickedCustom192()
{
 CProtocolSetDlg::OnCustomBtnProcess(CUSTOM192_BUTTON);
}

