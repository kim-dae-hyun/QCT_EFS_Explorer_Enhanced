#pragma once


// CDlgTab1 대화 상자입니다.

class CDlgTab1 : public CDialogEx
{
	DECLARE_DYNAMIC(CDlgTab1)

public:
	CDlgTab1(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDlgTab1();
	
// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_TAB1 };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedGetModePref();
	afx_msg void OnBnClickedSetModePref();
	afx_msg void OnBnClickedGetNetSelModePref();
	afx_msg void OnBnClickedSetNetSelModePref();
	afx_msg void OnBnClickedGetSvcDomainPref();
	afx_msg void OnBnClickedSetSvcDomainPref();
	afx_msg void OnBnClickedGetSecurity();
	afx_msg void OnBnClickedSetSecurity();
	afx_msg void OnBnClickedGetBandPref();
	afx_msg void OnBnClickedSetBandPref();
	afx_msg void OnBnClickedGetGcfFlag();
	afx_msg void OnBnClickedSetGcfFlag();
	afx_msg void OnBnClickedGetRxDiversity();
	afx_msg void OnBnClickedSetRxDiversity();
	afx_msg void OnBnClickedGetLTEBandPref();
	afx_msg void OnBnClickedSetLTEBandPref();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	CString GetHelpStringFromXml(CString strElement);
	afx_msg void OnBnClickedGetLteCategory();
	afx_msg void OnBnClickedGetAcqOrderPref();
	afx_msg void OnBnClickedSetAcqOrderPref();
	afx_msg void OnBnClickedSetLteCategory();
//	afx_msg void OnBnClickedCustom001();
//	afx_msg void OnBnClickedCustom002();
//	afx_msg void OnBnClickedCustom011();
//	afx_msg void OnBnClickedCustom012();
//	afx_msg void OnBnClickedCustom021();
//	afx_msg void OnBnClickedCustom022();
//	afx_msg void OnBnClickedCustom031();
//	afx_msg void OnBnClickedCustom032();
//	afx_msg void OnBnClickedCustom041();
//	afx_msg void OnBnClickedCustom042();
//	afx_msg void OnBnClickedCustom051();
//	afx_msg void OnBnClickedCustom052();
//	afx_msg void OnBnClickedCustom061();
//	afx_msg void OnBnClickedCustom062();
//	afx_msg void OnBnClickedCustom071();
//	afx_msg void OnBnClickedCustom072();
//	afx_msg void OnBnClickedCustom081();
//	afx_msg void OnBnClickedCustom082();
//	afx_msg void OnBnClickedCustom091();
//	afx_msg void OnBnClickedCustom092();
};
