#pragma once
#include "FileView.h"
#include "afxwin.h"
#include "afxcmn.h"

// DumpingPopup 대화 상자입니다.

class DumpingPopup : public CDialogEx
{
	DECLARE_DYNAMIC(DumpingPopup)

public:
	DumpingPopup(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~DumpingPopup();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DUMPINGPOPUP };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	CFileView *pFileView;
	CEdit mEditDisplay;
	afx_msg void OnClose();
	CProgressCtrl mProgress;
	int progress;
protected:
	afx_msg LRESULT OnProgressUpdate(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnProgressClose(WPARAM wParam, LPARAM lParam);
};
