// FsSelectDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "EFSExplorer2.h"
#include "FsSelectDlg.h"
#include "afxdialogex.h"

#include"MainFrm.h"

// FsSelectDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(FsSelectDlg, CDialogEx)

FsSelectDlg::FsSelectDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_DIALOG_FS_SELECT, pParent)
{

}

FsSelectDlg::~FsSelectDlg()
{
}

void FsSelectDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_RADIO_FS, m_radio_fs);
}


BEGIN_MESSAGE_MAP(FsSelectDlg, CDialogEx)
	ON_BN_CLICKED(IDOK, &FsSelectDlg::OnBnClickedOk)
END_MESSAGE_MAP()


// FsSelectDlg 메시지 처리기입니다.


BOOL FsSelectDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.

	m_radio_fs.SetCheck(TRUE);
	return TRUE;  // return TRUE unless you set the focus to a control
				  // 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


void FsSelectDlg::OnBnClickedOk()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	((CMainFrame*)AfxGetMainWnd())->bFS_efs_modem = m_radio_fs.GetCheck();
	CDialogEx::OnOK();
}
