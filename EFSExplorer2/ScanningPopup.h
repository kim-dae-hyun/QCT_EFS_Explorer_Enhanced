#pragma once
#include "FileView.h"
#include "afxwin.h"
#include "afxcmn.h"


// CScanningPopup 대화 상자입니다.

class CScanningPopup : public CDialogEx
{
	DECLARE_DYNAMIC(CScanningPopup)

public:
	CScanningPopup(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CScanningPopup();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_SCANNING };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	CFileView *pFileView;
	virtual void OnOK();
	CProgressCtrl mProgressScan;
	int progress;

protected:
	afx_msg LRESULT OnProgressUpdate(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnProgressClose(WPARAM wParam, LPARAM lParam);
public:
	afx_msg void OnClose();
};
