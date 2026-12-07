#pragma once
#include "afxwin.h"


// FsSelectDlg 대화 상자입니다.

class FsSelectDlg : public CDialogEx
{
	DECLARE_DYNAMIC(FsSelectDlg)

public:
	FsSelectDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~FsSelectDlg();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_FS_SELECT };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	CButton m_radio_fs;
	afx_msg void OnBnClickedOk();
};
