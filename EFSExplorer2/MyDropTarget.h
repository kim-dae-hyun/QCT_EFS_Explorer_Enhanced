
#pragma once


// CMyDropTarget 명령 대상입니다.

class CMyDropTarget : public COleDropTarget
{
	DECLARE_DYNAMIC(CMyDropTarget)

public:
	CMyDropTarget();
	virtual ~CMyDropTarget();

protected:
	DECLARE_MESSAGE_MAP()
public:
	virtual DROPEFFECT OnDragOver(CWnd* pWnd, COleDataObject* pDataObject, DWORD dwKeyState, CPoint point);
//	virtual BOOL OnDrop(CWnd* pWnd, COleDataObject* pDataObject, DROPEFFECT dropEffect, CPoint point);
	virtual BOOL OnDrop(CWnd* pWnd, COleDataObject* pDataObject, DROPEFFECT dropEffect, CPoint point);
	void DropFileFromPC(CTreeCtrl* pTree, CStringArray* Source, HTREEITEM Target);
	void CreateDummyFile(CTreeCtrl* pTree, CString efsPath);
	void WriteFileDataFromPC(CTreeCtrl* pTree, CString FileName, CString efsPath);
	BOOL DeleteDuplicatedItem(CString efsPath);
	CWinThread *pThreadDumpingPopup;
	CString CopyedEfsFileName;
	CString CopyingPCFileName;
	int CopyingTotalCnt;
	int CopiedCnt;
	bool SaveJobFinished;
};


