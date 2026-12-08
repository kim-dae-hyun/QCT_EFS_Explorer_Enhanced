// CopyingPopup.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "EFSExplorer2.h"
#include "CopyingPopup.h"
#include "afxdialogex.h"
#include "MyDropTarget.h"

extern CEvent g_PopUpDlgEvent;

// CCopyingPopup 대화 상자입니다.

IMPLEMENT_DYNAMIC(CCopyingPopup, CDialogEx)

CCopyingPopup::CCopyingPopup(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_COPYINGPOPUP, pParent)
{
	pMyDropTarget = (CMyDropTarget*)pParent;
	g_PopUpDlgEvent.SetEvent();

}

CCopyingPopup::~CCopyingPopup()
{
}

void CCopyingPopup::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_COPYING_MSG, mEditDisplay);
	DDX_Control(pDX, IDC_PROGRESS1, mProgress);
}


BEGIN_MESSAGE_MAP(CCopyingPopup, CDialogEx)
	ON_MESSAGE(_PROGRESS_UPDATE_, &CCopyingPopup::OnProgressUpdate)
	ON_MESSAGE(_PROGRESS_CLOSE_, &CCopyingPopup::OnProgressClose)
END_MESSAGE_MAP()


// CCopyingPopup 메시지 처리기입니다.


BOOL CCopyingPopup::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	// TODO:  여기에 추가 초기화 작업을 추가합니다.

	CString StrTmp;

	mEditDisplay.SetWindowText(StrTmp);
	pMyDropTarget->HndCopyingPopupDlg = GetSafeHwnd();
	mProgress.SetRange(0, pMyDropTarget->CopyingTotalCnt);
	return TRUE;  // return TRUE unless you set the focus to a control
				  // 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


afx_msg LRESULT CCopyingPopup::OnProgressUpdate(WPARAM wParam, LPARAM lParam)
{
	mProgress.SetPos(wParam);
	CString StrTmp;

	int total = pMyDropTarget->CopyingTotalCnt;
	if (total >= 1)
	{
		StrTmp.Format("Copying %s -->%s ...\r\n (Copyied:%d/%d)  ", pMyDropTarget->CopyingPCFileName, pMyDropTarget->CopyedEfsFileName, wParam, pMyDropTarget->CopyingTotalCnt);
		mEditDisplay.SetWindowText(StrTmp);
	}
	return 0;
}


afx_msg LRESULT CCopyingPopup::OnProgressClose(WPARAM wParam, LPARAM lParam)
{
	CDialogEx::OnOK();
	return 0;
}
