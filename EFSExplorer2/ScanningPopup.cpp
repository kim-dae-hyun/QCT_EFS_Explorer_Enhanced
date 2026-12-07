// ScanningPopup.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "EFSExplorer2.h"
#include "ScanningPopup.h"
#include "afxdialogex.h"

#include "FileView.h"

#define _INTERVAL_FINISH_CHECK 250
#define _INTERVAL_ABANDON 15000

// CScanningPopup 대화 상자입니다.

IMPLEMENT_DYNAMIC(CScanningPopup, CDialogEx)
CScanningPopup::CScanningPopup(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_SCANNING, pParent)
{
	pFileView = (CFileView*)pParent;
}

CScanningPopup::~CScanningPopup()
{
}

void CScanningPopup::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_SCANNING_MSG, mEditDisplay);
}


BEGIN_MESSAGE_MAP(CScanningPopup, CDialogEx)
	ON_WM_TIMER()
END_MESSAGE_MAP()


// CScanningPopup 메시지 처리기입니다.


BOOL CScanningPopup::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	SetTimer(_DEF_FINISH_CHECK_TIMER, _INTERVAL_FINISH_CHECK, NULL);
	SetTimer(_DEF_ABANDON_TIMER, _INTERVAL_ABANDON, NULL);

	CString StrTmp;


	//StrTmp.Format("Saving %s -->%s ...\r\n Remaind Folder: %d  Saved Item: %d", pFileView->fullpath, pFileView->FolderNameforPC ,0, pFileView->nSavedFile);
	StrTmp.Format("Scanning..");
	mEditDisplay.SetWindowText(StrTmp);

	return TRUE;  // return TRUE unless you set the focus to a control
				  // 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


void CScanningPopup::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	CString StrTmp;

	if (nIDEvent == _DEF_FINISH_CHECK_TIMER)
	{
		if (pFileView->ScanningJobFinished)
		{
			KillTimer(_DEF_FINISH_CHECK_TIMER);
			OnOK();
		}
		else
		{
			mEditDisplay.SetSel(-1);
			mEditDisplay.ReplaceSel(".");
		}
	}
	else if (nIDEvent == _DEF_ABANDON_TIMER)
	{
		KillTimer(_DEF_FINISH_CHECK_TIMER);
		KillTimer(_DEF_ABANDON_TIMER);
		
		AfxMessageBox("Scanning Device was failed!!", MB_ICONWARNING);
		OnOK();

	}

	CDialogEx::OnTimer(nIDEvent);
}


void CScanningPopup::OnOK()
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	CDialogEx::OnOK();
}
