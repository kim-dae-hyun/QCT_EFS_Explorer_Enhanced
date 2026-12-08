#pragma once
#include "afxwin.h"


// CNVDumpDlg 대화 상자입니다.
#include "ProtocolSetDlg.h"

class CNVDumpDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CNVDumpDlg)

public:
	CNVDumpDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CNVDumpDlg();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_NV_DUMP };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedButtonOpenNvDumpPath();
	CString selPcPath;
	afx_msg void OnBnClickedButtonDump();
	CButton mArrayItem;
	CButton mCustomItem;
	CButton mQualcommItem;
	CButton mOpenDumpFolder;
	CEdit mEditCtrlPath;
	CProtocolSetDlg* pMyProtocolsetDlg;
};
