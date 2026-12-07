// ProtocolSetDlg.h : header file
//

#if !defined(AFX_ProtocolSetDLG_H__A2362E92_A861_4EC1_9ABA_22738D3D8B46__INCLUDED_)
#define AFX_ProtocolSetDLG_H__A2362E92_A861_4EC1_9ABA_22738D3D8B46__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "Resource.h"

#ifndef FLAT_BUTTON_UI
#include "..\UI\WinXPButtonST.h"
#endif

#include "SysUtil.h"

#include "DlgTab1.h"
#include "DlgTab2.h"
#include "DlgTab3.h"
#include "tinyxml2.h"

#include "..\Communication\nvi_items.h"

/////////////////////////////////////////////////////////////////////////////
// CProtocolSetDlg dialog

class CProtocolSetDlg : public CDialog
{
// Construction
public:
	CProtocolSetDlg(CWnd* pParent = NULL);	// standard constructor
	virtual ~CProtocolSetDlg();

	static CString ConvertDataFormat(int data_type, byte* source, int length);
	static int UpdateSetData(void);
	void UpdateControlButton(int idc_number);
	bool bubble_sort_short(unsigned short data[], int n);
	bool bubble_sort_long(unsigned long data[], int n);
	void DrawConnectStatus(void);
	void FlatButtonStyleInit(void);

	byte m_display_data[256];

	int m_nUSBPort_ID;
	int GetPortID(void);

// Dialog Data
	//{{AFX_DATA(CProtocolSetDlg)
	enum { IDD = IDD_PROTOCOLSET_DIALOG };
	CComboBox	m_combo_usb_port;

	CEdit	m_edit_nv_id;
	CWinXPButtonST	m_btnConnect;
	CButton	m_ctrlUSB;
	CButton	m_ctrlCOM1;
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CProtocolSetDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	HICON m_hIconConnect;
	HICON m_hIconDisconnect;
	HICON m_hIcon;

	// Generated message map functions
	//{{AFX_MSG(CProtocolSetDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnRadioUsb();
	afx_msg void OnRadioUart();
	afx_msg void OnConnect();
	afx_msg void OnDisconnect();
	afx_msg void OnReset();
	afx_msg void OnClose();
	afx_msg void OnButtonGetNv();
	afx_msg void OnButtonSetNv();
	afx_msg void OnSelendokComboNvDataType();
	afx_msg void OnChangeEditNvitemId();
	afx_msg void OnFactory();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	unsigned char* m_nv_data;
	CTabCtrl m_TabCtrl;
	CDlgTab1 m_dlgtab1;
	CDlgTab2 m_dlgtab2;
	CDlgTab3 m_dlgtab3;

	CDialogEx *m_pPreDlgTab;
	afx_msg void OnTcnSelchangeTab(NMHDR *pNMHDR, LRESULT *pResult);
	CString StrMsgBox;

	void UpdateCustomButtonData();
	static unsigned int OpenFileHander(CString CurPath, unsigned int oflag);
	static void CloseFileHandle(int fd);
	static void OnCustomBtnProcess(int btn_id);
	afx_msg void OnBnClickedButtonDumpNv();
	BOOL NvDumpJobFinished;
	int NvDumpNvID;
	CString NvDumpPcPath;
	CString NvDumpPcFileName;
	BOOL bIncludeArrayItem;
	BOOL bOpenDumpFolder;
	CArray <nvim_item_info2_type, nvim_item_info2_type&>  nvim_item_info2_table;


	void GetAndSortNvDataFromXML();
	CStatic mStaticEditHexCol;
	afx_msg void OnDropdownComboUsbPort();
	afx_msg void OnBnClickedButton2();
	afx_msg void OnBnClickedButtonEditCustomMenu();
	int m_nv_data_length;
	CString EditToolName;
	BOOL bCanceledByUser;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_ProtocolSetDLG_H__A2362E92_A861_4EC1_9ABA_22738D3D8B46__INCLUDED_)
#include "afxcmn.h"
#include "afxwin.h"
