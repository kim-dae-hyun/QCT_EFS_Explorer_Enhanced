// CopyingPopup.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "EFSExplorer2.h"
#include "CopyingPopup.h"
#include "afxdialogex.h"
#include "MyDropTarget.h"


#define _INTERVAL_DISPLAY 500
#define _INTERVAL_FINISH_CHECK 250

// CCopyingPopup 대화 상자입니다.

IMPLEMENT_DYNAMIC(CCopyingPopup, CDialogEx)

CCopyingPopup::CCopyingPopup(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_COPYINGPOPUP, pParent)
{
	pMyDropTarget = (CMyDropTarget*)pParent;
}

CCopyingPopup::~CCopyingPopup()
{
}

void CCopyingPopup::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_COPYING_MSG, mEditDisplay);
}


BEGIN_MESSAGE_MAP(CCopyingPopup, CDialogEx)
	ON_WM_TIMER()
END_MESSAGE_MAP()


// CCopyingPopup 메시지 처리기입니다.


BOOL CCopyingPopup::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	SetTimer(_DEF_DISPLAY_TIMER, _INTERVAL_DISPLAY, NULL);

	SetTimer(_DEF_FINISH_CHECK_TIMER, _INTERVAL_FINISH_CHECK, NULL);

	CString StrTmp;

	mEditDisplay.SetWindowText(StrTmp);
	return TRUE;  // return TRUE unless you set the focus to a control
				  // 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


void CCopyingPopup::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	CString StrTmp;
	if (nIDEvent == _DEF_DISPLAY_TIMER)
	{
		int total = pMyDropTarget->CopyingTotalCnt;
		if (total >= 1)
		{
			StrTmp.Format("Copying %s -->%s ...\r\n (Copyied:%d/%d)  ", pMyDropTarget->CopyingPCFileName, pMyDropTarget->CopyedEfsFileName, pMyDropTarget->CopiedCnt, pMyDropTarget->CopyingTotalCnt);
			mEditDisplay.SetWindowText(StrTmp);
		}
	}

	if (nIDEvent == _DEF_FINISH_CHECK_TIMER)
	{
		if (pMyDropTarget->SaveJobFinished)
		{
			KillTimer(_DEF_DISPLAY_TIMER);
			KillTimer(_DEF_FINISH_CHECK_TIMER);
			CDialogEx::OnOK();
		}
		else
		{
			mEditDisplay.SetSel(-1);
			mEditDisplay.ReplaceSel(".");
		}
	}
	CDialogEx::OnTimer(nIDEvent);
}
