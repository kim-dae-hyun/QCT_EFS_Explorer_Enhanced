#pragma once
#include "afxcmn.h"

// CFindResultDlg 대화 상자입니다.



class CFindResultDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CFindResultDlg)

private:
	CFindResultDlg*&	m_pOwnObjPtr;
	static int CALLBACK CompareFunc(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort);

public:
	//CFindResultDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	CFindResultDlg(CFindResultDlg*& pOwnObjPtr);
	virtual ~CFindResultDlg();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_FIND_RESULT };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	CListCtrl mListFindResult;
	virtual BOOL OnInitDialog();
	afx_msg LRESULT OnFindJobFinished(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnFindJobStarted(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnCloseFindWindow(WPARAM wParam, LPARAM lParam);
	virtual void PostNcDestroy();
	CImageList ImgList;
	CBitmap bmp;
	BITMAP bmpObj;
	virtual void OnOK();
	void InsertItemWithHITEM(HTREEITEM hItem);
	virtual BOOL Create(CWnd* pParentWnd = NULL);

	afx_msg void OnClose();
	afx_msg void OnClickListFindResult(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnDblclkListFindResult(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnColumnclickListFindResult(NMHDR *pNMHDR, LRESULT *pResult);
	bool m_bResultDirect;
	int m_nSortColumn;

	struct SORTPARAM
	{
		int iSortColumn;
		bool bSortDirect;
		CListCtrl *pList;
	};
//	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
//	afx_msg void OnKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
};
