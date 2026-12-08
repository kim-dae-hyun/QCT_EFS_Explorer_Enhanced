// ScanningPopup.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "EFSExplorer2.h"
#include "ScanningPopup.h"
#include "afxdialogex.h"

#include "FileView.h"

#define _INTERVAL_VIRTUAL_PROGRESS 1000

// CScanningPopup 대화 상자입니다.

extern CEvent g_PopUpDlgEvent;

IMPLEMENT_DYNAMIC(CScanningPopup, CDialogEx)
CScanningPopup::CScanningPopup(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_SCANNING, pParent)
{
	pFileView = (CFileView*)pParent;
	g_PopUpDlgEvent.SetEvent();
}

CScanningPopup::~CScanningPopup()
{
}

void CScanningPopup::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_PROGRESS_SCAN, mProgressScan);
}


BEGIN_MESSAGE_MAP(CScanningPopup, CDialogEx)
	ON_WM_TIMER()
	ON_MESSAGE(_PROGRESS_UPDATE_, &CScanningPopup::OnProgressUpdate)
	ON_MESSAGE(_PROGRESS_CLOSE_, &CScanningPopup::OnProgressClose)
	ON_WM_CLOSE()
END_MESSAGE_MAP()


// CScanningPopup 메시지 처리기입니다.
#define MAX_VALUE_PROGRESS				50

BOOL CScanningPopup::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	SetTimer(_DEF_VIRTUAL_PROGRESS_TIMER, _INTERVAL_VIRTUAL_PROGRESS, NULL);

	CString StrTmp;

	pFileView->HndScannPopupDlg = GetSafeHwnd();

	mProgressScan.SetRange(0, MAX_VALUE_PROGRESS);
	progress = 0;
	return TRUE;  // return TRUE unless you set the focus to a control
				  // 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


void CScanningPopup::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	CString StrTmp;

	if (nIDEvent == _DEF_VIRTUAL_PROGRESS_TIMER)
	{
		SetTimer(_DEF_VIRTUAL_PROGRESS_TIMER, _INTERVAL_VIRTUAL_PROGRESS, NULL);
		
		if(progress < MAX_VALUE_PROGRESS)
			mProgressScan.SetPos(progress++);
	}
	CDialogEx::OnTimer(nIDEvent);
}


void CScanningPopup::OnOK()
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	CDialogEx::OnOK();
}

afx_msg LRESULT CScanningPopup::OnProgressUpdate(WPARAM wParam, LPARAM lParam)
{
	if (progress < MAX_VALUE_PROGRESS)
		progress = (progress> (int)(MAX_VALUE_PROGRESS - wParam) ? progress++ : (MAX_VALUE_PROGRESS - wParam));
	mProgressScan.SetPos(progress);
	return 0;
}


afx_msg LRESULT CScanningPopup::OnProgressClose(WPARAM wParam, LPARAM lParam)
{
	KillTimer(_DEF_VIRTUAL_PROGRESS_TIMER);
	CDialogEx::OnOK();
	return 0;
}


void CScanningPopup::OnClose()
{
	// TODO: Add your message handler code here and/or call default
	CDialogEx::OnClose();
}
