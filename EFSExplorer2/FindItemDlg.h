#pragma once
#include "afxwin.h"


// CFindItemDlg 대화 상자입니다.

class CFindItemDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CFindItemDlg)

public:
	CFindItemDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CFindItemDlg();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_FIND_ITEM };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedOk();
	CEdit m_cedit_find_item;
	afx_msg void OnBnClickedFind();
	virtual BOOL OnInitDialog();
	CButton mCheckBox_MatchCase;
	CButton mCheckBoxIncludeFolder;
	CButton mCheckBoxIncludeFile;
};
