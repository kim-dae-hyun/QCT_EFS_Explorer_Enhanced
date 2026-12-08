
// MainFrm.h : CMainFrame 클래스의 인터페이스
//

#pragma once
#include "FileView.h"
#include "ClassView.h"
#include "OutputWnd.h"
#include "PropertiesWnd.h"

class CMainFrame : public CFrameWndEx
{
	
protected: // serialization에서만 만들어집니다.
	CMainFrame();
	DECLARE_DYNCREATE(CMainFrame)

// 특성입니다.
public:

// 작업입니다.
public:

// 재정의입니다.
public:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	virtual BOOL LoadFrame(UINT nIDResource, DWORD dwDefaultStyle = WS_OVERLAPPEDWINDOW | FWS_ADDTOTITLE, CWnd* pParentWnd = NULL, CCreateContext* pContext = NULL);

// 구현입니다.
public:
	virtual ~CMainFrame();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:  // 컨트롤 모음이 포함된 멤버입니다.
	CMFCMenuBar       m_wndMenuBar;
	CMFCToolBar       m_wndToolBar;
//	CMFCToolBar		  m_wndPortToolBar;
	CMFCStatusBar     m_wndStatusBar;
	CMFCToolBarImages m_UserImages;
//	CClassView        m_wndClassView;
	COutputWnd        m_wndOutput;

// 생성된 메시지 맵 함수
protected:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnViewCustomize();
	afx_msg LRESULT OnToolbarCreateNew(WPARAM wp, LPARAM lp);
	afx_msg void OnApplicationLook(UINT id);
	afx_msg void OnUpdateApplicationLook(CCmdUI* pCmdUI);
	afx_msg void OnSelchangeCombo();
	DECLARE_MESSAGE_MAP()

	BOOL CreateDockingWindows();
	void SetDockingWindowIcons(BOOL bHiColorIcons);
public:
	CPropertiesWnd    m_wndProperties;
	CFileView         m_wndFileView;
	CComboBox	m_ctrlCombo;
	//CMFCToolBarComboBoxButton m_ctrlCombo;
	
	BOOL AddCombo(CMFCToolBar* pToolBar, CComboBox* pComboBox, int nIndex, int cx, int cy, DWORD dwStyle, UINT nID);
	afx_msg void OnOpenComport();
	void OpenComportwithID(int nUSBPort_ID);
	afx_msg void OnTogglePort();

	HICON m_hIconConnect;
	HICON m_hIconDisconnect;

	afx_msg void OnClose();
	afx_msg void OnFileNew();
	afx_msg void OnButtonReset();
	afx_msg void OnButtonFacotryReset();
	CWinThread *pThreadPortMonitirng;
	afx_msg LRESULT OnPortDetached(WPARAM wParam, LPARAM lParam);
	BOOL bFS_efs_modem;
	virtual void OnUpdateFrameTitle(BOOL bAddToTitle);
};


