// NvDumppingPopup.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "EFSExplorer2.h"
#include "NvDumppingPopup.h"
#include "afxdialogex.h"
#include "Resource.h"

extern CEvent g_PopUpDlgEvent;

// NvDumppingPopup 대화 상자입니다.
extern CCriticalSection g_usercancel_cs;

IMPLEMENT_DYNAMIC(NvDumppingPopup, CDialogEx)

NvDumppingPopup::NvDumppingPopup(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_NV_DUMPPING, pParent)
{
	pProtocolSetDlg = (CProtocolSetDlg*)pParent;
	g_PopUpDlgEvent.SetEvent();

}

NvDumppingPopup::~NvDumppingPopup()
{
}

void NvDumppingPopup::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT_NV_DUMPPING, mEditDisplay);
	DDX_Control(pDX, IDC_PROGRESS_NVDUMP, mProgressNvDump);
}


BEGIN_MESSAGE_MAP(NvDumppingPopup, CDialogEx)
	ON_WM_CLOSE()
	ON_MESSAGE(_PROGRESS_UPDATE_, &NvDumppingPopup::OnProgressUpdate)
	ON_MESSAGE(_PROGRESS_CLOSE_, &NvDumppingPopup::OnProgressClose)
END_MESSAGE_MAP()


// NvDumppingPopup 메시지 처리기입니다.


BOOL NvDumppingPopup::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	// TODO:  여기에 추가 초기화 작업을 추가합니다.

	pProtocolSetDlg->HndNvDumpPopupDlg = GetSafeHwnd();
	mProgressNvDump.SetRange(0, pProtocolSetDlg->nvim_item_info2_table.GetCount());

	CString StrTmp;


	//StrTmp.Format("Saving %s -->%s ...\r\n Remaind Folder: %d  Saved Item: %d", pFileView->fullpath, pFileView->FolderNameforPC ,0, pFileView->nSavedFile);
	StrTmp.Format("Dumpping NV_ID: %d -->%s ...\r\n", pProtocolSetDlg->NvDumpNvID, pProtocolSetDlg->NvDumpPcFileName);
	mEditDisplay.SetWindowText(StrTmp);

	return TRUE;  // return TRUE unless you set the focus to a control
				  // 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void NvDumppingPopup::OnClose()
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	KillTimer(_DEF_DISPLAY_TIMER);
	KillTimer(_DEF_FINISH_CHECK_TIMER);

	g_usercancel_cs.Lock();
	pProtocolSetDlg->bCanceledByUser = TRUE;
	g_usercancel_cs.Unlock();

	CDialogEx::OnClose();
}


afx_msg LRESULT NvDumppingPopup::OnProgressUpdate(WPARAM wParam, LPARAM lParam)
{
	CString StrTmp;
	g_usercancel_cs.Lock();
	StrTmp.Format("Dumpping NV_ID: %d -->%s ...\r\n", pProtocolSetDlg->NvDumpNvID, pProtocolSetDlg->NvDumpPcFileName);
	g_usercancel_cs.Unlock();
	mEditDisplay.SetWindowText(StrTmp);

	mProgressNvDump.SetPos(wParam);
	return 0;
}


afx_msg LRESULT NvDumppingPopup::OnProgressClose(WPARAM wParam, LPARAM lParam)
{
	CDialogEx::OnOK();
	return 0;
}
