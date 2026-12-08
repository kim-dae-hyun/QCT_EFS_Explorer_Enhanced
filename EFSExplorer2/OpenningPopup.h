#pragma once
#include "afxwin.h"

#include "ViewTree.h"
// COpenningPopup 대화 상자입니다.

class COpenningPopup : public CDialogEx
{
	DECLARE_DYNAMIC(COpenningPopup)

public:
	COpenningPopup(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~COpenningPopup();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_OPENNING };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	CEdit mEditDisplay;
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	CViewTree *pCViewTree;
	CString DispMsg;
	int nCnt;
};
