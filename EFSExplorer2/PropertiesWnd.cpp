
#include "stdafx.h"

#include "PropertiesWnd.h"
#include "Resource.h"
#include "MainFrm.h"
#include "EFSExplorer2.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

#define COMBO_CTRL_ID 1
#define PROPLIST_ID 2

/////////////////////////////////////////////////////////////////////////////
// CResourceViewBar

CPropertiesWnd::CPropertiesWnd()
{
	m_nComboHeight = 0;
}

CPropertiesWnd::~CPropertiesWnd()
{
}

BEGIN_MESSAGE_MAP(CPropertiesWnd, CDockablePane)
	ON_WM_CREATE()
	ON_WM_SIZE()
	ON_COMMAND(ID_EXPAND_ALL, OnExpandAllProperties)
	ON_UPDATE_COMMAND_UI(ID_EXPAND_ALL, OnUpdateExpandAllProperties)
	ON_COMMAND(ID_SORTPROPERTIES, OnSortProperties)
	ON_UPDATE_COMMAND_UI(ID_SORTPROPERTIES, OnUpdateSortProperties)
	ON_COMMAND(ID_PROPERTIES1, OnProperties1)
	ON_UPDATE_COMMAND_UI(ID_PROPERTIES1, OnUpdateProperties1)
	ON_COMMAND(ID_PROPERTIES2, OnProperties2)
	ON_UPDATE_COMMAND_UI(ID_PROPERTIES2, OnUpdateProperties2)
	ON_WM_SETFOCUS()
	ON_WM_SETTINGCHANGE()
	ON_CBN_SELENDOK(COMBO_CTRL_ID, OnSelendokComboEditType)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CResourceViewBar 메시지 처리기

#define FILE_ENTRY_TABLE_HELP	_T("Entry Type: Regular File(0), Dir(1), Link(2), IMVBL(3), Item File(15)")
#define MODE_ENTRY_TABLE_HELP	_T("S_IFIFO(0x1000) S_IFCHR(0x2000) S_IFDIR:0x4000 S_IFBLK(0x6000) S_IFREG:0x8000 S_IFLNK(0xA000) S_IFSOCK(0xC000) S_IFITM(0xE000)"

void CPropertiesWnd::AdjustLayout()
{
	if (GetSafeHwnd () == NULL || (AfxGetMainWnd() != NULL && AfxGetMainWnd()->IsIconic()))
	{
		return;
	}

	CRect rectClient;
	GetClientRect(rectClient);

	int cyTlb = m_wndToolBar.CalcFixedLayout(FALSE, TRUE).cy;

	m_wndObjectCombo.SetWindowPos(NULL, rectClient.left, rectClient.top, rectClient.Width(), (m_wndObjectCombo.GetCount()+1)*m_nComboHeight, SWP_NOACTIVATE | SWP_NOZORDER);
	m_wndToolBar.SetWindowPos(NULL, rectClient.left, rectClient.top + m_nComboHeight, rectClient.Width(), cyTlb, SWP_NOACTIVATE | SWP_NOZORDER);
	m_wndPropList.SetWindowPos(NULL, rectClient.left, rectClient.top + m_nComboHeight + cyTlb, rectClient.Width(), rectClient.Height() -(m_nComboHeight+cyTlb), SWP_NOACTIVATE | SWP_NOZORDER);
}

int CPropertiesWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CDockablePane::OnCreate(lpCreateStruct) == -1)
		return -1;

	CRect rectDummy;
	rectDummy.SetRectEmpty();
	
	// 콤보 상자를 만듭니다.
	const DWORD dwViewStyle = WS_CHILD | WS_VISIBLE | CBS_DROPDOWNLIST | WS_BORDER | CBS_SORT | WS_CLIPSIBLINGS | WS_CLIPCHILDREN;

	if (!m_wndObjectCombo.Create(dwViewStyle, rectDummy, this, COMBO_CTRL_ID))
	{
		TRACE0("속성 콤보 상자를 만들지 못했습니다. \n");
		return -1;      // 만들지 못했습니다.
	}

	m_wndObjectCombo.AddString(_T("HEX Edit"));
	//m_wndObjectCombo.AddString(_T("String Edit"));
	m_wndObjectCombo.SetCurSel(0);

	CRect rectCombo;
	m_wndObjectCombo.GetClientRect (&rectCombo);

	m_nComboHeight = rectCombo.Height();

	if (!m_wndPropList.Create(WS_VISIBLE | WS_CHILD, rectDummy, this, PROPLIST_ID))
	{
		TRACE0("속성 표를 만들지 못했습니다. \n");
		return -1;      // 만들지 못했습니다.
	}

	InitPropList();

	m_wndToolBar.Create(this, AFX_DEFAULT_TOOLBAR_STYLE, IDR_PROPERTIES);
	m_wndToolBar.LoadToolBar(IDR_PROPERTIES, 0, 0, TRUE /* 잠금 */);
	m_wndToolBar.CleanUpLockedImages();
	m_wndToolBar.LoadBitmap(theApp.m_bHiColorIcons ? IDB_PROPERTIES_HC : IDR_PROPERTIES, 0, 0, TRUE /* 잠금 */);

	m_wndToolBar.SetPaneStyle(m_wndToolBar.GetPaneStyle() | CBRS_TOOLTIPS | CBRS_FLYBY);
	m_wndToolBar.SetPaneStyle(m_wndToolBar.GetPaneStyle() & ~(CBRS_GRIPPER | CBRS_SIZE_DYNAMIC | CBRS_BORDER_TOP | CBRS_BORDER_BOTTOM | CBRS_BORDER_LEFT | CBRS_BORDER_RIGHT));
	m_wndToolBar.SetOwner(this);

	// 모든 명령은 부모 프레임이 아닌 이 컨트롤을 통해 라우팅됩니다.
	m_wndToolBar.SetRouteCommandsViaFrame(FALSE);

	AdjustLayout();
	return 0;
}

void CPropertiesWnd::OnSize(UINT nType, int cx, int cy)
{
	CDockablePane::OnSize(nType, cx, cy);
	AdjustLayout();
}

void CPropertiesWnd::OnExpandAllProperties()
{
	m_wndPropList.ExpandAll();
}

void CPropertiesWnd::OnUpdateExpandAllProperties(CCmdUI* /* pCmdUI */)
{
}

void CPropertiesWnd::OnSortProperties()
{
	m_wndPropList.SetAlphabeticMode(!m_wndPropList.IsAlphabeticMode());
}

void CPropertiesWnd::OnUpdateSortProperties(CCmdUI* pCmdUI)
{
	pCmdUI->SetCheck(m_wndPropList.IsAlphabeticMode());
}

void CPropertiesWnd::OnProperties1()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
}

void CPropertiesWnd::OnUpdateProperties1(CCmdUI* /*pCmdUI*/)
{
	// TODO: 여기에 명령 업데이트 UI 처리기 코드를 추가합니다.
}

void CPropertiesWnd::OnProperties2()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
}

void CPropertiesWnd::OnUpdateProperties2(CCmdUI* /*pCmdUI*/)
{
	// TODO: 여기에 명령 업데이트 UI 처리기 코드를 추가합니다.
}

void CPropertiesWnd::InitPropList()
{
	SetPropListFont();

	m_wndPropList.EnableHeaderCtrl(FALSE);
	m_wndPropList.EnableDescriptionArea();
	m_wndPropList.SetVSDotNetLook();
	m_wndPropList.MarkModifiedProperties();

	pGroup1 = new CMFCPropertyGridProperty(_T("Selected"));

	pName = new CMFCPropertyGridProperty(_T("Name"), (_variant_t)"", _T(""));
	pName->AllowEdit(FALSE);
	pGroup1->AddSubItem(pName);

	pType = new CMFCPropertyGridProperty(_T("Entry Type"), (_variant_t)"Regular File(0)", FILE_ENTRY_TABLE_HELP);
	pType->AllowEdit(FALSE);
	pGroup1->AddSubItem(pType);

	pSizeProp = new CMFCPropertyGridProperty(_T("Size"), (_variant_t)"0", _T("In case of Directory, it means the number of files"));
	pSizeProp->AllowEdit(FALSE);
	pGroup1->AddSubItem(pSizeProp);

	pMode = new CMFCPropertyGridProperty(_T("Mode"), (_variant_t)"0x0000", MODE_ENTRY_TABLE_HELP));
	pMode->AllowEdit(FALSE);
	pGroup1->AddSubItem(pMode);	

	pAtime = new CMFCPropertyGridProperty(_T("Accessed Time"), (_variant_t)"0000.00.00 (00:00:00)", _T("Accessed Time"));
	pAtime->AllowEdit(FALSE);
	pGroup1->AddSubItem(pAtime);

	pMtime = new CMFCPropertyGridProperty(_T("Modifid Time"), (_variant_t)"0000.00.00 (00:00:00)", _T("Modifid Time"));
	pMtime->AllowEdit(FALSE);
	pGroup1->AddSubItem(pMtime);

	pCtime = new CMFCPropertyGridProperty(_T("Created Time"), (_variant_t)"0000.00.00 (00:00:00)", _T("Created Time"));
	pCtime->AllowEdit(FALSE);
	pGroup1->AddSubItem(pCtime);
		
	m_wndPropList.AddProperty(pGroup1);

	
	pGroup2 = new CMFCPropertyGridProperty(_T("Opended"));

	CMFCPropertyGridProperty* pName2 = new CMFCPropertyGridProperty(_T("Name"), (_variant_t)"", _T(""));
	pName2->AllowEdit(FALSE);
	pGroup2->AddSubItem(pName2);


	CMFCPropertyGridProperty* pType2 = new CMFCPropertyGridProperty(_T("Entry Type"), (_variant_t)"Regular File(0)", FILE_ENTRY_TABLE_HELP);
	pType2->AllowEdit(FALSE);
	pGroup2->AddSubItem(pType2);

	CMFCPropertyGridProperty* pSizeProp2 = new CMFCPropertyGridProperty(_T("Size"), (_variant_t)"0", _T("In case of Directory, it means the number of files"));
	pSizeProp2->AllowEdit(FALSE);
	pGroup2->AddSubItem(pSizeProp2);

	CMFCPropertyGridProperty* pMode2 = new CMFCPropertyGridProperty(_T("Mode"), (_variant_t)"0x0000", MODE_ENTRY_TABLE_HELP));
	pMode2->AllowEdit(FALSE);
	pGroup2->AddSubItem(pMode2);

	CMFCPropertyGridProperty* pAtime2 = new CMFCPropertyGridProperty(_T("Accessed Time"), (_variant_t)"0000.00.00 (00:00:00)", _T("Accessed Time"));
	pAtime2->AllowEdit(FALSE);
	pGroup2->AddSubItem(pAtime2);

	CMFCPropertyGridProperty* pMtime2 = new CMFCPropertyGridProperty(_T("Modifid Time"), (_variant_t)"0000.00.00 (00:00:00)", _T("Modifid Time"));
	pMtime2->AllowEdit(FALSE);
	pGroup2->AddSubItem(pMtime2);

	CMFCPropertyGridProperty* pCtime2 = new CMFCPropertyGridProperty(_T("Created Time"), (_variant_t)"0000.00.00 (00:00:00)", _T("Created Time"));
	pCtime2->AllowEdit(FALSE);
	pGroup2->AddSubItem(pCtime2);

	m_wndPropList.AddProperty(pGroup2);

	
}

void CPropertiesWnd::OnSetFocus(CWnd* pOldWnd)
{
	CDockablePane::OnSetFocus(pOldWnd);
	m_wndPropList.SetFocus();
}

void CPropertiesWnd::OnSettingChange(UINT uFlags, LPCTSTR lpszSection)
{
	CDockablePane::OnSettingChange(uFlags, lpszSection);
	SetPropListFont();
}

void CPropertiesWnd::SetPropListFont()
{
	::DeleteObject(m_fntPropList.Detach());

	LOGFONT lf;
	afxGlobalData.fontRegular.GetLogFont(&lf);

	NONCLIENTMETRICS info;
	info.cbSize = sizeof(info);

	afxGlobalData.GetNonClientMetrics(info);

	lf.lfHeight = info.lfMenuFont.lfHeight;
	lf.lfWeight = info.lfMenuFont.lfWeight;
	lf.lfItalic = info.lfMenuFont.lfItalic;

	m_fntPropList.CreateFontIndirect(&lf);

	m_wndPropList.SetFont(&m_fntPropList);
	m_wndObjectCombo.SetFont(&m_fntPropList);
}


void CPropertiesWnd::OnSelendokComboEditType()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int selitem = m_wndObjectCombo.GetCurSel();
	if (prev_edity_type == selitem)
		return;

	if (selitem == 0) //Hex Edit;
	{
		
	}
	else if (selitem == 1) //Text Edit
	{
		

	}

	prev_edity_type = selitem;
}

BOOL CPropertiesWnd::DestroyWindow()
{
	// TODO: Add your specialized code here and/or call the base class
	delete pCtime;
	delete pMtime;
	delete pAtime;
	delete pMode;
	delete pSizeProp;
	delete pType;
	delete pName;
	delete pGroup1;

	delete pCtime2;
	delete pMtime2;
	delete pAtime2;
	delete pMode2;
	delete pSizeProp2;
	delete pType2;
	delete pName2;
	delete pGroup2;
	return CDockablePane::DestroyWindow();
}
