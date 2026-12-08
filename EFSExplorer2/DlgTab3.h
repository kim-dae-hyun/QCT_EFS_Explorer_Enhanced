#pragma once

// CDlgTab3 대화 상자입니다.


class CDlgTab3 : public CDialogEx
{
	DECLARE_DYNAMIC(CDlgTab3)

public:
	CDlgTab3(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDlgTab3();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_TAB3 };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedCustom211();
	afx_msg void OnBnClickedCustom212();
	afx_msg void OnBnClickedCustom221();
	afx_msg void OnBnClickedCustom222();
	afx_msg void OnBnClickedCustom231();
	afx_msg void OnBnClickedCustom232();
	afx_msg void OnBnClickedCustom241();
	afx_msg void OnBnClickedCustom242();
	afx_msg void OnBnClickedCustom251();
	afx_msg void OnBnClickedCustom252();
	afx_msg void OnBnClickedCustom261();
	afx_msg void OnBnClickedCustom262();
	afx_msg void OnBnClickedCustom271();
	afx_msg void OnBnClickedCustom272();
	afx_msg void OnBnClickedCustom281();
	afx_msg void OnBnClickedCustom282();
	afx_msg void OnBnClickedCustom291();
	afx_msg void OnBnClickedCustom292();
	afx_msg void OnBnClickedCustom201();
	afx_msg void OnBnClickedCustom202();
};
