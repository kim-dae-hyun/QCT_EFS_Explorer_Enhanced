#pragma once
#include "afxwin.h"

#include "ProtocolSetDlg.h"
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
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	CProtocolSetDlg* pProtocolSetDlg;
	afx_msg void OnClose();
};
