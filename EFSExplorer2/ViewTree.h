
#pragma once

/////////////////////////////////////////////////////////////////////////////
// CViewTree 창입니다.

//#include "..\Communication\ftm.h"
//#include "..\Communication\fs_diag_i.h"

#include "MyDropTarget.h"
#include "tinyxml2.h"

class CViewTree : public CTreeCtrl
{
// 생성입니다.
public:
	CViewTree();

// 재정의입니다.
protected:
	virtual BOOL OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult);
	CImageList         m_imglist;
	COleDropTarget     m_droptarget;

	IDropTargetHelper* m_piDropHelper;
	bool               m_bUseDnDHelper;

private:
	bool m_bDataReading = 0;

// 구현입니다.
public:
	virtual ~CViewTree();

protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnTvnItemexpanding(NMHDR *pNMHDR, LRESULT *pResult);
	void TreeCtrlRefresh(CString CurPath);
	HTREEITEM hRoot;
	HTREEITEM hTreeItem;
	
	int GetCurrentItemsWithProperty(CString CurPath, CStringArray &pArraySubDir, CStringArray &pArraySubFile, CStringArray &pArraySubLink, CArray <int,int&> &pFolderPropertyDB, CArray<int,int&> &pFilePropertyDB);
	int GetCurrentItemsName(CString CurPath, CStringArray *pArraySubDir, CStringArray *pArraySubFile, CStringArray *pArraySubLink);
	int GetCurrentItemsName(CString CurPath, CStringArray *pArraySubDir, CStringArray *pArraySubFile, CStringArray *pArraySubLink, CString ParentPath);
	int GetCurrentDirNames(CString CurPath, CStringArray *pArraySubDir, CString ParentPath);
	int GetCurrentDirNames(CString CurPath, CStringArray *pArraySubDir);
	int GetCurrentFileNames(CString CurPath, CStringArray *pArraySubDir);
	int GetCurrentFileNames(CString CurPath, CStringArray *pArraySubDir, CString ParentPath);
	void DeleteChildItemsData(HTREEITEM hItem, BOOL bDelTree);
	void DeleteChildItemsRecursive(HTREEITEM hItem);
	HTREEITEM InsertFolder(CString strFolderName, HTREEITEM hParentItem);
	afx_msg void OnNMDblclk(NMHDR *pNMHDR, LRESULT *pResult);
//	afx_msg void OnNMClick(NMHDR *pNMHDR, LRESULT *pResult);
	int GetFileData(CString CurPath);
	void OpenFile();
	afx_msg void OnTvnSelchanged(NMHDR *pNMHDR, LRESULT *pResult);
	HTREEITEM mOpenedItem;
//	afx_msg void OnSaveToPc();
	CStringArray ProhibitFolder;
	CStringArray  strFailedList;
	void CreateChildTree(HTREEITEM hItem);
	void CloseDirHandle(int dirp);
	unsigned int OpenDirHandle(CString CurrPath);
	void CloseFileHandle(int fd);
	unsigned int OpenFileHander(CString CurPath, unsigned int oflag);
	afx_msg void OnDestroy();
	void UpdatePropertyInformation(HTREEITEM selitem);
	afx_msg void OnKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnTvnBeginlabeledit(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnTvnEndlabeledit(NMHDR *pNMHDR, LRESULT *pResult);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnTvnBegindrag(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	CMyDropTarget gcMyTreeDropTarget;
	CString OldName;
	CImageList  *m_pTreeDragImage; // 드래그시 생성된 이미지 사용
	HTREEITEM  m_hDragItem;           // 드래그시 처음 선택된 아이템 핸들 기억용
//	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
//	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	BOOL MoveTreeItem(CTreeCtrl* pTree, HTREEITEM hSrcItem, HTREEITEM hDestItem);
	BOOL MoveChildTreeItem(CTreeCtrl* pTree, HTREEITEM hChildItem, HTREEITEM hDestItem);
	//virtual DROPEFFECT OnDragEnter(COleDataObject* pDataObject, DWORD dwKeyState, CPoint point);
	//virtual DROPEFFECT OnDragOver(COleDataObject* pDataObject, DWORD dwKeyState, CPoint point);
	//virtual BOOL OnDrop(COleDataObject* pDataObject, DROPEFFECT dropEffect, CPoint point);
	//virtual void OnDragLeave();
//	afx_msg void OnTvnBeginrdrag(NMHDR *pNMHDR, LRESULT *pResult);

	CWinThread *pThreadOpenningPopup;
	BOOL OpenningJobFinished;
	CArray <HTREEITEM, HTREEITEM&>  m_Hitem_FindedFolderList;
	CString OldNameofNewFile;
	WPARAM      PressedKeywParam;
	BOOL bItemRenameStatus;
	CArray <HTREEITEM, HTREEITEM&>  htreeItemList;
	CArray <int, int&>  FolderPropertyDB;
	CArray <int, int&>  FilePropertyDB;
	CStringArray  strFolderList;
	CStringArray  strFileList;
	CStringArray  strLinkList;

};
