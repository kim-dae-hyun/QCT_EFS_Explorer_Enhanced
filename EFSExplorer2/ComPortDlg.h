#pragma once
#include "afxwin.h"


// CComPortDlg 대화 상자입니다.
#ifndef FLAT_BUTTON_UI
#include "..\UI\WinXPButtonST.h"
#endif


class CComPortDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CComPortDlg)

public:
	CComPortDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CComPortDlg();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_COMPORT };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.
	HICON m_hIconConnect;
	HICON m_hIconDisconnect;

	DECLARE_MESSAGE_MAP()
public:
	CComboBox m_combo_usb_port;
//	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	int GetPortID();
	int GetPortID(CComboBox* p_combo_usb_port);
	virtual BOOL OnInitDialog();
	void DrawConnectStatus();
	afx_msg void OnPaint();
	afx_msg void OnBnClickedPortOpen();
	int m_nUSBPort_ID;
	afx_msg void OnBnClickedPortClose();
	afx_msg void OnBnClickedScan();
	void CloseDirHandle();
	CWinXPButtonST m_bnt_connect;
	void FlatButtonStyleInit();
	afx_msg void OnBnClickedConnect2();
	afx_msg void OnDropdownComboComport();
	afx_msg void OnBnClickedScanBtnModem();
	afx_msg void OnBnClickedScanBtnApp();
};
