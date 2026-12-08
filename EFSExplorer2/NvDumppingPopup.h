#pragma once
#include "afxwin.h"

#include "ProtocolSetDlg.h"
#include "afxcmn.h"
// NvDumppingPopup 대화 상자입니다.

class NvDumppingPopup : public CDialogEx
{
	DECLARE_DYNAMIC(NvDumppingPopup)

public:
	NvDumppingPopup(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~NvDumppingPopup();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_NV_DUMPPING };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	CEdit mEditDisplay;
	virtual BOOL OnInitDialog();
	CProtocolSetDlg* pProtocolSetDlg;
	afx_msg void OnClose();
	CProgressCtrl mProgressNvDump;
protected:
	afx_msg LRESULT OnProgressUpdate(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnProgressClose(WPARAM wParam, LPARAM lParam);
};
