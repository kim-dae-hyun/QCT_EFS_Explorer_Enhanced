#pragma once


// CDlgTab2 대화 상자입니다.

class CDlgTab2 : public CDialogEx
{
	DECLARE_DYNAMIC(CDlgTab2)

public:
	CDlgTab2(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDlgTab2();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_TAB2 };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedGetLteCategory();
	afx_msg void OnBnClickedSetLteCategory();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnBnClickedCustom111();
	afx_msg void OnBnClickedCustom112();
	afx_msg void OnBnClickedCustom121();
	afx_msg void OnBnClickedCustom122();
	afx_msg void OnBnClickedCustom131();
	afx_msg void OnBnClickedCustom132();
	afx_msg void OnBnClickedCustom141();
	afx_msg void OnBnClickedCustom142();
	afx_msg void OnBnClickedCustom151();
	afx_msg void OnBnClickedCustom152();
	afx_msg void OnBnClickedCustom161();
	afx_msg void OnBnClickedCustom162();
	afx_msg void OnBnClickedCustom171();
	afx_msg void OnBnClickedCustom172();
	afx_msg void OnBnClickedCustom181();
	afx_msg void OnBnClickedCustom182();
	afx_msg void OnBnClickedCustom191();
	afx_msg void OnBnClickedCustom192();
	afx_msg void OnBnClickedCustom101();
	afx_msg void OnBnClickedCustom102();
};
