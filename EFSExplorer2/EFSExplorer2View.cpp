
// EFSExplorer2View.cpp : CEFSExplorer2View 클래스의 구현
//

#include "stdafx.h"
// SHARED_HANDLERS는 미리 보기, 축소판 그림 및 검색 필터 처리기를 구현하는 ATL 프로젝트에서 정의할 수 있으며
// 해당 프로젝트와 문서 코드를 공유하도록 해 줍니다.
#ifndef SHARED_HANDLERS
#include "EFSExplorer2.h"
#endif

#include "EFSExplorer2Doc.h"
#include "EFSExplorer2View.h"
#include "EFSExplorer2View.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

#include "ProtocolSetDlg.h"

#include "..\Communication\EnumSerial.h"
#include "..\Communication\Port.h"
#include "..\Communication\PacketProcess.h"
#include "..\Communication\Fs_fcntl.h"
extern CPort	m_Port;
extern diag_req_type	Request;
extern diag_rsp_type	Response;
// CEFSExplorer2View

#define GAP_HIGHT 23 //100

IMPLEMENT_DYNCREATE(CEFSExplorer2View, CView)

BEGIN_MESSAGE_MAP(CEFSExplorer2View, CView)
	// 표준 인쇄 명령입니다.
	ON_COMMAND(ID_FILE_PRINT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CEFSExplorer2View::OnFilePrintPreview)
	ON_WM_CONTEXTMENU()
	ON_WM_RBUTTONUP()
	ON_COMMAND(ID_VIEW_REFRESH, &CEFSExplorer2View::OnViewRefresh)
	ON_COMMAND(ID_EDIT_CUT, &CEFSExplorer2View::OnEditCut)
	ON_COMMAND(ID_EDIT_COPY, &CEFSExplorer2View::OnEditCopy)
	ON_COMMAND(ID_EDIT_PASTE, &CEFSExplorer2View::OnEditPaste)
	ON_COMMAND(ID_EDIT_DELETE, &CEFSExplorer2View::OnEditDelete)
	ON_COMMAND(ID_EDIT_SELECT_ALL, &CEFSExplorer2View::OnEditSelectAll)
	ON_UPDATE_COMMAND_UI(ID_EDIT_CUT, &CEFSExplorer2View::OnUpdateEditCut)
	ON_UPDATE_COMMAND_UI(ID_EDIT_COPY, &CEFSExplorer2View::OnUpdateEditCopy)
	ON_UPDATE_COMMAND_UI(ID_EDIT_PASTE, &CEFSExplorer2View::OnUpdateEditPaste)
	ON_COMMAND(ID_FILE_SAVE, &CEFSExplorer2View::OnFileSave)
	ON_COMMAND(ID_NV_DLG_OPEN, &CEFSExplorer2View::OnOpenNVDlg)
	ON_WM_SIZE()
	ON_COMMAND(ID_FILE_SAVE_AS, &CEFSExplorer2View::OnFileSaveAs)
	ON_COMMAND(ID_EDIT_UNDO, &CEFSExplorer2View::OnEditUndo)
END_MESSAGE_MAP()

// CEFSExplorer2View 생성/소멸

CEFSExplorer2View::CEFSExplorer2View()
{
	// TODO: 여기에 생성 코드를 추가합니다.
}

CEFSExplorer2View::~CEFSExplorer2View()
{
}

BOOL CEFSExplorer2View::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: CREATESTRUCT cs를 수정하여 여기에서
	//  Window 클래스 또는 스타일을 수정합니다.

	return CView::PreCreateWindow(cs);
}

// CEFSExplorer2View 그리기

void CEFSExplorer2View::OnDraw(CDC* /*pDC*/)
{
	CEFSExplorer2Doc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	// TODO: 여기에 원시 데이터에 대한 그리기 코드를 추가합니다.

}

void CEFSExplorer2View::OnInitialUpdate()
{
	CView::OnInitialUpdate();
	RECT rect;
	GetClientRect(&rect);

	CFont* pFont = new CFont;
	VERIFY(pFont->CreateFont(
		16,                        // nHeight
		0,                         // nWidth
		0,                         // nEscapement
		0,                         // nOrientation
		FW_NORMAL,                 // nWeight
		FALSE,                     // bItalic
		FALSE,                     // bUnderline
		0,                         // cStrikeOut
		ANSI_CHARSET,              // nCharSet
		OUT_DEFAULT_PRECIS,        // nOutPrecision
		CLIP_DEFAULT_PRECIS,       // nClipPrecision
		DEFAULT_QUALITY,           // nQuality
		DEFAULT_PITCH,  // nPitchAndFamily
		"Arial"));                 // lpszFacename
	
	mTabCtrl.Create( CMFCTabCtrl::STYLE_FLAT | WS_VISIBLE | WS_TABSTOP , rect, this, 0);
	mTabCtrl.SetFont(pFont);
//	mTabCtrl.Create(CMFCTabCtrl::STYLE_FLAT, rect, this, 0);
	//mTabCtrl.InsertItem(0, "");
//	mTabCtrl.InsertTab(this, "", -1);

	
//	m_HEdit.Create(WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), &mTabCtrl, 1);
//	CRect trect;
//	mTabCtrl.GetWindowRect(&trect);

//	mTabCtrl.GetClientRect(&trect);

	//GetWindowRect(&rect);
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	//m_HEdit.Create("EDIT","", WS_CHILD | WS_VISIBLE | WS_BORDER| WS_TABSTOP| WS_VSCROLL| ES_AUTOVSCROLL, rect, this, 0);
//	RECT adjrect;

#if 1
	//myEdit.Create(WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), &mTabCtrl, 1);
	//myEdit.SetWindowText(_T("Edit 1"));
	//mTabCtrl.AddTab(&m_HEdit, _T("1111111111"), 0, FALSE);
	mTabCtrl.InsertItem(0, "");
	//m_HEdit.Create("EDIT", "", WS_CHILD | WS_CLIPCHILDREN | WS_VISIBLE | WS_VSCROLL | WS_TABSTOP | ES_AUTOVSCROLL, CRect(0, GAP_HIGHT, 0, GAP_HIGHT), &mTabCtrl, 1);
	m_HEdit.Create(WS_CHILD | WS_CLIPCHILDREN | WS_VISIBLE | WS_VSCROLL | WS_TABSTOP | ES_AUTOVSCROLL, CRect(0, GAP_HIGHT, 0, GAP_HIGHT), &mTabCtrl, 1);
	m_HEdit.SetWideView(TRUE);
	m_HEdit.SetInsertMode(FALSE);
	m_HEdit.ShowAllAscii(FALSE);
	m_HEdit.ShowWindow(SW_SHOW);
		
#endif
	//mTabCtrl.AddTab(&m_HEdit, _T("aaa"), 1, FALSE);
//	mTabCtrl.EnableActiveTabCloseButton();
	//m_HEdit.SetWindowPos(NULL, 20, GAP_HIGHT, trect.Width() - 30, trect.Height() - GAP_HIGHT -1, WS_CHILD | WS_VISIBLE | WS_BORDER | WS_TABSTOP | WS_VSCROLL | ES_AUTOVSCROLL);
	//::MoveWindow(m_HEdit.GetSafeHwnd(), 0, 200, trect.Width() - 30, trect.Height() - GAP_HIGHT - 1, TRUE);

	//
	//m_HEdit.Create("EDIT", "", 0x50810000, rect, this, 0);

//	mTabCtrl.ShowWindow(SW_SHOW);
//	m_TEdit.Create(ES_MULTILINE | WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_BORDER | ES_NOHIDESEL, rect, this, 1);

//	m_TEdit.ShowWindow(SW_SHOW);
}

// CEFSExplorer2View 그리기


// CEFSExplorer2View 인쇄


void CEFSExplorer2View::OnFilePrintPreview()
{
#ifndef SHARED_HANDLERS
	AFXPrintPreview(this);
#endif
}

BOOL CEFSExplorer2View::OnPreparePrinting(CPrintInfo* pInfo)
{
	// 기본적인 준비
	return DoPreparePrinting(pInfo);
}

void CEFSExplorer2View::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: 인쇄하기 전에 추가 초기화 작업을 추가합니다.
}

void CEFSExplorer2View::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: 인쇄 후 정리 작업을 추가합니다.
}

void CEFSExplorer2View::OnRButtonUp(UINT /* nFlags */, CPoint point)
{
	ClientToScreen(&point);
	OnContextMenu(this, point);
}

void CEFSExplorer2View::OnContextMenu(CWnd* /* pWnd */, CPoint point)
{
#ifndef SHARED_HANDLERS
	theApp.GetContextMenuManager()->ShowPopupMenu(IDR_POPUP_EDIT, point.x, point.y, this, TRUE);
#endif
}


// CEFSExplorer2View 진단

#ifdef _DEBUG
void CEFSExplorer2View::AssertValid() const
{
	CView::AssertValid();
}

void CEFSExplorer2View::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CEFSExplorer2Doc* CEFSExplorer2View::GetDocument() const // 디버그되지 않은 버전은 인라인으로 지정됩니다.
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CEFSExplorer2Doc)));
	return (CEFSExplorer2Doc*)m_pDocument;
}
#endif //_DEBUG


// CEFSExplorer2View 메시지 처리기


void CEFSExplorer2View::OnViewRefresh()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	CEFSExplorer2Doc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

//	if (pDoc->buf_len > 0)
	m_HEdit.SetData(pDoc->buffer, pDoc->buf_len);

	//m_HEdit.RedrawWindow();
	//CString strTemp(pDoc->buffer);
	//m_TEdit.SetWindowText(strTemp);
}



void CEFSExplorer2View::OnEditCut()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	m_HEdit.OnEditCut();
}


void CEFSExplorer2View::OnEditCopy()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	m_HEdit.OnEditCopy();
}


void CEFSExplorer2View::OnEditPaste()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	m_HEdit.OnEditPaste();
}

void CEFSExplorer2View::OnEditUndo()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	m_HEdit.OnEditUndo();
	//OnEditUndo();
}

void CEFSExplorer2View::OnEditDelete()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	m_HEdit.OnEditDelete();
}


void CEFSExplorer2View::OnEditSelectAll()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	m_HEdit.OnEditSelectAll();
}




void CEFSExplorer2View::OnUpdateEditCut(CCmdUI *pCmdUI)
{
	// TODO: 여기에 명령 업데이트 UI 처리기 코드를 추가합니다.
	pCmdUI->Enable(!m_HEdit.GetReadOnly() && m_HEdit.HasSelection());
}



void CEFSExplorer2View::OnUpdateEditCopy(CCmdUI *pCmdUI)
{
	// TODO: 여기에 명령 업데이트 UI 처리기 코드를 추가합니다.
	pCmdUI->Enable(!m_HEdit.GetReadOnly() && m_HEdit.HasSelection());
}


void CEFSExplorer2View::OnUpdateEditPaste(CCmdUI *pCmdUI)
{
	// TODO: 여기에 명령 업데이트 UI 처리기 코드를 추가합니다.
	pCmdUI->Enable(!m_HEdit.GetReadOnly() && m_HEdit.CanPaste());	

}


void CEFSExplorer2View::OnFileSave()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	CEFSExplorer2Doc* pDoc = GetDocument();
	CString CStrTemp;

	if (!m_Port.m_SerialComm.GetOpenFlag())
	{
		AfxMessageBox("Comport is not ppened yet. First Connect Comport!", MB_ICONWARNING);
		return;
	}

	if (!m_HEdit.bDataUpdated)
	{
		AfxMessageBox("Data was not modified!!\n No need to update!!", MB_ICONWARNING);
		return;
	}


	if (pDoc->CStrOpenedPath.GetLength() == 0)
	{
		AfxMessageBox("Target path was not selected!!", MB_ICONWARNING);
		return;
	}


	CStrTemp.Format("Do you want to overwrite current data to %s ?", pDoc->CStrOpenedPath);

	if (IDYES == AfxMessageBox(CStrTemp, MB_YESNO))
	{
		pDoc->buf_len = m_HEdit.GetDataLength();
		m_HEdit.GetData(pDoc->buffer, pDoc->buf_len);
		pDoc->FileSave();
		m_HEdit.bDataUpdated = FALSE;
	}
}

void CEFSExplorer2View::OnOpenNVDlg()
{
	CProtocolSetDlg dlg;
	dlg.DoModal();

}

void CEFSExplorer2View::OnSize(UINT nType, int cx, int cy)
{
	CView::OnSize(nType, cx, cy);
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
#if 1
	if (mTabCtrl.GetSafeHwnd())
		::MoveWindow(mTabCtrl.GetSafeHwnd(), 0, 0, cx, cy, TRUE);

	if(m_HEdit.GetSafeHwnd())
		::MoveWindow(m_HEdit.GetSafeHwnd(), 0, GAP_HIGHT, cx, cy- GAP_HIGHT, TRUE);
#endif

}


void CEFSExplorer2View::OnChangeTabName(CString name)
{
	TCITEM tcItem;
	CString pszString;
	//  Get text for the tab item.
	//  Get the current tab item text.
	tcItem.mask = TCIF_TEXT;
	tcItem.pszText = pszString.LockBuffer();
	mTabCtrl.GetItem(0, &tcItem);

	//  Set the new text for the item.
	tcItem.pszText = name.LockBuffer();

	//  Set the item in the tab control.
	mTabCtrl.SetItem(0, &tcItem);
	
	mTabCtrl.RedrawWindow();
}


void CEFSExplorer2View::OnFileSaveAs()  // PC에 열린 파일 파일 저장하기
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	TCITEM item;
	char cTableName[256];
	item.mask = TCIF_TEXT;
	item.pszText = cTableName;
	item.cchTextMax = 255;
	CEFSExplorer2Doc* pDoc = GetDocument();

	mTabCtrl.GetItem(0, &item);
	CString filename(item.pszText);
	filename.Replace("/", "");

	CFileDialog dlg(FALSE, NULL, filename, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT);
	if (IDOK != dlg.DoModal())
		return;
	CString selPcPath = dlg.GetPathName();

	CFile cf;
	if (!cf.Open(selPcPath, CFile::modeCreate | CFile::modeWrite))
	{
		CString msg;
		msg.Format("%s could not be created!", selPcPath);
		AfxMessageBox(msg);
		return;
	}
	
	int buf_len = m_HEdit.GetDataLength();
	m_HEdit.GetData(pDoc->buffer, pDoc->buf_len);

	pDoc->buf_len = m_HEdit.GetDataLength();
	m_HEdit.GetData(pDoc->buffer, pDoc->buf_len);
	cf.Write(pDoc->buffer, pDoc->buf_len);
	cf.Close();
}

