#pragma once

#include "MyDropTarget.h"
#include "afxwin.h"
// CCopyingPopup 대화 상자입니다.

class CCopyingPopup : public CDialogEx
{
	DECLARE_DYNAMIC(CCopyingPopup)

public:
	CCopyingPopup(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CCopyingPopup();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_COPYINGPOPUP };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()

public:
	CMyDropTarget*  pMyDropTarget;

	virtual BOOL OnInitDialog();
	CEdit mEditDisplay;
	afx_msg void OnTimer(UINT_PTR nIDEvent);
};
