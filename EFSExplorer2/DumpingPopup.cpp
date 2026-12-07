// DumpingPopup.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "EFSExplorer2.h"
#include "DumpingPopup.h"
#include "afxdialogex.h"


#define _INTERVAL_DISPLAY 500
#define _INTERVAL_FINISH_CHECK 250

// DumpingPopup 대화 상자입니다.

extern CCriticalSection g_usercancel_cs;
IMPLEMENT_DYNAMIC(DumpingPopup, CDialogEx)

DumpingPopup::DumpingPopup(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_DUMPINGPOPUP, pParent)
{
	pFileView = (CFileView*)pParent;
}

DumpingPopup::~DumpingPopup()
{
}

void DumpingPopup::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_DUMPING_MSG, mEditDisplay);
}


BEGIN_MESSAGE_MAP(DumpingPopup, CDialogEx)
	ON_WM_TIMER()
	ON_WM_CLOSE()
END_MESSAGE_MAP()


// DumpingPopup 메시지 처리기입니다.


BOOL DumpingPopup::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	SetTimer(_DEF_DISPLAY_TIMER, _INTERVAL_DISPLAY, NULL);

	SetTimer(_DEF_FINISH_CHECK_TIMER, _INTERVAL_FINISH_CHECK, NULL);

	CString StrTmp;


	//StrTmp.Format("Saving %s -->%s ...\r\n Remaind Folder: %d  Saved Item: %d", pFileView->fullpath, pFileView->FolderNameforPC ,0, pFileView->nSavedFile);
	StrTmp.Format("Saving %s -->%s ...\r\n Saved Folder: %d  Saved File: %d", pFileView->searchPath, pFileView->FolderNameforPC, pFileView->nSavedFolder, pFileView->nSavedFile);
	mEditDisplay.SetWindowText(StrTmp);

	return TRUE;  // return TRUE unless you set the focus to a control
				  // 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


void DumpingPopup::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	CString StrTmp;
	if (nIDEvent == _DEF_DISPLAY_TIMER)
	{
		int total = pFileView->strFolderList.GetCount();
		if (total >= 1)
		{
			StrTmp.Format("Saving %s -->%s ...\r\n Saved Folder: %d  Saved File: %d", pFileView->searchPath, pFileView->FolderNameforPC , pFileView->nSavedFolder, pFileView->nSavedFile);
			mEditDisplay.SetWindowText(StrTmp);
		}
	}

	if (nIDEvent == _DEF_FINISH_CHECK_TIMER)
	{
		if (pFileView->SaveJobFinished)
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





void DumpingPopup::OnClose()
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	KillTimer(_DEF_DISPLAY_TIMER);
	KillTimer(_DEF_FINISH_CHECK_TIMER);

	g_usercancel_cs.Lock();
	pFileView->bCanceledByUser = TRUE;
	g_usercancel_cs.Unlock();
	CDialogEx::OnClose();
}
