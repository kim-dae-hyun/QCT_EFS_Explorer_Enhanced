
// EFSExplorer2View.h : CEFSExplorer2View 클래스의 인터페이스
//
//#include "hexeditctrl.h"

#include "MainFrm.h"
#include "EFSExplorer2Doc.h"

#include "ProtocolSetDlg.h"
#include "HexEdit.h"

#pragma once


class CEFSExplorer2View : public CView
{
protected: // serialization에서만 만들어집니다.
	CEFSExplorer2View();
	DECLARE_DYNCREATE(CEFSExplorer2View)

// 특성입니다.
public:
	CEFSExplorer2Doc* GetDocument() const;

// 작업입니다.
public:

// 재정의입니다.
public:
	virtual void OnDraw(CDC* pDC);  // 이 뷰를 그리기 위해 재정의되었습니다.
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);

// 구현입니다.
public:
	virtual ~CEFSExplorer2View();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// 생성된 메시지 맵 함수
protected:
	afx_msg void OnFilePrintPreview();
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnContextMenu(CWnd* pWnd, CPoint point);
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnViewRefresh();
	CTabCtrl mTabCtrl;
	CHexEdit	m_HEdit;
	CProtocolSetDlg *pNvDlg;

	virtual void OnInitialUpdate();
	afx_msg void OnEditCut();
	afx_msg void OnEditCopy();
	afx_msg void OnEditPaste();
	afx_msg void OnEditDelete();
	afx_msg void OnEditSelectAll();
	afx_msg void OnUpdateEditCut(CCmdUI *pCmdUI);
//	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnUpdateEditCopy(CCmdUI *pCmdUI);
	afx_msg void OnUpdateEditPaste(CCmdUI *pCmdUI);
	afx_msg void OnFileSave();
//	afx_msg void OnOpenComport();
	afx_msg void OnOpenNVDlg();
	afx_msg void OnSize(UINT nType, int cx, int cy);
//	afx_msg void OnGetMinMaxInfo(MINMAXINFO* lpMMI);
//	afx_msg void OnPaint();
//	virtual void OnDraw(CDC* /*pDC*/);

//	afx_msg void OnClose();
	void OnChangeTabName(CString name);
	afx_msg void OnFileSaveAs();
	afx_msg void OnEditUndo();
};

#ifndef _DEBUG  // EFSExplorer2View.cpp의 디버그 버전
inline CEFSExplorer2Doc* CEFSExplorer2View::GetDocument() const
   { return reinterpret_cast<CEFSExplorer2Doc*>(m_pDocument); }
#endif

