
// MainFrm.cpp : CMainFrame 클래스의 구현
//

#include "stdafx.h"
#include "EFSExplorer2.h"

#include "MainFrm.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

#include "ComPortDlg.h"

#include "..\Communication\EnumSerial.h"
#include "..\Communication\Port.h"
#include "..\Communication\Diagpkt.h"
#include "..\Communication\lgit_rf_diag.h"


#include"EFSExplorer2Doc.h"
#include"EFSExplorer2View.h"

extern CPort	m_Port;
extern diag_req_type	Request;
extern diag_rsp_type	Response;

// CMainFrame

IMPLEMENT_DYNCREATE(CMainFrame, CFrameWndEx)


UINT ThreadPortMonitirng(LPVOID pParam);

CEvent g_event_port(FALSE, TRUE);
bool g_exit_port_monitoring = FALSE;

const int  iMaxUserToolbars = 10;
const UINT uiFirstUserToolBarId = AFX_IDW_CONTROLBAR_FIRST + 40;
const UINT uiLastUserToolBarId = uiFirstUserToolBarId + iMaxUserToolbars - 1;

BEGIN_MESSAGE_MAP(CMainFrame, CFrameWndEx)
	ON_WM_CREATE()
	ON_COMMAND(ID_VIEW_CUSTOMIZE, &CMainFrame::OnViewCustomize)
	ON_REGISTERED_MESSAGE(AFX_WM_CREATETOOLBAR, &CMainFrame::OnToolbarCreateNew)
	ON_COMMAND_RANGE(ID_VIEW_APPLOOK_WIN_2000, ID_VIEW_APPLOOK_WINDOWS_7, &CMainFrame::OnApplicationLook)
	ON_UPDATE_COMMAND_UI_RANGE(ID_VIEW_APPLOOK_WIN_2000, ID_VIEW_APPLOOK_WINDOWS_7, &CMainFrame::OnUpdateApplicationLook)
	ON_CBN_SELCHANGE(ID_COMBO, OnSelchangeCombo)
	ON_COMMAND(ID_OPEN_COMPORT, &CMainFrame::OnOpenComport)
	ON_COMMAND(ID_TOGGLE_PORT, &CMainFrame::OnTogglePort)
	ON_WM_CLOSE()
	ON_COMMAND(ID_FILE_NEW, &CMainFrame::OnFileNew)
	ON_COMMAND(ID_BUTTON_RESET, &CMainFrame::OnButtonReset)
	ON_COMMAND(ID_BUTTON_FACOTRY_RESET, &CMainFrame::OnButtonFacotryReset)
	ON_MESSAGE(_PORT_WAS_DETACHED_, &CMainFrame::OnPortDetached)  // 사용자정의 메시지핸들러 수동 입력


END_MESSAGE_MAP()

static UINT indicators[] =
{
	ID_SEPARATOR,
	//ID_INDICATOR_CONNECT,
	ID_INDICATOR_CAPS,
	ID_INDICATOR_NUM,
	ID_INDICATOR_SCRL,
};

// CMainFrame 생성/소멸
CEvent g_event_port_exit(FALSE, TRUE);

CMainFrame::CMainFrame()
{
	// TODO: 여기에 멤버 초기화 코드를 추가합니다.
	theApp.m_nAppLook = theApp.GetInt(_T("ApplicationLook"), ID_VIEW_APPLOOK_VS_2008);
	bFS_efs_modem = TRUE;
}

CMainFrame::~CMainFrame()
{
	g_exit_port_monitoring = TRUE;
	g_event_port.SetEvent();
	g_event_port_exit.Lock();
}

int CMainFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CFrameWndEx::OnCreate(lpCreateStruct) == -1)
		return -1;

	BOOL bNameValid;

	if (!m_wndMenuBar.Create(this))
	{
		TRACE0("메뉴 모음을 만들지 못했습니다.\n");
		return -1;      // 만들지 못했습니다.
	}

	m_wndMenuBar.SetPaneStyle(m_wndMenuBar.GetPaneStyle() | CBRS_SIZE_DYNAMIC | CBRS_TOOLTIPS | CBRS_FLYBY);

	// 메뉴 모음을 활성화해도 포커스가 이동하지 않게 합니다.
	CMFCPopupMenu::SetForceMenuFocus(FALSE);


	if (!m_wndToolBar.CreateEx(this, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP | CBRS_GRIPPER | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC, CRect(1,1,1,1), theApp.m_bHiColorIcons ? IDR_MAINFRAME_256 : IDR_MAINFRAME) ||
		!m_wndToolBar.LoadToolBar(theApp.m_bHiColorIcons ? IDR_MAINFRAME_256 : IDR_MAINFRAME))
	{
		TRACE0("도구 모음을 만들지 못했습니다.\n");
		return -1;      // 만들지 못했습니다.
	}
	
	CString strToolBarName;
	bNameValid = strToolBarName.LoadString(IDS_TOOLBAR_STANDARD);
	ASSERT(bNameValid);
	m_wndToolBar.SetWindowText(strToolBarName);
	

	CString strCustomize;
	bNameValid = strCustomize.LoadString(IDS_TOOLBAR_CUSTOMIZE);
	ASSERT(bNameValid);
	m_wndToolBar.EnableCustomizeButton(FALSE, ID_VIEW_CUSTOMIZE, strCustomize);

	// 사용자 정의 도구 모음 작업을 허용합니다.
	InitUserToolbars(NULL, uiFirstUserToolBarId, uiLastUserToolBarId);

	if (!m_wndStatusBar.Create(this))
	{
		TRACE0("상태 표시줄을 만들지 못했습니다.\n");
		return -1;      // 만들지 못했습니다.
	}
	m_wndStatusBar.SetIndicators(indicators, sizeof(indicators)/sizeof(UINT));
	//m_wndStatusBar.SetPaneText(0, "Not Connected");

	

#if 0
	if (!m_wndPortToolBar.CreateEx(this, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP | CBRS_GRIPPER | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC) ||
		!m_wndPortToolBar.LoadToolBar(IDR_PORT_MENU))
	{
		TRACE0("도구 모음을 만들지 못했습니다.\n");
		return -1;      // 만들지 못했습니다.
	}
	m_wndPortToolBar.SetWindowText("PORT");
//	m_wndPortToolBar.EnableCustomizeButton(FALSE, ID_VIEW_CUSTOMIZE, "CUSTOMIZE");



	AddCombo(&m_wndPortToolBar, &m_ctrlCombo, 3, 80, 180, WS_CHILD| CBRS_TOP| CBS_DROPDOWNLIST |
		CBS_AUTOHSCROLL | WS_VSCROLL | CBS_HASSTRINGS, ID_COMBO);

//	m_wndPortToolBar.LoadBitmap(IDB_PORT_CONNECT, 0, 0, TRUE);
	//m_wndPortToolBar.SetIcon(m_hIconDisconnect, FALSE);
#endif

	// TODO: 도구 모음 및 메뉴 모음을 도킹할 수 없게 하려면 이 다섯 줄을 삭제하십시오.
	m_wndMenuBar.EnableDocking(CBRS_ALIGN_ANY);
	m_wndToolBar.EnableDocking(CBRS_ALIGN_ANY);
	//m_wndPortToolBar.EnableDocking(CBRS_ALIGN_ANY);

	EnableDocking(CBRS_ALIGN_ANY);
	DockPane(&m_wndMenuBar);
	DockPane(&m_wndToolBar);
	//DockPane(&m_wndPortToolBar);

	// Visual Studio 2005 스타일 도킹 창 동작을 활성화합니다.
	CDockingManager::SetDockingMode(DT_SMART);
	// Visual Studio 2005 스타일 도킹 창 자동 숨김 동작을 활성화합니다.
	EnableAutoHidePanes(CBRS_ALIGN_ANY);

	// 메뉴 항목 이미지를 로드합니다(표준 도구 모음에 없음).
	CMFCToolBar::AddToolBarForImageCollection(IDR_MENU_IMAGES, theApp.m_bHiColorIcons ? IDB_MENU_IMAGES_24 : 0);

	// 도킹 창을 만듭니다.
	if (!CreateDockingWindows())
	{
		TRACE0("도킹 창을 만들지 못했습니다.\n");
		return -1;
	}

	m_wndFileView.EnableDocking(CBRS_ALIGN_ANY);
//	m_wndClassView.EnableDocking(CBRS_ALIGN_ANY);
	DockPane(&m_wndFileView);
	CDockablePane* pTabbedBar = NULL;
//	m_wndClassView.AttachToTabWnd(&m_wndFileView, DM_SHOW, TRUE, &pTabbedBar);
//	m_wndOutput.EnableDocking(CBRS_ALIGN_ANY);
//	DockPane(&m_wndOutput);
	m_wndProperties.EnableDocking(CBRS_ALIGN_ANY);
	DockPane(&m_wndProperties);

	// 보관된 값에 따라 비주얼 관리자 및 스타일을 설정합니다.
	OnApplicationLook(theApp.m_nAppLook);

	// 도구 모음 및 도킹 창 메뉴 바꾸기를 활성화합니다.
	EnablePaneMenu(TRUE, ID_VIEW_CUSTOMIZE, strCustomize, ID_VIEW_TOOLBAR);
	
	// 빠른(<Alt> 키를 누른 채 끌기) 도구 모음 사용자 지정을 활성화합니다.
	CMFCToolBar::EnableQuickCustomization();

	if (CMFCToolBar::GetUserImages() == NULL)
	{
		// 사용자 정의 도구 모음 이미지를 로드합니다.
		if (m_UserImages.Load(_T(".\\UserImages.bmp")))
		{
			CMFCToolBar::SetUserImages(&m_UserImages);
		}
	}

	// 메뉴 개인 설정을 활성화합니다(가장 최근에 사용한 명령).
	// TODO: 사용자의 기본 명령을 정의하여 각 풀다운 메뉴에 하나 이상의 기본 명령을 포함시킵니다.
	CList<UINT, UINT> lstBasicCommands;

	lstBasicCommands.AddTail(ID_FILE_NEW);
	lstBasicCommands.AddTail(ID_FILE_OPEN);
	lstBasicCommands.AddTail(ID_FILE_SAVE);
	lstBasicCommands.AddTail(ID_FILE_PRINT);
	lstBasicCommands.AddTail(ID_APP_EXIT);
	lstBasicCommands.AddTail(ID_EDIT_CUT);
	lstBasicCommands.AddTail(ID_EDIT_COPY);
	lstBasicCommands.AddTail(ID_EDIT_PASTE);
	lstBasicCommands.AddTail(ID_EDIT_UNDO);
	lstBasicCommands.AddTail(ID_APP_ABOUT);
	lstBasicCommands.AddTail(ID_VIEW_STATUS_BAR);
	lstBasicCommands.AddTail(ID_VIEW_TOOLBAR);
	lstBasicCommands.AddTail(ID_VIEW_APPLOOK_OFF_2003);
	lstBasicCommands.AddTail(ID_VIEW_APPLOOK_VS_2005);
	lstBasicCommands.AddTail(ID_VIEW_APPLOOK_OFF_2007_BLUE);
	lstBasicCommands.AddTail(ID_VIEW_APPLOOK_OFF_2007_SILVER);
	lstBasicCommands.AddTail(ID_VIEW_APPLOOK_OFF_2007_BLACK);
	lstBasicCommands.AddTail(ID_VIEW_APPLOOK_OFF_2007_AQUA);
	lstBasicCommands.AddTail(ID_VIEW_APPLOOK_WINDOWS_7);
	lstBasicCommands.AddTail(ID_SORTING_SORTALPHABETIC);
	lstBasicCommands.AddTail(ID_SORTING_SORTBYTYPE);
	lstBasicCommands.AddTail(ID_SORTING_SORTBYACCESS);
	lstBasicCommands.AddTail(ID_SORTING_GROUPBYTYPE);

	
	CMFCToolBar::SetBasicCommands(lstBasicCommands);
	// 창 제목 표시줄에서 문서 이름 및 응용 프로그램 이름의 순서를 전환합니다.
	// 문서 이름이 축소판 그림과 함께 표시되므로 작업 표시줄의 기능성이 개선됩니다.
	ModifyStyle(0, FWS_PREFIXTITLE);

	pThreadPortMonitirng = ::AfxBeginThread(ThreadPortMonitirng, this, THREAD_PRIORITY_LOWEST);

	return 0;
}

BOOL CMainFrame::PreCreateWindow(CREATESTRUCT& cs)
{
	if( !CFrameWndEx::PreCreateWindow(cs) )
		return FALSE;
	// TODO: CREATESTRUCT cs를 수정하여 여기에서
	//  Window 클래스 또는 스타일을 수정합니다.

	return TRUE;
}

BOOL CMainFrame::CreateDockingWindows()
{
	BOOL bNameValid;

	// 클래스 뷰를 만듭니다.
	CString strClassView;
	bNameValid = strClassView.LoadString(IDS_CLASS_VIEW);
	ASSERT(bNameValid);
//	if (!m_wndClassView.Create(strClassView, this, CRect(0, 0, 200, 200), TRUE, ID_VIEW_CLASSVIEW, WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | WS_CLIPCHILDREN | CBRS_LEFT | CBRS_FLOAT_MULTI))
//	{
	//	TRACE0("클래스 뷰 창을 만들지 못했습니다.\n");
	//	return FALSE; // 만들지 못했습니다.
	//}

	// 파일 뷰를 만듭니다.
	CString strFileView;
	bNameValid = strFileView.LoadString(IDS_FILE_VIEW);
	ASSERT(bNameValid);
	if (!m_wndFileView.Create(strFileView, this, CRect(0, 0, 200, 200), TRUE, ID_VIEW_FILEVIEW, WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | WS_CLIPCHILDREN | CBRS_LEFT| CBRS_FLOAT_MULTI))
	{
		TRACE0("파일 뷰 창을 만들지 못했습니다.\n");
		return FALSE; // 만들지 못했습니다.
	}

	// 속성 창을 만듭니다.
	CString strPropertiesWnd;
	bNameValid = strPropertiesWnd.LoadString(IDS_PROPERTIES_WND);
	ASSERT(bNameValid);
	if (!m_wndProperties.Create(strPropertiesWnd, this, CRect(0, 0, 200, 200), TRUE, ID_VIEW_PROPERTIESWND, WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | WS_CLIPCHILDREN | CBRS_RIGHT | CBRS_FLOAT_MULTI))
	{
		TRACE0("속성 창을 만들지 못했습니다.\n");
		return FALSE; // 만들지 못했습니다.
	}

	// 출력 창을 만듭니다.
	CString strOutputWnd;
	bNameValid = strOutputWnd.LoadString(IDS_OUTPUT_WND);
	ASSERT(bNameValid);
#if 0
	if (!m_wndOutput.Create(strOutputWnd, this, CRect(0, 0, 100, 100), TRUE, ID_VIEW_OUTPUTWND, WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | WS_CLIPCHILDREN | CBRS_BOTTOM | CBRS_FLOAT_MULTI))
	{
		TRACE0("출력 창을 만들지 못했습니다.\n");
		return FALSE; // 만들지 못했습니다.
	}
#endif
	
	SetDockingWindowIcons(theApp.m_bHiColorIcons);
	return TRUE;
}

void CMainFrame::SetDockingWindowIcons(BOOL bHiColorIcons)
{
	HICON hFileViewIcon = (HICON) ::LoadImage(::AfxGetResourceHandle(), MAKEINTRESOURCE(bHiColorIcons ? IDI_FILE_VIEW_HC : IDI_FILE_VIEW), IMAGE_ICON, ::GetSystemMetrics(SM_CXSMICON), ::GetSystemMetrics(SM_CYSMICON), 0);
	m_wndFileView.SetIcon(hFileViewIcon, FALSE);

//	HICON hClassViewIcon = (HICON) ::LoadImage(::AfxGetResourceHandle(), MAKEINTRESOURCE(bHiColorIcons ? IDI_CLASS_VIEW_HC : IDI_CLASS_VIEW), IMAGE_ICON, ::GetSystemMetrics(SM_CXSMICON), ::GetSystemMetrics(SM_CYSMICON), 0);
//	m_wndClassView.SetIcon(hClassViewIcon, FALSE);

//	HICON hOutputBarIcon = (HICON) ::LoadImage(::AfxGetResourceHandle(), MAKEINTRESOURCE(bHiColorIcons ? IDI_OUTPUT_WND_HC : IDI_OUTPUT_WND), IMAGE_ICON, ::GetSystemMetrics(SM_CXSMICON), ::GetSystemMetrics(SM_CYSMICON), 0);
//	m_wndOutput.SetIcon(hOutputBarIcon, FALSE);

	HICON hPropertiesBarIcon = (HICON) ::LoadImage(::AfxGetResourceHandle(), MAKEINTRESOURCE(bHiColorIcons ? IDI_PROPERTIES_WND_HC : IDI_PROPERTIES_WND), IMAGE_ICON, ::GetSystemMetrics(SM_CXSMICON), ::GetSystemMetrics(SM_CYSMICON), 0);
	m_wndProperties.SetIcon(hPropertiesBarIcon, FALSE);

}

// CMainFrame 진단

#ifdef _DEBUG
void CMainFrame::AssertValid() const
{
	CFrameWndEx::AssertValid();
}

void CMainFrame::Dump(CDumpContext& dc) const
{
	CFrameWndEx::Dump(dc);
}
#endif //_DEBUG


// CMainFrame 메시지 처리기

void CMainFrame::OnViewCustomize()
{
	CMFCToolBarsCustomizeDialog* pDlgCust = new CMFCToolBarsCustomizeDialog(this, TRUE /* 메뉴를 검색합니다. */);
	pDlgCust->EnableUserDefinedToolbars();
	pDlgCust->Create();
}

LRESULT CMainFrame::OnToolbarCreateNew(WPARAM wp,LPARAM lp)
{
	LRESULT lres = CFrameWndEx::OnToolbarCreateNew(wp,lp);
	if (lres == 0)
	{
		return 0;
	}

	CMFCToolBar* pUserToolbar = (CMFCToolBar*)lres;
	ASSERT_VALID(pUserToolbar);

	BOOL bNameValid;
	CString strCustomize;
	bNameValid = strCustomize.LoadString(IDS_TOOLBAR_CUSTOMIZE);
	ASSERT(bNameValid);

	pUserToolbar->EnableCustomizeButton(TRUE, ID_VIEW_CUSTOMIZE, strCustomize);
	return lres;
}

void CMainFrame::OnApplicationLook(UINT id)
{
	CWaitCursor wait;

	theApp.m_nAppLook = id;

	switch (theApp.m_nAppLook)
	{
	case ID_VIEW_APPLOOK_WIN_2000:
		CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManager));
		break;

	case ID_VIEW_APPLOOK_OFF_XP:
		CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManagerOfficeXP));
		break;

	case ID_VIEW_APPLOOK_WIN_XP:
		CMFCVisualManagerWindows::m_b3DTabsXPTheme = TRUE;
		CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManagerWindows));
		break;

	case ID_VIEW_APPLOOK_OFF_2003:
		CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManagerOffice2003));
		CDockingManager::SetDockingMode(DT_SMART);
		break;

	case ID_VIEW_APPLOOK_VS_2005:
		CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManagerVS2005));
		CDockingManager::SetDockingMode(DT_SMART);
		break;

	case ID_VIEW_APPLOOK_VS_2008:
		CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManagerVS2008));
		CDockingManager::SetDockingMode(DT_SMART);
		break;

	case ID_VIEW_APPLOOK_WINDOWS_7:
		CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManagerWindows7));
		CDockingManager::SetDockingMode(DT_SMART);
		break;

	default:
		switch (theApp.m_nAppLook)
		{
		case ID_VIEW_APPLOOK_OFF_2007_BLUE:
			CMFCVisualManagerOffice2007::SetStyle(CMFCVisualManagerOffice2007::Office2007_LunaBlue);
			break;

		case ID_VIEW_APPLOOK_OFF_2007_BLACK:
			CMFCVisualManagerOffice2007::SetStyle(CMFCVisualManagerOffice2007::Office2007_ObsidianBlack);
			break;

		case ID_VIEW_APPLOOK_OFF_2007_SILVER:
			CMFCVisualManagerOffice2007::SetStyle(CMFCVisualManagerOffice2007::Office2007_Silver);
			break;

		case ID_VIEW_APPLOOK_OFF_2007_AQUA:
			CMFCVisualManagerOffice2007::SetStyle(CMFCVisualManagerOffice2007::Office2007_Aqua);
			break;
		}

		CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManagerOffice2007));
		CDockingManager::SetDockingMode(DT_SMART);
	}

//	m_wndOutput.UpdateFonts();
	RedrawWindow(NULL, NULL, RDW_ALLCHILDREN | RDW_INVALIDATE | RDW_UPDATENOW | RDW_FRAME | RDW_ERASE);

	theApp.WriteInt(_T("ApplicationLook"), theApp.m_nAppLook);
}

void CMainFrame::OnUpdateApplicationLook(CCmdUI* pCmdUI)
{
	pCmdUI->SetRadio(theApp.m_nAppLook == pCmdUI->m_nID);
}


BOOL CMainFrame::LoadFrame(UINT nIDResource, DWORD dwDefaultStyle, CWnd* pParentWnd, CCreateContext* pContext) 
{
	// 기본 클래스가 실제 작업을 수행합니다.

	if (!CFrameWndEx::LoadFrame(nIDResource, dwDefaultStyle, pParentWnd, pContext))
	{
		return FALSE;
	}


	// 모든 사용자 도구 모음에 사용자 지정 단추를 활성화합니다.
	BOOL bNameValid;
	CString strCustomize;
	bNameValid = strCustomize.LoadString(IDS_TOOLBAR_CUSTOMIZE);
	ASSERT(bNameValid);

	for (int i = 0; i < iMaxUserToolbars; i ++)
	{
		CMFCToolBar* pUserToolbar = GetUserToolBarByIndex(i);
		if (pUserToolbar != NULL)
		{
			pUserToolbar->EnableCustomizeButton(TRUE, ID_VIEW_CUSTOMIZE, strCustomize);
		}
	}

	return TRUE;
}

BOOL CMainFrame::AddCombo(CMFCToolBar* pToolBar, CComboBox* pComboBox, int nIndex, int cx, int cy, DWORD dwStyle, UINT nID)
{
	CRect rect;
	pToolBar->GetItemRect(nIndex, &rect);//툴바의 nIndex번째 버튼의 크기를 가져온다.

	//rect.left = 50;

	if (rect.left == 0)
		rect.left = 16 * nIndex;
										//크기 재설정
	rect.right = rect.left + cx;
	rect.bottom = rect.top + cy;

	//콤보박스 생성
	if (!pComboBox->Create(dwStyle, rect, pToolBar, nID))
		return FALSE;
	pComboBox->ShowWindow(SW_SHOW);

	//콤보박스가 추가되어야할 버튼의 크기를 재설정
	pToolBar->SetButtonInfo(nIndex, nID, TBBS_SEPARATOR, NULL);

	return TRUE;
}

void CMainFrame::OnSelchangeCombo()
{
	CString CStrPort;
	int CurSelId;
	int nUSBPort_ID;

	CurSelId = m_ctrlCombo.GetCurSel();
	m_ctrlCombo.GetLBText(CurSelId, CStrPort);
	nUSBPort_ID = atoi(CStrPort.Mid(3)) - 1;
	OpenComportwithID(nUSBPort_ID);

}

void CMainFrame::OnOpenComport()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	CString CStrPort;
	CComPortDlg dlg;
	if(IDOK== dlg.DoModal())
	{
		AfxGetMainWnd()->SetWindowTextA("EFSExplorer2 -  Connected");
		g_event_port.SetEvent();
		if (m_Port.m_SerialComm.GetOpenFlag())
		{
			m_wndFileView.OnScanDevice();
			//scan...
		}
		else
		{
			m_Port.m_SerialComm.DispError();
		}
	}



#if 0
	m_ctrlCombo.Clear();

	dlg.GetPortID(&m_ctrlCombo);
	
	CurSelId = m_ctrlCombo.GetCurSel();
	m_ctrlCombo.GetLBText(CurSelId, CStrPort);
	dlg.m_nUSBPort_ID = atoi(CStrPort.Mid(3)) - 1;

	if (dlg.m_nUSBPort_ID >= 0xFFFF || dlg.m_nUSBPort_ID < 1)
	{
		AfxMessageBox("Comport could not be found!");
		return;
	}
	if (m_Port.m_SerialComm.GetOpenFlag())
	{
		return;
	}
	m_Port.m_SerialComm.m_SerialComm.SetPort((COMM_PORT)dlg.m_nUSBPort_ID);
	m_Port.m_SerialComm.m_SerialComm.SetBaudRate(38400);
	if (!m_Port.m_SerialComm.m_SerialComm.Open())
	{
		AfxMessageBox("Comport Open failed. First Close Comport!!");
		return;
	}	
#endif
}

void CMainFrame::OpenComportwithID(int nUSBPort_ID)
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	CString CStrPort;
	m_ctrlCombo.Clear();

	if (nUSBPort_ID >= 0xFFFF || nUSBPort_ID < 1)
	{
		AfxMessageBox("Comport could not be found!");
		return;
	}

	if (m_Port.m_SerialComm.GetOpenFlag())
	{
		m_Port.m_SerialComm.Close();
	}
	else
	{
		m_Port.m_SerialComm.SetPort((COMM_PORT)nUSBPort_ID);
		m_Port.m_SerialComm.SetBaudRate(38400);
		if (m_Port.m_SerialComm.Open())
		{
			AfxGetMainWnd()->SetWindowTextA("EFSExplorer2 -  Connected");
			g_event_port.SetEvent();
		}
		else
		{
			AfxGetMainWnd()->SetWindowTextA("EFSExplorer2 -  Disconnected");
			AfxMessageBox("Comport Open failed. First Close Comport!!");
			return;
		}

	}
}

void CMainFrame::OnTogglePort()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	if (m_Port.m_SerialComm.GetOpenFlag())
	{
		m_Port.m_SerialComm.Close();
		AfxGetMainWnd()->SetWindowTextA("EFSExplorer2 -  Disconnected");
		//		m_wndPortToolBar.SetIcon(m_hIconDisconnect, FALSE);
	}
	else
	{
		g_event_port.SetEvent();
		OnOpenComport();
		AfxGetMainWnd()->SetWindowTextA("EFSExplorer2 -  Connected");
	//	m_wndPortToolBar.SetIcon(m_hIconConnect, FALSE);
	}
}


void CMainFrame::OnClose()
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	m_Port.m_SerialComm.Close();
	AfxGetMainWnd()->SetWindowTextA("EFSExplorer2 -  Disconnected");
	CFrameWnd::OnClose();
}


void CMainFrame::OnFileNew()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	AfxMessageBox("Use context menu of file tree windows!!", MB_ICONWARNING);
}


void CMainFrame::OnButtonReset()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.

	void* pData;
	HTREEITEM hRoot = m_wndFileView.m_wndFileView.GetRootItem();
	int nRet;
	HWND hwd;
	int index;
	CString strtemp;

	if (!m_Port.m_SerialComm.GetOpenFlag())
	{
		m_Port.m_SerialComm.DispError();
		return;
	}
	Request.lgit_rf_diag.cmd_code = DIAG_CONTROL_F;
	Request.lgit_rf_diag.cmd_id = MODE_RESET_F;

	int pkt_len = sizeof(efs2_diag_readdir_req_type);
	memset(&Response, 0x00, sizeof(diag_rsp_type));

	nRet = m_Port.AsyncTxRx(&Request, &Response, pkt_len, 1000, FALSE);

	if (nRet != RX_ACK || Response.cmd_code != DIAG_LGIT_RF_DIAG_F)
	{
		//AfxMessageBox("Receive Packet Fail");
		return;
	}
	if (Response.lgit_rf_diag.return_flag != TRUE)
		AfxMessageBox("Reset Preocedure Failed", MB_ICONWARNING);
	else
	{

		for (index = 0; index < 5; index++)
		{
			strtemp.Format("Find Result%d - %s", index + 1, m_wndFileView.strFindItem[index]);
			hwd = ::FindWindow(NULL, strtemp);
			if (hwd)
				::SendMessage(hwd, _CLOSE_FIND_WINDOW, NULL, NULL);
		}


		m_wndFileView.m_wndFileView.SelectItem(hRoot);
		m_wndFileView.m_wndFileView.DeleteChildItemsData(hRoot, FALSE); //CreateChildTree 내부에서 삭제했으므로 추가.. 한번에 지운다..FALSE
														  //	m_wndFileView.DeleteChildItemsRecursive(hRoot); //CreateChildTree 내부에서 삭제했으므로 추가..

		pData = (void*)m_wndFileView.m_wndFileView.GetItemData(hRoot);
		delete pData;
		m_wndFileView.m_wndFileView.DeleteAllItems();

		m_wndFileView.FillFileView();

		hRoot = m_wndFileView.m_wndFileView.GetRootItem();
		if (hRoot == NULL)
			return;

		CEFSExplorer2Doc* efsexplorerdoc = (CEFSExplorer2Doc*)((CMainFrame*)AfxGetMainWnd())->GetActiveDocument();
		CEFSExplorer2View* efsexplorerview = (CEFSExplorer2View*)((CMainFrame*)AfxGetMainWnd())->GetActiveView();
		efsexplorerdoc->CStrOpenedPath.Empty();
		BYTE Data;
		efsexplorerview->m_HEdit.SetData(&Data, 0);
		efsexplorerview->OnChangeTabName(" ");

		g_event_port.ResetEvent();
		m_Port.m_SerialComm.Close();
		AfxGetMainWnd()->SetWindowTextA("EFSExplorer2 -  Disconnected");

		AfxMessageBox("Reset Preocedure Complete", MB_OK);
	}
}


void CMainFrame::OnButtonFacotryReset()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	void* pData;
	HTREEITEM hRoot = m_wndFileView.m_wndFileView.GetRootItem();
	int nRet;
	HWND hwd;
	int index;
	CString strtemp;


	AfxMessageBox("Factory Reset is not implemented yet", MB_ICONWARNING);
	return;
	if (!m_Port.m_SerialComm.GetOpenFlag())
	{
		m_Port.m_SerialComm.DispError();
		return;
	}

	Request.lgit_rf_diag.cmd_code = DIAG_LGIT_RF_DIAG_F;
	Request.lgit_rf_diag.cmd_id = RFDIAG_SET_FACTORY_RESET;

	int pkt_len = sizeof(efs2_diag_readdir_req_type);
	memset(&Response, 0x00, sizeof(diag_rsp_type));

	nRet = m_Port.AsyncTxRx(&Request, &Response, pkt_len, 1000, FALSE);

	if (nRet != RX_ACK || Response.cmd_code != DIAG_LGIT_RF_DIAG_F)
	{
		//AfxMessageBox("Receive Packet Fail");
		return;
	}
	if (Response.lgit_rf_diag.return_flag != TRUE)
		AfxMessageBox("Reset Preocedure Failed", MB_ICONWARNING);
	else
	{

		for (index = 0; index < 5; index++)
		{
			strtemp.Format("Find Result%d - %s", index + 1, m_wndFileView.strFindItem[index]);
			hwd = ::FindWindow(NULL, strtemp);
			if (hwd)
				::SendMessage(hwd, _CLOSE_FIND_WINDOW, NULL, NULL);
		}


		m_wndFileView.m_wndFileView.SelectItem(hRoot);
		m_wndFileView.m_wndFileView.DeleteChildItemsData(hRoot, FALSE); //CreateChildTree 내부에서 삭제했으므로 추가.. 한번에 지운다..FALSE
																		//	m_wndFileView.DeleteChildItemsRecursive(hRoot); //CreateChildTree 내부에서 삭제했으므로 추가..

		pData = (void*)m_wndFileView.m_wndFileView.GetItemData(hRoot);
		delete pData;
		m_wndFileView.m_wndFileView.DeleteAllItems();

		m_wndFileView.FillFileView();

		hRoot = m_wndFileView.m_wndFileView.GetRootItem();
		if (hRoot == NULL)
			return;

		CEFSExplorer2Doc* efsexplorerdoc = (CEFSExplorer2Doc*)((CMainFrame*)AfxGetMainWnd())->GetActiveDocument();
		CEFSExplorer2View* efsexplorerview = (CEFSExplorer2View*)((CMainFrame*)AfxGetMainWnd())->GetActiveView();
		efsexplorerdoc->CStrOpenedPath.Empty();
		BYTE Data;
		efsexplorerview->m_HEdit.SetData(&Data, 0);
		efsexplorerview->OnChangeTabName(" ");



		AfxMessageBox("Reset Preocedure Complete", MB_OK);
		g_event_port.ResetEvent();
		m_Port.m_SerialComm.Close();

		AfxGetMainWnd()->SetWindowTextA("EFSExplorer2 -  Disconnected");
	}

}


UINT ThreadPortMonitirng(LPVOID pParam)
{
	CMainFrame* pMainFrame = (CMainFrame*)pParam;
	CWnd* pWind = (CWnd*)pParam;
	HWND hwnd = pWind->m_hWnd;
	int k;
	HKEY hKey;
	TCHAR szData[20], szName[100];
	DWORD index = 0, dwSize = 100, dwSize2 = 20, dwType = REG_SZ;

	CArray<int, int&> port_list;
	bool bMatched = FALSE;
	int comid;

	while (1)
	{
		g_event_port.Lock();
		if (g_exit_port_monitoring)
			break;

		RegOpenKey(HKEY_LOCAL_MACHINE, TEXT("HARDWARE\\DEVICEMAP\\SERIALCOMM"), &hKey);

		index = 0;
		dwSize = 100;
		dwSize2 = 20;
		dwType = REG_SZ;

		port_list.RemoveAll();
		memset(szData, 0x00, sizeof(szData));
		memset(szName, 0x00, sizeof(szName));

		while (ERROR_SUCCESS == RegEnumValue(hKey, index, szName, &dwSize, NULL, NULL, NULL, NULL))
		{
			RegQueryValueEx(hKey, szName, NULL, &dwType, (LPBYTE)szData, &dwSize2);
			comid = strtol(szData + 3, NULL, 10);
			port_list.Add(comid);
			memset(szData, 0x00, sizeof(szData));
			memset(szName, 0x00, sizeof(szName));
			dwSize = 100;
			dwSize2 = 20;
			index++;
		}
		RegCloseKey(hKey);
		bMatched = FALSE;
		for (k = 0; k < port_list.GetCount(); k++)
		{
			if (m_Port.m_SerialComm.GetPort() == port_list.GetAt(k) - 1)
			{
				bMatched = TRUE;
				break;
			}
		}
		if (!bMatched)//Port 가 사라지면...
		{
			m_Port.m_SerialComm.Close();
			g_event_port.ResetEvent();
			if (hwnd)
				::SendMessage(hwnd, _PORT_WAS_DETACHED_, NULL, NULL);

			if (pMainFrame->m_wndFileView.HndScannPopupDlg)
				::SendMessage(pMainFrame->m_wndFileView.HndScannPopupDlg, _PROGRESS_CLOSE_, 0, NULL);

			if (pMainFrame->m_wndFileView.HndDumpingPopupDlg)
				::SendMessage(pMainFrame->m_wndFileView.HndDumpingPopupDlg, _PROGRESS_CLOSE_, 0, 0);


		}
		Sleep(1000);
	}//while(1);
	if (g_exit_port_monitoring)
		g_event_port_exit.SetEvent();

	return 0;





#if 0

	CWnd* pWind = (CWnd*)pParam;
	HWND hwnd = pWind->m_hWnd;

	CMainFrame* pMainFrame = (CMainFrame*)pParam;

	CArray<int, int&> port_list;
	bool bMatched = FALSE;
	CArray<SSerInfo, SSerInfo&> asi;
	int comport_id = -1;
	int qct_comport_id = -1;
	int skt_comport_id = -1;
	int combo_index = 0;
	int j, k;
	int nNum;
	CString CStrPort;
	CString CStrData;
	while (1)
	{
		g_event_port.Lock();
		if (g_exit_port_monitoring)
			break;

		EnumSerialPorts(asi, FALSE);
		nNum = asi.GetSize();
		port_list.RemoveAll();
		bMatched = FALSE;


		for (j = 0; j < nNum; j++)
		{
			if ((asi[j].strFriendlyName.Find(_T("Android")) != -1) || (asi[j].strFriendlyName.Find(_T("CDMA")) != -1))	//COM Port 이름이 "LG CDMA...(COMx)" 이런것은 USB
			{
				int nDigitPos = asi[j].strFriendlyName.Find(_T("COM")) + 3;
				comport_id = _ttoi(asi[j].strFriendlyName.Mid(nDigitPos)) - 1;
			}

			else if ((asi[j].strFriendlyName.Find(_T("Diag")) != -1))	//COM Port 이름이 "LG CDMA...(COMx)" 이런것은 USB
			{
				int nDigitPos = asi[j].strFriendlyName.Find(_T("COM")) + 3;
				comport_id = _ttoi(asi[j].strFriendlyName.Mid(nDigitPos)) - 1;
			}
			/*
			else if((asi[j].strFriendlyName.Find(_T("LGE Android Platform USB Serial") != -1))	//COM Port 이름이 "LG CDMA...(COMx)" 이런것은 USB
			{
			int nDigitPos = asi[j].strFriendlyName.Find(_T("COM") + 3;
			comport_id = _ttoi(asi[j].strFriendlyName.Mid(nDigitPos)) - 1;
			}
			else if((asi[j].strFriendlyName.Find(_T("Qualcomm") != -1)||(asi[j].strFriendlyName.Find(_T("QCT") != -1))
			{
			int nDigitPos = asi[j].strFriendlyName.Find(_T("COM") + 3;
			qct_comport_id = _ttoi(asi[j].strFriendlyName.Mid(nDigitPos)) - 1;
			}
			*/
			if (asi[j].strFriendlyName.Find(_T("COM")) != -1)
			{
				int nDigitPos = asi[j].strFriendlyName.Find(_T("COM")) + 3;
				int port_id = _ttoi(asi[j].strFriendlyName.Mid(nDigitPos));
				port_list.Add(port_id);
			}
		}//for (j = 0; j < nNum; j++)

		for (k = 0; k < port_list.GetCount(); k++)
		{
			if (m_Port.m_SerialComm.GetPort() == port_list.GetAt(k)-1)
				bMatched = TRUE;
		}
		if (bMatched != TRUE)//Port 가 사라지면...
		{
			m_Port.m_SerialComm.Close();
			g_event_port.ResetEvent();
			if (hwnd)
				::SendMessage(hwnd, _PORT_WAS_DETACHED_, NULL, NULL);

			if(pMainFrame->m_wndFileView.HndScannPopupDlg)
				::SendMessage(pMainFrame->m_wndFileView.HndScannPopupDlg, _PROGRESS_CLOSE_, 0, NULL);

			if (pMainFrame->m_wndFileView.HndDumpingPopupDlg)
				::SendMessage(pMainFrame->m_wndFileView.HndDumpingPopupDlg, _PROGRESS_CLOSE_, 0, 0);


		}
		Sleep(1000);
	}//while(1);
	if (g_exit_port_monitoring)
		g_event_port_exit.SetEvent();

	return 0;
#endif
}


LRESULT CMainFrame::OnPortDetached(WPARAM wParam, LPARAM lParam)
{
	HWND hwnd;

	CString msg;
	AfxGetMainWnd()->SetWindowTextA("EFSExplorer2 -  Disconnected");
	AfxMessageBox("Port was detached!! Please reconnect device and open port again!", MB_ICONWARNING);

	CEFSExplorer2View* efsexplorerview = (CEFSExplorer2View*)((CMainFrame*)AfxGetMainWnd())->GetActiveView();

	if (efsexplorerview->pNvDlg)
	{
		hwnd = efsexplorerview->pNvDlg->GetSafeHwnd();
		::SendMessage(hwnd, _PORT_WAS_DETACHED_, NULL, NULL);
	}

	return 0L;

}

void CMainFrame::OnUpdateFrameTitle(BOOL bAddToTitle)
{
	// TODO: Add your specialized code here and/or call the base class
	SetWindowText("EFSExplorer2 -  LG Innotek");
	//CFrameWndEx::OnUpdateFrameTitle(bAddToTitle);
}
