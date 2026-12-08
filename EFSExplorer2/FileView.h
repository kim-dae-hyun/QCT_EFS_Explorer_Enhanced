
#pragma once

#include "ViewTree.h"
#include "FindResultDlg.h"

class CFileViewToolBar : public CMFCToolBar
{
	virtual void OnUpdateCmdUI(CFrameWnd* /*pTarget*/, BOOL bDisableIfNoHndler)
	{
		CMFCToolBar::OnUpdateCmdUI((CFrameWnd*) GetOwner(), bDisableIfNoHndler);
	}

	virtual BOOL AllowShowOnList() const { return FALSE; }
};

class CFileView : public CDockablePane
{
// 생성입니다.
public:
	CFileView();

	void AdjustLayout();
	void OnChangeVisualStyle();
private:
	HACCEL m_accelerators_key;
	int m_put_sequence_number;
	int m_get_sequence_number;
// 특성입니다.
protected:

	CImageList m_FileViewImages;
	CFileViewToolBar m_wndToolBar;

protected:

// 구현입니다.
public:
	virtual ~CFileView();

protected:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnContextMenu(CWnd* pWnd, CPoint point);
	afx_msg void OnCollapseAll();
	afx_msg void OnFileOpen();
	afx_msg void OnFileOpenWith();
	afx_msg void OnDummyCompile();
//	afx_msg void OnEditCut();
//	afx_msg void OnEditCopy();
//	afx_msg void OnEditClear();
	afx_msg void OnPaint();
	afx_msg void OnSetFocus(CWnd* pOldWnd);
	afx_msg void OnSaveSelectedItemToPc();
	afx_msg void OnSaveAllItemToPc();

	DECLARE_MESSAGE_MAP()
public:
	CViewTree m_wndFileView;
	void FillFileView();
	void OnSaveToPc(BOOL bAll_Item);
	void GetFileName_Data(CString efsPath, CString PcPath, CStringArray* pFileList, CStringArray* pFailedList);
	BOOL GetFileRawData(CString CurPath, CString SaveToPcPath);
	afx_msg void OnDeleteDirFile();
	BOOL RemoveFile(CString filePath, HTREEITEM selitem);
	BOOL RemoveFolder(CString efsPath, HTREEITEM selitem);
	CStringArray strFolderList;
	CStringArray strFileList;
	CStringArray strFailedList;
	CStringArray strLinkList;
	CWinThread *pThreadDumpingPopup;
	CWinThread *pThreadScanningingPopup;
	BOOL SaveJobFinished;
	int nSavedFile;
	int nSavedFolder;
	CString fullpath;
//	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
//	afx_msg void OnKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnExplorerRename();
	CString RenStr;
	afx_msg void OnExplorerNewDir();
	afx_msg void OnExplorerNewFile();
	CString searchPath;
	CString FolderNameforPC;
	afx_msg void OnExpandAll();
	afx_msg void OnFindItem();
	CString strFindItem[5];
	BOOL bMatchCase;
	BOOL bIncludeFolder;
	BOOL bIncludeFile;
	HTREEITEM FindItem(const CString& name, CTreeCtrl& tree, HTREEITEM hRoot);
	CFindResultDlg *pFindResultDlg[5];
	int mActiveDlgIndex;
	afx_msg void OnScanDevice();
	BOOL ScanningJobFinished;
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	void DumpAllItem();
	BOOL bCanceledByUser;
	HWND HndScannPopupDlg;
	HWND HndDumpingPopupDlg;
	CString PrevFolder;
};

