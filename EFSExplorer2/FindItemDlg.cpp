// FindItemDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "EFSExplorer2.h"
#include "FindItemDlg.h"
#include "afxdialogex.h"
#include "MainFrm.h"


// CFindItemDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CFindItemDlg, CDialogEx)

CFindItemDlg::CFindItemDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_DIALOG_FIND_ITEM, pParent)
{

}

CFindItemDlg::~CFindItemDlg()
{
}

void CFindItemDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT_FIND_ITEM, m_cedit_find_item);
	DDX_Control(pDX, IDC_CHECK_MATCH_CASE, mCheckBox_MatchCase);
	DDX_Control(pDX, IDC_CHECK_INCLUDE_FOLDER, mCheckBoxIncludeFolder);
	DDX_Control(pDX, IDC_CHECK_INCLUDE_FILE, mCheckBoxIncludeFile);
}


BEGIN_MESSAGE_MAP(CFindItemDlg, CDialogEx)
	ON_BN_CLICKED(ID_FIND, &CFindItemDlg::OnBnClickedFind)
END_MESSAGE_MAP()


// CFindItemDlg 메시지 처리기입니다.

void CFindItemDlg::OnBnClickedFind()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString FindString;
	int index = ((CMainFrame*)AfxGetMainWnd())->m_wndFileView.mActiveDlgIndex;
	m_cedit_find_item.GetWindowTextA(FindString);
	if(FindString.IsEmpty())
	{
		//CDialogEx::OnCancel();
		AfxMessageBox("Finde item was not set!!", MB_ICONWARNING);
		return;
	}

	((CMainFrame*)AfxGetMainWnd())->m_wndFileView.strFindItem[index] = FindString;
	((CMainFrame*)AfxGetMainWnd())->m_wndFileView.bMatchCase = mCheckBox_MatchCase.GetCheck();
	((CMainFrame*)AfxGetMainWnd())->m_wndFileView.bIncludeFolder = mCheckBoxIncludeFolder.GetCheck();
	((CMainFrame*)AfxGetMainWnd())->m_wndFileView.bIncludeFile = mCheckBoxIncludeFile.GetCheck();

	if (mCheckBoxIncludeFolder.GetCheck() == FALSE && mCheckBoxIncludeFile.GetCheck() == FALSE)
	{
		AfxMessageBox("One of Folder and File should be checked!!", MB_ICONWARNING);
		return;
	}

	if (mCheckBoxIncludeFolder.GetCheck() == FALSE && mCheckBoxIncludeFile.GetCheck() == FALSE)
	{
		AfxMessageBox("One of Folder and File should be checked!!", MB_ICONWARNING);
		return;
	}


	CDialogEx::OnOK();
}


BOOL CFindItemDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	m_cedit_find_item.SetFocus();
	mCheckBoxIncludeFolder.SetCheck(TRUE);
	mCheckBoxIncludeFile.SetCheck(TRUE);
	
	return TRUE;  // return TRUE unless you set the focus to a control
				  // 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}
