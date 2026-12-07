// OpenningPopup.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "EFSExplorer2.h"
#include "OpenningPopup.h"
#include "afxdialogex.h"

// COpenningPopup 대화 상자입니다.
#define _DEF_DISPLAY_TIMER	1001
#define _DEF_FINISH_CHECK_TIMER 1002

#define _INTERVAL_DISPLAY 500
#define _INTERVAL_FINISH_CHECK 250


IMPLEMENT_DYNAMIC(COpenningPopup, CDialogEx)

COpenningPopup::COpenningPopup(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_OPENNING, pParent)
{
	pCViewTree = (CViewTree*)pParent;
}

COpenningPopup::~COpenningPopup()
{
}

void COpenningPopup::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_COPYING_MSG, mEditDisplay);
}


BEGIN_MESSAGE_MAP(COpenningPopup, CDialogEx)
	ON_WM_TIMER()
END_MESSAGE_MAP()


// COpenningPopup 메시지 처리기입니다.


BOOL COpenningPopup::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	
	SetTimer(_DEF_FINISH_CHECK_TIMER, _INTERVAL_FINISH_CHECK, NULL);

	CString OpenedFileName;
	OpenedFileName = pCViewTree->GetItemText(pCViewTree->mOpenedItem);
	DispMsg.Format("Openning %s.", OpenedFileName);
	mEditDisplay.SetWindowText(DispMsg);
	return TRUE;  // return TRUE unless you set the focus to a control
				  // 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


void COpenningPopup::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	static int nCnt = 0;
	if (nIDEvent == _DEF_FINISH_CHECK_TIMER)
	{
		if (pCViewTree->OpenningJobFinished)
		{
			KillTimer(_DEF_DISPLAY_TIMER);
			KillTimer(_DEF_FINISH_CHECK_TIMER);
			CDialogEx::OnOK();
		}
		else
		{
			mEditDisplay.SetSel(-1);
			mEditDisplay.ReplaceSel(".");
			nCnt++;
			if (nCnt > 75)
				mEditDisplay.SetWindowText(DispMsg);
		}
	}
	CDialogEx::OnTimer(nIDEvent);
}
