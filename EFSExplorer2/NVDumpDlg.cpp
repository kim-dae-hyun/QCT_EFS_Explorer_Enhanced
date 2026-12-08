// NVDumpDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "EFSExplorer2.h"
#include "NVDumpDlg.h"
#include "afxdialogex.h"

#include "FolderDlg.h"

// CNVDumpDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CNVDumpDlg, CDialogEx)

CNVDumpDlg::CNVDumpDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_DIALOG_NV_DUMP, pParent)
{
	pMyProtocolsetDlg = (CProtocolSetDlg*)pParent;

}

CNVDumpDlg::~CNVDumpDlg()
{
}

void CNVDumpDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CHECK_INC_ARRAY_ITEM, mArrayItem);
	DDX_Control(pDX, IDC_CHECK_INC_CUSTOM, mCustomItem);
	DDX_Control(pDX, IDC_CHECK_INC_QUALCOMM, mQualcommItem);
	DDX_Control(pDX, IDC_CHECK_OPEN_DUMP_FOLDER, mOpenDumpFolder);
	DDX_Control(pDX, IDC_EDIT_NVDUMP_PATH, mEditCtrlPath);
}


BEGIN_MESSAGE_MAP(CNVDumpDlg, CDialogEx)
	ON_BN_CLICKED(IDC_BUTTON_OPEN_NV_DUMP_PATH, &CNVDumpDlg::OnBnClickedButtonOpenNvDumpPath)
	ON_BN_CLICKED(ID_BUTTON_DUMP, &CNVDumpDlg::OnBnClickedButtonDump)
END_MESSAGE_MAP()


// CNVDumpDlg 메시지 처리기입니다.


BOOL CNVDumpDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	mQualcommItem.SetCheck(TRUE);
	mCustomItem.SetCheck(TRUE);
	mArrayItem.SetCheck(FALSE);
	mOpenDumpFolder.SetCheck(TRUE);


	return TRUE;  // return TRUE unless you set the focus to a control
				  // 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


void CNVDumpDlg::OnBnClickedButtonOpenNvDumpPath()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	LPCTSTR lpszTitle = _T("Select folder for saving EFS items");
	UINT	uFlags = BIF_RETURNONLYFSDIRS | BIF_USENEWUI;
	CFolderDialog dlg(lpszTitle, pMyProtocolsetDlg->NvDumpPcPath, this, uFlags);

	if (IDOK != dlg.DoModal())
		return;

	selPcPath = dlg.GetFolderPath();
	mEditCtrlPath.SetWindowTextA(selPcPath);
}


void CNVDumpDlg::OnBnClickedButtonDump()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if (selPcPath.IsEmpty())
	{
		AfxMessageBox("Path is not available!", MB_ICONWARNING);
		return;
	}
	pMyProtocolsetDlg->NvDumpPcPath = selPcPath;
	pMyProtocolsetDlg->bIncludeArrayItem = mArrayItem.GetCheck();
	pMyProtocolsetDlg->bOpenDumpFolder = mOpenDumpFolder.GetCheck();
	OnOK();

}
