
#include "stdafx.h"
#include "mainfrm.h"
#include "FileView.h"
#include "Resource.h"
#include "EFSExplorer2.h"
#include "DumpingPopup.h"
#include "ScanningPopup.h"
#include "FindItemDlg.h"
#include "FindResultDlg.h"

#include"EFSExplorer2Doc.h"
#include"EFSExplorer2View.h"

#include "..\Communication\EnumSerial.h"
#include "..\Communication\Port.h"
#include "..\Communication\Diagpkt.h"
#include "..\Communication\Fs_fcntl.h"
#include "ComPortDlg.h"
#include "FolderDlg.h"

#include "FsSelectDlg.h"

extern CPort	m_Port;
extern diag_req_type	Request;
extern diag_rsp_type	Response;

#define  DINAMIC_SELECT_FS ((CMainFrame*)AfxGetMainWnd())->bFS_efs_modem ? DIAG_SUBSYS_FS_MODEM : DIAG_SUBSYS_FS_ALTERNATE

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif


UINT ThreadDumpingPopup(LPVOID pParam);
UINT ThreadScanningPopup(LPVOID pParam);

CCriticalSection g_scan_cs;
extern CCriticalSection g_usercancel_cs;
CMutex gscan_mutex(TRUE, "__device_scan");
CEvent gscan_event(TRUE, FALSE); //inital: TRUE,,, manualreset: FALSE
bool g_scanning = FALSE;

CEvent g_PopUpDlgEvent(FALSE, TRUE);


/////////////////////////////////////////////////////////////////////////////
// CFileView

CFileView::CFileView()
{
	m_accelerators_key = ::LoadAccelerators(AfxGetInstanceHandle(),
		MAKEINTRESOURCE(IDR_ACCELERATOR_FILE_VIEW));

	for (mActiveDlgIndex = 0; mActiveDlgIndex < 5; mActiveDlgIndex++)
		pFindResultDlg[mActiveDlgIndex] = NULL;
	ScanningJobFinished = FALSE;
}

CFileView::~CFileView()
{
}

BEGIN_MESSAGE_MAP(CFileView, CDockablePane)
	ON_WM_CREATE()
	ON_WM_SIZE()
	ON_WM_CONTEXTMENU()
	ON_COMMAND(ID_COLLAPSE_ALL, OnCollapseAll)
	ON_COMMAND(ID_OPEN, OnFileOpen)
	ON_COMMAND(ID_OPEN_WITH, OnFileOpenWith)
	ON_COMMAND(ID_DUMMY_COMPILE, OnDummyCompile)
//	ON_COMMAND(ID_EDIT_CUT, OnEditCut)
//	ON_COMMAND(ID_EDIT_COPY, OnEditCopy)
//	ON_COMMAND(ID_EDIT_CLEAR, OnEditClear)
	ON_WM_PAINT()
	ON_WM_SETFOCUS()
//	ON_COMMAND(ID_EXPAND_ALL, &CFileView::OnExpandAll)
ON_COMMAND(ID_SAVE_TO_PC, &CFileView::OnSaveSelectedItemToPc)
//ON_COMMAND(ID_32822, &CFileView::On32822)
ON_COMMAND(ID_DELETE_DIR_FILE, &CFileView::OnDeleteDirFile)
//ON_WM_KEYDOWN()
//ON_WM_KEYUP()
ON_COMMAND(ID_EXPLORER_RENAME, &CFileView::OnExplorerRename)
ON_COMMAND(ID_EXPLORER_NEW_DIR, &CFileView::OnExplorerNewDir)
ON_COMMAND(ID_EXPLORER_NEW_FILE, &CFileView::OnExplorerNewFile)
ON_COMMAND(ID_EXPAND_ALL, &CFileView::OnExpandAll)
ON_COMMAND(ID_FIND_ITEM, &CFileView::OnFindItem)
ON_COMMAND(ID_SCAN_DEVICE, &CFileView::OnScanDevice)
ON_COMMAND(ID_BUTTON_SAVE_All_TO_PC, &CFileView::OnSaveAllItemToPc)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CWorkspaceBar 메시지 처리기

int CFileView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CDockablePane::OnCreate(lpCreateStruct) == -1)
		return -1;

	CRect rectDummy;
	rectDummy.SetRectEmpty();

	// 뷰를 만듭니다.
	const DWORD dwViewStyle = WS_CHILD | WS_VISIBLE | TVS_HASLINES | TVS_LINESATROOT | TVS_HASBUTTONS| TVS_EDITLABELS|TVS_SHOWSELALWAYS;

	//if (!m_wndFileView.CreateEx(WS_EX_ACCEPTFILES, dwViewStyle, rectDummy, this, 4))
	if (!m_wndFileView.Create(dwViewStyle, rectDummy, this, 4))
	{
		TRACE0("파일 뷰를 만들지 못했습니다.\n");
		return -1;      // 만들지 못했습니다.
	}
	//::DragAcceptFiles(m_wndFileView.m_hWnd, true);  // the editbox, not the dialog

	// 뷰 이미지를 로드합니다.
	m_FileViewImages.Create(IDB_FILE_VIEW, 16, 0, RGB(255, 0, 255));
	m_wndFileView.SetImageList(&m_FileViewImages, TVSIL_NORMAL);

	m_wndToolBar.Create(this, AFX_DEFAULT_TOOLBAR_STYLE, IDR_EXPLORER);
	m_wndToolBar.LoadToolBar(IDR_EXPLORER, 0, 0, TRUE /* 잠금 */);

	OnChangeVisualStyle();

	m_wndToolBar.SetPaneStyle(m_wndToolBar.GetPaneStyle() | CBRS_TOOLTIPS | CBRS_FLYBY);

	m_wndToolBar.SetPaneStyle(m_wndToolBar.GetPaneStyle() & ~(CBRS_GRIPPER | CBRS_SIZE_DYNAMIC | CBRS_BORDER_TOP | CBRS_BORDER_BOTTOM | CBRS_BORDER_LEFT | CBRS_BORDER_RIGHT));

	m_wndToolBar.SetOwner(this);

	// 모든 명령은 부모 프레임이 아닌 이 컨트롤을 통해 라우팅됩니다.
	m_wndToolBar.SetRouteCommandsViaFrame(FALSE);

	// 정적 트리 뷰 데이터를 더미 코드로 채웁니다.
	FillFileView();
	AdjustLayout();
	pThreadScanningingPopup = NULL;
	return 0;
}

void CFileView::OnSize(UINT nType, int cx, int cy)
{
	CDockablePane::OnSize(nType, cx, cy);
	AdjustLayout();
}

void CFileView::FillFileView()
{
	efs2_diag_readdir_rsp_type* pProperty;
	m_wndFileView.hRoot = m_wndFileView.InsertItem(_T("/"), 0, 0);
	m_wndFileView.SetItemState(m_wndFileView.hRoot, TVIS_BOLD, TVIS_BOLD);
	//m_wndFileView.hTreeItem = m_wndFileView.InsertItem("", -1/* nImage */, -1/* nSelectedImage */, m_wndFileView.hRoot, TVI_LAST); //Sub Directory가 있을 수도 있음을 암시
	
	
	pProperty = new efs2_diag_readdir_rsp_type;
	StrCpy(pProperty->entry_name, "/");
	pProperty->entry_type = FS_DIAG_FTYPE_DIR;
	pProperty->mode = 0x4001;
	pProperty->size = 2;
	pProperty->atime = 0;//0x578db4b3;
	pProperty->mtime = 0;// 0x578db4b3;
	pProperty->ctime = 0;// 0x578db4b3;
	m_wndFileView.SetItemData(m_wndFileView.hRoot, (DWORD_PTR)pProperty);
}

void CFileView::OnContextMenu(CWnd* pWnd, CPoint point)
{
	CTreeCtrl* pWndTree = (CTreeCtrl*) &m_wndFileView;
	ASSERT_VALID(pWndTree);

	if (pWnd != pWndTree)
	{
		CDockablePane::OnContextMenu(pWnd, point);
		return;
	}

	if (point != CPoint(-1, -1))
	{
		// 클릭한 항목을 선택합니다.
		CPoint ptTree = point;
		pWndTree->ScreenToClient(&ptTree);

		UINT flags = 0;
		HTREEITEM hTreeItem = pWndTree->HitTest(ptTree, &flags);
		if (hTreeItem != NULL)
		{
			pWndTree->SelectItem(hTreeItem);
		}
	}

	pWndTree->SetFocus();
	theApp.GetContextMenuManager()->ShowPopupMenu(IDR_POPUP_EXPLORER, point.x, point.y, this, TRUE);
}

void CFileView::AdjustLayout()
{
	if (GetSafeHwnd() == NULL)
	{
		return;
	}

	CRect rectClient;
	GetClientRect(rectClient);

	int cyTlb = m_wndToolBar.CalcFixedLayout(FALSE, TRUE).cy;

	m_wndToolBar.SetWindowPos(NULL, rectClient.left, rectClient.top, rectClient.Width(), cyTlb, SWP_NOACTIVATE | SWP_NOZORDER);
	m_wndFileView.SetWindowPos(NULL, rectClient.left + 1, rectClient.top + cyTlb + 1, rectClient.Width() - 2, rectClient.Height() - cyTlb - 2, SWP_NOACTIVATE | SWP_NOZORDER);
}

void CFileView::OnCollapseAll()
{
	int index;
	HTREEITEM hItem = m_wndFileView.GetRootItem();
	int nImage;
	int nSelectedImage;

	//OnCollapseAll();

	m_wndFileView.m_Hitem_FindedFolderList.RemoveAll();
	m_wndFileView.m_Hitem_FindedFolderList.Add(hItem); //m_Hitem_FindedFolderList will be filled..

	do
	{
		index = m_wndFileView.m_Hitem_FindedFolderList.GetCount() - 1;
		hItem = m_wndFileView.m_Hitem_FindedFolderList.GetAt(index);
		m_wndFileView.m_Hitem_FindedFolderList.RemoveAt(index);

		// get a handle to the first child item
		m_wndFileView.Expand(hItem, TVE_COLLAPSE);
		HTREEITEM hSub = m_wndFileView.GetChildItem(hItem);
		// iterate as long a new item is found
		while (hSub)
		{
			m_wndFileView.GetItemImage(hSub, nImage, nSelectedImage);
			if (nImage == IMAGE_ICON_FOLDER) //Folder 인 경우..
			{
				m_wndFileView.m_Hitem_FindedFolderList.Add(hSub); //ProhibitFolder and Bland Folder should be skipped...
			}
			hSub = m_wndFileView.GetNextSiblingItem(hSub);
		}

	} while (m_wndFileView.m_Hitem_FindedFolderList.GetCount());

}

void CFileView::OnFileOpen()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	m_wndFileView.OpenFile();
}

void CFileView::OnFileOpenWith()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
}

void CFileView::OnDummyCompile()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
}


void CFileView::OnPaint()
{
	CPaintDC dc(this); // 그리기를 위한 디바이스 컨텍스트입니다.

	CRect rectTree;
	m_wndFileView.GetWindowRect(rectTree);
	ScreenToClient(rectTree);

	rectTree.InflateRect(1, 1);
	dc.Draw3dRect(rectTree, ::GetSysColor(COLOR_3DSHADOW), ::GetSysColor(COLOR_3DSHADOW));
}

void CFileView::OnSetFocus(CWnd* pOldWnd)
{
	CDockablePane::OnSetFocus(pOldWnd);

	m_wndFileView.SetFocus();
}

void CFileView::OnChangeVisualStyle()
{
	m_wndToolBar.CleanUpLockedImages();
	m_wndToolBar.LoadBitmap(theApp.m_bHiColorIcons ? IDB_EXPLORER_24 : IDR_EXPLORER, 0, 0, TRUE /* 잠금 */);

	m_FileViewImages.DeleteImageList();

	UINT uiBmpId = theApp.m_bHiColorIcons ? IDB_FILE_VIEW_24 : IDB_FILE_VIEW;

	CBitmap bmp;
	if (!bmp.LoadBitmap(uiBmpId))
	{
		TRACE(_T("비트맵을 로드할 수 없습니다. %x\n"), uiBmpId);
		ASSERT(FALSE);
		return;
	}

	BITMAP bmpObj;
	bmp.GetBitmap(&bmpObj);

	UINT nFlags = ILC_MASK;

	nFlags |= (theApp.m_bHiColorIcons) ? ILC_COLOR24 : ILC_COLOR4;

	m_FileViewImages.Create(16, bmpObj.bmHeight, nFlags, 0, 0);
	m_FileViewImages.Add(&bmp, RGB(255, 0, 255));

	m_wndFileView.SetImageList(&m_FileViewImages, TVSIL_NORMAL);
}

void  CFileView::DumpAllItem()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	//CFileDialog cfdlg(TRUE, )
	CString SelectPath;
	HTREEITEM SelItem = m_wndFileView.GetRootItem();
	HTREEITEM current;
	int nImage;
	int nSelectedImage;
	int i, j;
	int AddnumFolder;
	CString StrTemp;
	CString selPcPath;
	bool bMatched = FALSE;
	if (!m_Port.m_SerialComm.GetOpenFlag())
	{
		m_Port.m_SerialComm.DispError();
		return;
	}


	strFolderList.RemoveAll();
	strFileList.RemoveAll();
	strLinkList.RemoveAll();
	strFailedList.RemoveAll();
	nSavedFile = 0;
	nSavedFolder = 0;

	m_wndFileView.GetItemImage(SelItem, nImage, nSelectedImage);

	if (nImage == IMAGE_ICON_FOLDER) //Folder 인 경우..
	{
		current = SelItem;
		CFolderPickerDialog dlg(NULL, OFN_EXPLORER);
		if (IDOK != dlg.DoModal())
			return;

		selPcPath = dlg.GetPathName();

		SelectPath = m_wndFileView.GetItemText(current);
		SelectPath.Remove('/');
		FolderNameforPC = selPcPath + "\\" + SelectPath;
		FolderNameforPC.Replace("/", "\\");
		//		CreateDirectory(FolderNameforPC, NULL);

		fullpath.Empty();
		while (current != NULL)
		{
			CString thistext = m_wndFileView.GetItemText(current);
			fullpath = _T("/") + thistext + fullpath;
			current = m_wndFileView.GetParentItem(current);
		}
		fullpath.Replace("///", "/");
		fullpath.Replace("//", "/");

		//	GetFileName_Data(fullpath, FolderNameforPC, &strFailedList);

		//		nSavedItem += strFileList.GetCount();
		//		strFileList.RemoveAll();

		strFolderList.Add(fullpath);
		nSavedFolder++;

		SaveJobFinished = FALSE;
		pThreadDumpingPopup = ::AfxBeginThread(ThreadDumpingPopup, this, THREAD_PRIORITY_LOWEST);
		g_PopUpDlgEvent.Lock();

		do
		{
			searchPath = strFolderList[strFolderList.GetCount() - 1];
			searchPath.Replace("//", "/");
			strFolderList.RemoveAt(strFolderList.GetCount() - 1);

			searchPath.Replace("//", "/");

			StrTemp = searchPath;
			int start = StrTemp.Find(SelectPath, 0);
			StrTemp = StrTemp.Mid(start);

			FolderNameforPC = selPcPath + "/" + StrTemp;
			FolderNameforPC.Replace("//", "/");
			FolderNameforPC.Replace("/", "\\");
			CreateDirectory(FolderNameforPC, NULL);

			bMatched = FALSE;
			for (j = 0; j < m_wndFileView.ProhibitFolder.GetSize(); j++)
			{
				if (!m_wndFileView.ProhibitFolder.GetAt(j).Compare(searchPath))
				{
					bMatched = TRUE;
					//strFailedList.Add(StrTemp);
					break;
				}
			}
			if (bMatched)
				continue;

			AddnumFolder = m_wndFileView.GetCurrentItemsName(searchPath, &strFolderList, &strFileList, &strLinkList, searchPath);

			if (AddnumFolder == -1)
				strFailedList.Add(searchPath + "/");

			nSavedFolder += AddnumFolder - strFileList.GetCount();

			if (strFileList.GetCount() > 0)
			{
				StrTemp = searchPath;
				StrTemp.Replace("//", "/");
				GetFileName_Data(StrTemp, FolderNameforPC, &strFileList, &strFailedList);
				nSavedFile += strFileList.GetCount();
				strFileList.RemoveAll();

			}
			//////////////////////////////
			if (HndDumpingPopupDlg)
				::PostMessage(HndDumpingPopupDlg, _PROGRESS_UPDATE_, strFolderList.GetSize(), 0);
		} while (strFolderList.GetSize());

	}// 폴더인경우..
	if (HndDumpingPopupDlg)
		::PostMessage(HndDumpingPopupDlg, _PROGRESS_CLOSE_, 0, 0);

	SaveJobFinished = TRUE;

	if (!strFailedList.IsEmpty())
	{
		StrTemp.SetString("Get FileData Was Failed!\r\n");
		for (i = 0; i < strFailedList.GetSize(); i++)
			StrTemp += strFailedList[i] + "\r\n";
		AfxMessageBox(StrTemp, MB_ICONWARNING);
	}
	else
	{
		StrTemp.Format("Saving %s to PC finished !!\r\n Folder: %d  File: %d", fullpath, nSavedFolder, nSavedFile);
		AfxMessageBox(StrTemp, MB_ICONINFORMATION);
		//strcpy(excute_str, "C:\\Windows\\explorer.exe  ");
		StrTemp.Format("explorer.exe %s", selPcPath);
		WinExec(StrTemp, SW_NORMAL);
		//		ShellExecute(NULL, "open",
		//			StrTemp, // any folder name
		//			NULL,
		//			NULL,
		//			SW_SHOW
		//			);
	}
}

void CFileView::OnSaveSelectedItemToPc()
{
	OnSaveToPc(FALSE);
}


void CFileView::OnSaveAllItemToPc()
{
	OnSaveToPc(TRUE);
}

void CFileView::OnSaveToPc(BOOL bAll_Item)
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	//CFileDialog cfdlg(TRUE, )
	CString SelectPath;
	HTREEITEM SelItem;
	HTREEITEM current;
	int nImage;
	int nSelectedImage;
	int i,j;
	int AddnumFolder;
	CString StrTemp;
	CString selPcPath;
	bool bMatched = FALSE;
	efs2_diag_readdir_rsp_type* pData;

	if(bAll_Item)
		SelItem = m_wndFileView.GetRootItem();
	else
		SelItem = m_wndFileView.GetSelectedItem();
	if (!m_Port.m_SerialComm.GetOpenFlag())
	{
		m_Port.m_SerialComm.DispError();
		return;
	}
	
	strFolderList.RemoveAll();
	strFileList.RemoveAll();
	strLinkList.RemoveAll();
	strFailedList.RemoveAll();
	nSavedFile = 0;
	nSavedFolder = 0;
	SaveJobFinished = FALSE;
	bCanceledByUser = FALSE;
	m_wndFileView.GetItemImage(SelItem, nImage, nSelectedImage);

	if (nImage == IMAGE_ICON_FOLDER) //Folder 인 경우..
	{
		current = SelItem;

		LPCTSTR lpszTitle = _T("Select folder for saving EFS items");
		UINT	uFlags = BIF_RETURNONLYFSDIRS | BIF_USENEWUI;
		CFolderDialog dlg(lpszTitle, PrevFolder, this, uFlags);

		if (IDOK != dlg.DoModal())
			return;

		selPcPath = dlg.GetFolderPath();
		PrevFolder = selPcPath;

		SelectPath = m_wndFileView.GetItemText(current);
		SelectPath.Remove('/');
		FolderNameforPC = selPcPath + "\\" + SelectPath;
		FolderNameforPC.Replace("/", "\\");
//		CreateDirectory(FolderNameforPC, NULL);

		fullpath.Empty();
		while (current != NULL)
		{
			CString thistext = m_wndFileView.GetItemText(current);
			fullpath = _T("/") + thistext + fullpath;
			current = m_wndFileView.GetParentItem(current);
		}
		fullpath.Replace("///", "/");
		fullpath.Replace("//", "/");

	//	GetFileName_Data(fullpath, FolderNameforPC, &strFailedList);

//		nSavedItem += strFileList.GetCount();
//		strFileList.RemoveAll();
		
		strFolderList.Add(fullpath);
		nSavedFolder++;

		SaveJobFinished = FALSE;
		bCanceledByUser = FALSE;

		pThreadDumpingPopup = ::AfxBeginThread(ThreadDumpingPopup, this, THREAD_PRIORITY_LOWEST);
		g_PopUpDlgEvent.Lock();

		do
		{
			g_usercancel_cs.Lock();
			if (bCanceledByUser)
			{
				g_usercancel_cs.Unlock();
				break;
			}
			g_usercancel_cs.Unlock();

			searchPath = strFolderList[strFolderList.GetCount() - 1];
			searchPath.Replace("//", "/");
			strFolderList.RemoveAt(strFolderList.GetCount() - 1);

			searchPath.Replace("//", "/");

			StrTemp = searchPath;
			int start = StrTemp.Find(SelectPath, 0);
			StrTemp = StrTemp.Mid(start);

			FolderNameforPC = selPcPath + "/" + StrTemp;
			FolderNameforPC.Replace("//", "/");
			FolderNameforPC.Replace("/", "\\");
			CreateDirectory(FolderNameforPC, NULL);

			bMatched = FALSE;
			for (j = 0; j < m_wndFileView.ProhibitFolder.GetSize(); j++)
			{
				if (!m_wndFileView.ProhibitFolder.GetAt(j).Compare(searchPath))
				{
					bMatched = TRUE;
					//strFailedList.Add(StrTemp);
					break;
				}
			}
			if (bMatched)
				continue;

			AddnumFolder = m_wndFileView.GetCurrentItemsName(searchPath, &strFolderList,&strFileList, &strLinkList, searchPath);

			if (AddnumFolder == -1)
				strFailedList.Add(searchPath+"/");

			nSavedFolder += AddnumFolder - strFileList.GetCount();

			if (strFileList.GetCount() > 0)
			{
				StrTemp = searchPath;
				StrTemp.Replace("//", "/");
				GetFileName_Data(StrTemp, FolderNameforPC,&strFileList, &strFailedList);
				nSavedFile += strFileList.GetCount();
				strFileList.RemoveAll();

			}
			//////////////////////////////
			if (HndDumpingPopupDlg)
				::PostMessage(HndDumpingPopupDlg, _PROGRESS_UPDATE_, strFolderList.GetSize(), 0);
		} while (strFolderList.GetSize());
		if (HndDumpingPopupDlg)
			::PostMessage(HndDumpingPopupDlg, _PROGRESS_CLOSE_, strFolderList.GetSize(), 0);

	}// 폴더인경우..
	else if (nImage == IMAGE_ICON_FILE) //File 인 경우
	{

		SelectPath = m_wndFileView.GetItemText(SelItem);
		current = SelItem;
		SelectPath.Remove(0xA);

		CFileDialog dlg(FALSE, NULL, SelectPath, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT);
		if (IDOK != dlg.DoModal())
			return;

		selPcPath = dlg.GetPathName();

		SelectPath = m_wndFileView.GetItemText(current);
		SelectPath.Remove('/');
		FolderNameforPC = selPcPath + "\\" + SelectPath;
		FolderNameforPC.Replace("/", "\\");
		

		fullpath.Empty();
		while (current != NULL)
		{
			CString thistext = m_wndFileView.GetItemText(current);
			fullpath = _T("/") + thistext + fullpath;
			current = m_wndFileView.GetParentItem(current);
		}
		fullpath.Replace("///", "/");
		fullpath.Remove(0xA);

		searchPath = fullpath;
		pData = (efs2_diag_readdir_rsp_type*)m_wndFileView.GetItemData(SelItem);
		if (pData->size > 100 * 1024)
		{
			SaveJobFinished = FALSE;
			pThreadDumpingPopup = ::AfxBeginThread(ThreadDumpingPopup, this, THREAD_PRIORITY_LOWEST);
			g_PopUpDlgEvent.Lock();
			if(HndDumpingPopupDlg)
				::PostMessage(HndDumpingPopupDlg, _PROGRESS_UPDATE_,100, 0);
		}

		
		if (TRUE != GetFileRawData(fullpath, selPcPath))
			strFailedList.Add(fullpath);
		else
		{
			int crop = selPcPath.ReverseFind('\\');
			selPcPath = selPcPath.Mid(0, crop);
			nSavedFile++;

		}
	}
#if 0
	else if (nImage == IMAGE_ICON_PROHIBITED_DIR) //Prohibited Folder 인 경우
	{
		StrTemp.Format("No permission to access to %s!", m_wndFileView.GetItemText(current));
		AfxMessageBox(StrTemp, MB_ICONWARNING);
		return;
	}
#endif

	SaveJobFinished = TRUE;
	if (bCanceledByUser)
	{
		AfxMessageBox("Job was canceled by User!", MB_ICONWARNING);
		return;
	}

	if (!strFailedList.IsEmpty())
	{
		StrTemp.SetString("Get FileData Was Failed!\r\n");
		for (i = 0; i < strFailedList.GetSize(); i++)
			StrTemp += strFailedList[i] + "\r\n";
		AfxMessageBox(StrTemp, MB_ICONWARNING);
	}
	else
	{
		StrTemp.Format("Saving %s to PC finished !!\r\n Folder: %d  File: %d", fullpath, nSavedFolder, nSavedFile);
		AfxMessageBox(StrTemp, MB_ICONINFORMATION);
		//strcpy(excute_str, "C:\\Windows\\explorer.exe  ");
		StrTemp.Format("explorer.exe %s", selPcPath);
		WinExec(StrTemp, SW_NORMAL);
//		ShellExecute(NULL, "open",
//			StrTemp, // any folder name
//			NULL,
//			NULL,
//			SW_SHOW
//			);
	}
}


void CFileView::GetFileName_Data(CString efsPath, CString PcPath, CStringArray* pFileList, CStringArray* pFailedList)
{
	int i;
	CString StrTemp;
	int start;
	CString FileName;
	CString SaveToPcPath;

	//int numFolder = m_wndFileView.GetCurrentFileNames(efsPath, &strFileList, efsPath);

	for (i = 0; i < strFileList.GetSize(); i++)
	{
		StrTemp = strFileList[i];
		StrTemp.Remove(0x0A);
		start = StrTemp.ReverseFind('/');
		FileName = StrTemp.Mid(start+1);
		SaveToPcPath = PcPath + "\\" + FileName;
		if (TRUE != GetFileRawData(strFileList[i], SaveToPcPath))
			pFailedList->Add(StrTemp);
	}

}


BOOL CFileView::GetFileRawData(CString CurPath, CString SaveToPcPath)
{
	int nRet = 0;
	CString Cresult, Ctemp;
	CFile helpfile;
	uint32 seq_num = 0;
	CString CStrResult;
	CFile f;
	CArchive *ar = NULL;
	uint32 fd;
	uint32 offset;

	if (!f.Open(SaveToPcPath, CFile::modeCreate | CFile::modeWrite))
	{
		CString msg;
		msg.Format("%s could not be created!", SaveToPcPath);
		AfxMessageBox(msg);
		return FALSE;
	}

	fd = m_wndFileView.OpenFileHander(CurPath, O_RDONLY);
	if (fd == -1)
	{
		f.Close();
		return FALSE;
	}

	offset = 0;
	ar = new CArchive(&f, CArchive::store);

	do {
		Request.efs2_req.hdr.command_code = DIAG_SUBSYS_CMD_F;
		Request.efs2_req.hdr.subsys_id = DINAMIC_SELECT_FS;
		Request.efs2_req.hdr.subsys_cmd_code = EFS2_DIAG_READ;
		Request.efs2_req.read.fd = fd;
		Request.efs2_req.read.offset = offset;
		Request.efs2_req.read.nbyte = FS_DIAG_MAX_READ_REQ;

		int pkt_len = sizeof(efs2_diag_read_req_type);
		memset(&Response, 0x00, sizeof(diag_rsp_type));

		nRet = m_Port.AsyncTxRx(&Request, &Response, pkt_len, 1000, FALSE);

		if (nRet != RX_ACK || Response.cmd_code != DIAG_SUBSYS_CMD_F)
		{
			AfxMessageBox("Receive Packet Fail");
			return FALSE;
		}

		if (Response.efs2_rsp.read.diag_errno == ENOERR && Response.efs2_rsp.read.bytes_read != -1)
		{
			if (f != NULL)
			{
				ar->Write((void*)Response.efs2_rsp.read.data, Response.efs2_rsp.read.bytes_read);
				//delete ar;
			}
		}
		offset += Response.efs2_rsp.read.bytes_read;

	} while (Response.efs2_rsp.read.bytes_read >= FS_DIAG_MAX_READ_REQ);

	if (ar != NULL)
		delete ar;

	f.Close();

	m_wndFileView.CloseFileHandle(fd);

	if (Response.efs2_rsp.read.bytes_read != -1)
		return TRUE;
	else
		return FALSE;

#if 0
	Request.fs_op.header.cmd_code = DIAG_FS_OP_F;
	Request.fs_op.header.op = FS_DIAG_READ_FILE;
	StrCpy(Request.fs_op.read.filename.file, CurPath);
	Request.fs_op.read.filename.len = strlen(Request.fs_op.read.filename.file) + 1;
	Request.fs_op.read.seq_num = seq_num;
	int pkt_len = (Request.fs_op.read.filename.len + sizeof(fs_diag_read_req_type) - sizeof(Request.fs_op.read.filename.file));

	memset(&Response, 0x00, sizeof(diag_rsp_type));

	nRet = m_Port.AsyncTxRx(&Request, &Response, pkt_len, 1000, FALSE);


	if (nRet != RX_ACK || Response.cmd_code != DIAG_FS_OP_F)
	{
		AfxMessageBox("Receive Packet Fail");
		return FALSE;
	}
	
	if (!f.Open(SaveToPcPath, CFile::modeCreate | CFile::modeWrite))
	{
		CString msg;
		msg.Format("%s could not be created!", SaveToPcPath);
		AfxMessageBox(msg);
		return FALSE;
	}

	if (Response.fs_op.header.status == EFS1_OKAY_S)
	{
		if (f != NULL)
		{
			ar = new CArchive(&f, CArchive::store);
			ar->Write((void*)Response.fs_op.fread.block.data, Response.fs_op.fread.block.len);
			//delete ar;
		}

		if (Response.fs_op.fread.more)
		{
			do
			{
				seq_num++;
				Request.fs_op.header.cmd_code = DIAG_FS_OP_F;
				Request.fs_op.header.op = FS_DIAG_READ_FILE;
				StrCpy(Request.fs_op.read.filename.file, CurPath);
				Request.fs_op.read.filename.len = strlen(Request.fs_op.read.filename.file) + 1;
				Request.fs_op.read.seq_num = seq_num;
				int pkt_len = sizeof(fs_diag_read_req_type) - sizeof(Request.fs_op.read.filename);


				memset(&Response, 0x00, sizeof(diag_rsp_type));

				nRet = m_Port.AsyncTxRx(&Request, &Response, pkt_len, 1000, FALSE);


				if (nRet != RX_ACK || Response.cmd_code != DIAG_FS_OP_F)
				{
					AfxMessageBox("Receive Packet Fail");
					return FALSE;
				}

				if (Response.fs_op.header.status == EFS1_OKAY_S)
				{
					if (f != NULL)
					{
						//	ar = new CArchive(&f, CArchive::store);
						if (ar != NULL)
							ar->Write((void*)Response.fs_op.nread.block.data, Response.fs_op.nread.block.len);
						//delete ar;
					}
				}
			} while (Response.fs_op.header.status == EFS1_OKAY_S && Response.fs_op.nread.more);
		}
	}
	if(ar !=NULL)
		delete ar;
	
	f.Close();

	if (Response.fs_op.header.status == EFS1_OKAY_S)
		return TRUE;
	else
		return FALSE;
#endif
}

void CFileView::OnDeleteDirFile() 
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	CString SelectPath;
	int nImage;
	int i;
	int numItem;
	int nSelectedImage;
	CString FolderNameforPC;
	CString StrTemp;
	CString selPcPath;
	HTREEITEM current = m_wndFileView.GetSelectedItem();
	HTREEITEM selitem;
	HTREEITEM selitemparent;
	int DataAddress;
	if (!m_Port.m_SerialComm.GetOpenFlag())
	{
		m_Port.m_SerialComm.DispError();
		return;
	}


	StrTemp.Format("Are you sure to remove %s ?", m_wndFileView.GetItemText(current));

	if (IDYES != AfxMessageBox(StrTemp, MB_YESNO))
		return;

	selitem = current;
	fullpath.Empty();
	while (current != NULL)
	{
		CString thistext = m_wndFileView.GetItemText(current);
		fullpath = _T("/") + thistext + fullpath;
		current = m_wndFileView.GetParentItem(current);
	}
	fullpath.Replace("///", "/");
	
	m_wndFileView.GetItemImage(selitem, nImage, nSelectedImage);
	
	strFolderList.RemoveAll();
	strFileList.RemoveAll();
	strFailedList.RemoveAll();

	selitemparent = m_wndFileView.GetParentItem(selitem);

	if (nImage == IMAGE_ICON_FOLDER) //Folder 인 경우..
	{

		strFolderList.Add(fullpath);
		do
		{
			searchPath = strFolderList[strFolderList.GetCount() - 1];
			searchPath.Replace("//", "/");
			
			strFileList.RemoveAll();
			numItem = m_wndFileView.GetCurrentItemsName(searchPath, &strFolderList, &strFileList, &strLinkList, searchPath);
			if (numItem == -1)
				strFailedList.Add(searchPath + "/");

			for (i = 0;  i< strFileList.GetSize(); i++)
			{
				if (FALSE == RemoveFile(strFileList[i], NULL))
					strFailedList.Add(strFileList[i]);
			}

			if (numItem == 0 || numItem == strFileList.GetSize()) //새로운 폴더가 없는 경우..
			{
				if (FALSE == RemoveFolder(searchPath, NULL))
					strFailedList.Add(searchPath+"/");
				strFolderList.RemoveAt(strFolderList.GetCount() - 1);
			}
		} while (strFolderList.GetSize());

//		int DataAddress = m_wndFileView.GetItemData(selitem);
//		if (DataAddress != NULL)
//			delete((void*)DataAddress);
//		m_wndFileView.DeleteChildItems(selitem);

		m_wndFileView.DeleteChildItemsData(selitem, TRUE);
		DataAddress = m_wndFileView.GetItemData(selitem);
		if (DataAddress != NULL)
			delete((void*)DataAddress);
		m_wndFileView.DeleteItem(selitem);
		m_wndFileView.SelectItem(selitemparent);
	}
	else if (nImage == IMAGE_ICON_FILE) //File 인 경우
	{
		if (FALSE == RemoveFile(fullpath, selitem))
			strFailedList.Add(fullpath);
		m_wndFileView.SelectItem(selitemparent);
	}

	if (!strFailedList.IsEmpty())
	{
		CString StrOutMsg("Remove file Fail! \r\n");
		for (i = 0; i < strFailedList.GetSize(); i++)
			StrOutMsg += strFailedList[i] + "\r\n";
		AfxMessageBox(StrOutMsg, MB_ICONWARNING);
	}

//	if(selitemparent != NULL)
//		m_wndFileView.DeleteChildItems(selitemparent);

//	m_wndFileView.CreateChildTree(selitemparent);
//	m_wndFileView.SelectItem(selitemparent);
}


BOOL CFileView::RemoveFile(CString filePath, HTREEITEM selitem)
{
	int pkt_len;
	int nRet;
	CEFSExplorer2Doc* efsexplorerdoc = (CEFSExplorer2Doc*)((CMainFrame*)AfxGetMainWnd())->GetActiveDocument();
	CEFSExplorer2View* efsexplorerview = (CEFSExplorer2View*)((CMainFrame*)AfxGetMainWnd())->GetActiveView();

	Request.efs2_req.hdr.command_code = DIAG_SUBSYS_CMD_F;
	Request.efs2_req.hdr.subsys_id = DINAMIC_SELECT_FS;
	Request.efs2_req.hdr.subsys_cmd_code = EFS2_DIAG_UNLINK;
	StrCpy(Request.efs2_req.unlink.path, filePath);
	pkt_len = FPOS(efs2_diag_unlink_req_type, path) + filePath.GetLength()+1;//  sizeof(efs2_diag_unlink_req_type);

	nRet = m_Port.AsyncTxRx(&Request, &Response, pkt_len, 1000, FALSE);


	if (nRet != RX_ACK || Response.cmd_code != DIAG_SUBSYS_CMD_F)
	{
		//AfxMessageBox("Receive Packet Fail");
		return FALSE;
	}
	if (Response.efs2_rsp.unlink.diag_errno == ENOERR)
	{
		if (selitem != NULL)
		{
			int DataAddress = m_wndFileView.GetItemData(selitem);
			if (DataAddress != NULL)
				delete((void*)DataAddress);
			m_wndFileView.DeleteItem(selitem);
		}
		//		AfxMessageBox("File Removed successfully");

		if (!filePath.Compare(efsexplorerdoc->CStrOpenedPath))
		{
			efsexplorerdoc->CStrOpenedPath.Empty();
			BYTE Data;
			efsexplorerview->m_HEdit.SetData(&Data, 0);
		}

		return TRUE;
	}
	else
	{
		//	AfxMessageBox("Remove file Fail!", MB_ICONWARNING);
		return FALSE;
	}


#if 0
	Request.fs_op.header.cmd_code = DIAG_FS_OP_F;
	Request.fs_op.header.op = FS_DIAG_REMOVE_FILE;
	StrCpy(Request.fs_op.rmfile.filename.file, filePath);
	Request.fs_op.rmfile.filename.len = strlen(Request.fs_op.rmfile.filename.file) + 1;
	pkt_len = sizeof(fs_diag_rmfile_req_type) + Request.fs_op.rmfile.filename.len - sizeof(Request.fs_op.rmfile.filename.file);

	memset(&Response, 0x00, sizeof(diag_rsp_type));

	nRet = m_Port.AsyncTxRx(&Request, &Response, pkt_len, 1000, FALSE);


	if (nRet != RX_ACK || Response.cmd_code != DIAG_FS_OP_F)
	{
//		AfxMessageBox("Receive Packet Fail");
		return FALSE;
	}
	if (Response.fs_op.header.status == EFS1_OKAY_S)
	{
		if(selitem != NULL)
			m_wndFileView.DeleteItem(selitem);
//		AfxMessageBox("File Removed successfully");
		return TRUE;
	}
	else
	{
	//	AfxMessageBox("Remove file Fail!", MB_ICONWARNING);
		return FALSE;
	}
#endif
}


BOOL CFileView::RemoveFolder(CString efsPath, HTREEITEM selitem)
{
	int pkt_len;
	int nRet;

	Request.efs2_req.hdr.command_code = DIAG_SUBSYS_CMD_F;
	Request.efs2_req.hdr.subsys_id = DINAMIC_SELECT_FS;
	Request.efs2_req.hdr.subsys_cmd_code = EFS2_DIAG_RMDIR;
	StrCpy(Request.efs2_req.rmdir.path, efsPath);
	pkt_len = FPOS(efs2_diag_unlink_req_type, path) + efsPath.GetLength()+1;//sizeof(efs2_diag_rmdir_req_type);


	nRet = m_Port.AsyncTxRx(&Request, &Response, pkt_len, 1000, FALSE);

	if (nRet != RX_ACK || Response.cmd_code != DIAG_SUBSYS_CMD_F)
	{
		//AfxMessageBox("Receive Packet Fail");
		return FALSE;
	}
	if (Response.efs2_rsp.rmdir.diag_errno == ENOERR)
	{
		if (selitem != NULL)
		{
			m_wndFileView.DeleteChildItemsData(selitem,FALSE);
			int DataAddress = m_wndFileView.GetItemData(selitem);
			if (DataAddress != NULL)
				delete((void*)DataAddress);
			m_wndFileView.DeleteItem(selitem);
		}
		//		AfxMessageBox("Folder Removed successfully");
		return TRUE;
	}
	else
	{
		//		AfxMessageBox("Remove file Fail!", MB_ICONWARNING);
		return FALSE;
	}

#if 0
	Request.fs_op.header.cmd_code = DIAG_FS_OP_F;
	Request.fs_op.header.op = FS_DIAG_RMDIR;
	StrCpy(Request.fs_op.rmdir.filename.file, efsPath);
	Request.fs_op.rmdir.filename.len = strlen(Request.fs_op.rmdir.filename.file) + 1;
	pkt_len = (Request.fs_op.rmdir.filename.len + sizeof(fs_diag_rmdir_req_type) - sizeof(Request.fs_op.rmdir.filename.file));

	memset(&Response, 0x00, sizeof(diag_rsp_type));

	nRet = m_Port.AsyncTxRx(&Request, &Response, pkt_len, 1000, FALSE);


	if (nRet != RX_ACK || Response.cmd_code != DIAG_FS_OP_F)
	{
//		AfxMessageBox("Receive Packet Fail");
		return FALSE;
	}
	if (Response.fs_op.header.status == EFS1_OKAY_S)
	{
		if (selitem != NULL)
			m_wndFileView.DeleteItem(selitem);
//		AfxMessageBox("Folder Removed successfully");
		return TRUE;
	}
	else
	{
//		AfxMessageBox("Remove file Fail!", MB_ICONWARNING);
		return FALSE;
	}
#endif
}



UINT ThreadDumpingPopup(LPVOID pParam)
{
	CWnd* pWind = (CWnd*)pParam;
	DumpingPopup dlg(pWind);
	dlg.DoModal();
	return 0;
}


UINT ThreadScanningPopup(LPVOID pParam)
{
	CWnd* pWind = (CWnd*)pParam;
	CScanningPopup dlg(pWind);
	dlg.DoModal();
	return 0;
}



void CFileView::OnExplorerRename()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	CString PreFixPath;
	CString TmpOldFullPath;
	CString TmpNewFullPath;

	HTREEITEM current = m_wndFileView.GetSelectedItem();
	RenStr = m_wndFileView.GetItemText(current);

	m_wndFileView.EditLabel(current);

}


void CFileView::OnExplorerNewDir()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	int pkt_len;
	int nRet;
	int nImage;
	int nSelectedImage;
	HTREEITEM ParentItem;
	HTREEITEM current;
	HTREEITEM newitem;
	int i;
	int j = 0;
	CStringArray strFolderList, strFileList, strLinkList;
	boolean bMatched;

	CString TargetPath;
	CString NewFolderName("NewDir");

	HTREEITEM selitem = m_wndFileView.GetSelectedItem();
	m_wndFileView.GetItemImage(selitem, nImage, nSelectedImage);

	if (nImage == IMAGE_ICON_FOLDER) //Folder 인 경우..
		ParentItem = selitem;
	else
		ParentItem = m_wndFileView.GetParentItem(selitem);

	if (ParentItem == NULL)
		return;

	m_wndFileView.Expand(ParentItem, TVE_EXPAND);
	m_wndFileView.EnsureVisible(ParentItem);


	current = ParentItem;

	while (current != NULL)
	{
		CString thistext = m_wndFileView.GetItemText(current);
		TargetPath = _T("/") + thistext + TargetPath;
		current = m_wndFileView.GetParentItem(current);
	}
	TargetPath.Replace("///", "/");
	TargetPath.Replace("//", "/");


//	numItem = m_wndFileView.GetCurrentDirNames(TargetPath, &strFolderList);

	if (m_wndFileView.ItemHasChildren(ParentItem))
	{
		HTREEITEM hKid = m_wndFileView.GetChildItem(ParentItem);
		m_wndFileView.GetItemImage(hKid, nImage, nSelectedImage);
		if (nImage == IMAGE_ICON_FOLDER) //Folder 인 경우..
			strFolderList.Add(m_wndFileView.GetItemText(hKid));
		while (hKid = m_wndFileView.GetNextSiblingItem(hKid))
		{
			m_wndFileView.GetItemImage(hKid, nImage, nSelectedImage);
			if (nImage == IMAGE_ICON_FOLDER) //Folder 인 경우..
				strFolderList.Add(m_wndFileView.GetItemText(hKid));
			//kidcount++;
		}
	}

	do {
		bMatched = FALSE;
		for (i = 0; i < strFolderList.GetSize(); i++)
		{
			if (!NewFolderName.Compare(strFolderList[i]))
			{
				bMatched = TRUE;
				//strFailedList.Add(StrTemp);
				break;
			}
		}
		if(bMatched)
			NewFolderName.Format("NewDir_%d", ++j);
	} while (bMatched);



	TargetPath = TargetPath+ "/" + NewFolderName;
	TargetPath.Replace("//", "/");

	Request.efs2_req.hdr.command_code = DIAG_SUBSYS_CMD_F;
	Request.efs2_req.hdr.subsys_id = DINAMIC_SELECT_FS;
	Request.efs2_req.hdr.subsys_cmd_code = EFS2_DIAG_MKDIR;
	Request.efs2_req.mkdir.mode = FS_DIAG_FTYPE_DIR;
	StrCpy(Request.efs2_req.mkdir.path, TargetPath);
	pkt_len = FPOS(efs2_diag_mkdir_req_type, path) + TargetPath.GetLength()+1;// sizeof(efs2_diag_mkdir_req_type);

	nRet = m_Port.AsyncTxRx(&Request, &Response, pkt_len, 1000, FALSE);

	if (nRet != RX_ACK || Response.cmd_code != DIAG_SUBSYS_CMD_F)
	{
		//AfxMessageBox("Receive Packet Fail");
		return;
	}
	if (Response.efs2_rsp.mkdir.diag_errno == ENOERR)
	{
		newitem = m_wndFileView.InsertItem(NewFolderName, 0/* nImage */, 0/* nSelectedImage */, ParentItem, TVI_FIRST);
		efs2_diag_readdir_rsp_type* pProperty;
		pProperty = new efs2_diag_readdir_rsp_type;
		StrCpy(pProperty->entry_name, NewFolderName);
		pProperty->entry_type = FS_DIAG_FTYPE_DIR;
		pProperty->mode = 0x4001;
		pProperty->size = 2;
		pProperty->atime = 0;//0x578db4b3;
		pProperty->mtime = 0;// 0x578db4b3;
		pProperty->ctime = 0;// 0x578db4b3;
		m_wndFileView.SetItemData(newitem, (DWORD_PTR)pProperty);
		m_wndFileView.EnsureVisible(newitem);
		m_wndFileView.SelectItem(newitem);
		m_wndFileView.EditLabel(newitem);

		return;
	}
	else
	{
		AfxMessageBox("Make Folder was Failed!", MB_ICONWARNING);
		return;
	}
	
}


void CFileView::OnExplorerNewFile()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.

	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	int pkt_len;
	int nRet;
	int nImage;
	int nSelectedImage;
	HTREEITEM ParentItem;
	HTREEITEM current;
	HTREEITEM newitem;
	int i;
	int j = 0;
	CStringArray strFileList;
	boolean bMatched;

	byte *pbuf;
	diag_req_type*	pRequest;

	CString TargetPath;
	CString NewFileName("NewFile");
	HTREEITEM selitem = m_wndFileView.GetSelectedItem();

	CEFSExplorer2Doc* efsexplorerdoc = (CEFSExplorer2Doc*)((CMainFrame*)AfxGetMainWnd())->GetActiveDocument();
	CEFSExplorer2View* efsexplorerview = (CEFSExplorer2View*)((CMainFrame*)AfxGetMainWnd())->GetActiveView();


	m_wndFileView.GetItemImage(selitem, nImage, nSelectedImage);

	if (nImage == IMAGE_ICON_FOLDER) //Folder 인 경우..
		ParentItem = selitem;
	else
		ParentItem = m_wndFileView.GetParentItem(selitem);

	if (ParentItem == NULL)
		return;

	m_wndFileView.Expand(ParentItem, TVE_EXPAND);
	m_wndFileView.EnsureVisible(ParentItem);


	current = ParentItem;

	TargetPath.Empty();
	while (current != NULL)
	{
		CString thistext = m_wndFileView.GetItemText(current);
		TargetPath = _T("/") + thistext + TargetPath;
		current = m_wndFileView.GetParentItem(current);
	}
	TargetPath.Replace("///", "/");
	TargetPath.Replace("//", "/");


//	numItem = m_wndFileView.GetCurrentFileNames(TargetPath,&strFileList);
	if (m_wndFileView.ItemHasChildren(ParentItem))
	{
		HTREEITEM hKid = m_wndFileView.GetChildItem(ParentItem);
		m_wndFileView.GetItemImage(hKid, nImage, nSelectedImage);
		if (nImage == IMAGE_ICON_FOLDER) //File 인 경우..
			strFileList.Add(m_wndFileView.GetItemText(hKid));
		while (hKid = m_wndFileView.GetNextSiblingItem(hKid))
		{
			m_wndFileView.GetItemImage(hKid, nImage, nSelectedImage);
			if (nImage == IMAGE_ICON_FOLDER) //File 인 경우..
				strFileList.Add(m_wndFileView.GetItemText(hKid));
			//kidcount++;
		}
	}

	do {
		bMatched = FALSE;

		for (i = 0; i < strFileList.GetSize(); i++)
		{
			CString data = strFileList.GetAt(i);
			if (!NewFileName.Compare(strFileList[i]))
			{
				bMatched = TRUE;
				//strFailedList.Add(StrTemp);
				break;
			}
		}
		if (bMatched)
			NewFileName.Format("NewFile_%d", ++j);
	} while (bMatched);

	TargetPath = TargetPath + "/" + NewFileName;
	TargetPath.Replace("//", "/");


	int buf_len = FPOS(efs2_diag_put_deprecated_req_type, data) + TargetPath.GetLength() + 1;
	pbuf = new byte[buf_len];
	pRequest = (diag_req_type*)pbuf;

	pRequest->efs2_req.hdr.command_code = DIAG_SUBSYS_CMD_F;
	pRequest->efs2_req.hdr.subsys_id = DINAMIC_SELECT_FS;
	pRequest->efs2_req.hdr.subsys_cmd_code = EFS2_DIAG_PUT_DEPRECATED;
	pRequest->efs2_req.put_deprecated.flags = 0xE1FF;
	pRequest->efs2_req.put_deprecated.data_length = 0;
	StrCpy(pRequest->efs2_req.put_deprecated.data,TargetPath);
	
	pkt_len = buf_len;

	nRet = m_Port.AsyncTxRx(pRequest, &Response, pkt_len, 1000, FALSE);

	if (nRet != RX_ACK || Response.cmd_code != DIAG_SUBSYS_CMD_F)
	{
		AfxMessageBox("Make File was Failed!", MB_ICONWARNING);
	}

	else if (Response.efs2_rsp.put_deprecated.diag_errno == ENOERR)
	{
		newitem = m_wndFileView.InsertItem(NewFileName, 2/* nImage */, 2/* nSelectedImage */, ParentItem, TVI_LAST);
		efs2_diag_readdir_rsp_type* pProperty;
		pProperty = new efs2_diag_readdir_rsp_type;
		StrCpy(pProperty->entry_name, NewFileName);
		pProperty->entry_type = FS_DIAG_FTYPE_UNKNOWN;
		pProperty->mode = 0xE1FF;
		pProperty->size = 0;
		pProperty->atime = 0;
		pProperty->mtime = 0;
		pProperty->ctime = 0;
		m_wndFileView.SetItemData(newitem, (DWORD_PTR)pProperty);
		m_wndFileView.EnsureVisible(newitem);
//
		m_wndFileView.SelectItem(newitem);
		OnFileOpen();

		m_wndFileView.OldNameofNewFile= TargetPath;
		m_wndFileView.EditLabel(newitem);
	}
	else
	{
		AfxMessageBox("Make File was Failed!", MB_ICONWARNING);
	}
	delete(pbuf);
	return;


}


void CFileView::OnExpandAll()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	HTREEITEM hRoot = m_wndFileView.GetRootItem();
	HTREEITEM hItem;
	int index;
	int nImage;
	int nSelectedImage;

	//OnCollapseAll();

	m_wndFileView.m_Hitem_FindedFolderList.RemoveAll();
	m_wndFileView.m_Hitem_FindedFolderList.Add(hRoot); //m_Hitem_FindedFolderList will be filled..

	do
	{
		index = m_wndFileView.m_Hitem_FindedFolderList.GetCount() - 1;
		hItem = m_wndFileView.m_Hitem_FindedFolderList.GetAt(index);
		m_wndFileView.m_Hitem_FindedFolderList.RemoveAt(index);

		// get a handle to the first child item
		m_wndFileView.Expand(hItem, TVE_EXPAND);
		HTREEITEM hSub = m_wndFileView.GetChildItem(hItem);
		// iterate as long a new item is found
		while (hSub)
		{
			m_wndFileView.GetItemImage(hSub, nImage, nSelectedImage);
			if (nImage == IMAGE_ICON_FOLDER) //Folder 인 경우..
			{
				m_wndFileView.m_Hitem_FindedFolderList.Add(hSub); //ProhibitFolder and Bland Folder should be skipped...
			}
			hSub = m_wndFileView.GetNextSiblingItem(hSub);
		}

	} while (m_wndFileView.m_Hitem_FindedFolderList.GetCount());
	m_wndFileView.SelectItem(hRoot);
	m_wndFileView.EnsureVisible(hRoot);
}


void CFileView::OnScanDevice()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	HTREEITEM hRoot = m_wndFileView.GetRootItem();
	HTREEITEM hItem;
	int index;
	void* pData;
	CString strtemp;
	HWND hwd;
	BYTE Data = 0;
	
	//g_scan_cs.Lock();
//	gscan_mutex.Lock();
//	gscan_event.Lock();
	if (!m_Port.m_SerialComm.GetOpenFlag())
	{
		CComPortDlg dlg;
		//AfxMessageBox("Comport is not ppened yet. First Connect Comport!", MB_ICONWARNING);
		if (IDOK == dlg.DoModal())
		{
			if (!m_Port.m_SerialComm.GetOpenFlag())
				m_Port.m_SerialComm.DispError();
		}
	}

	if (!m_Port.m_SerialComm.GetOpenFlag())
	{
		gscan_event.SetEvent();
		return;
	}

	for (index = 0; index < 5; index++)
	{
		strtemp.Format("Find Result%d - %s", index + 1, strFindItem[index]);
		hwd = ::FindWindow(NULL, strtemp);
		if (hwd)
			::SendMessage(hwd, _CLOSE_FIND_WINDOW, NULL, NULL);
	}
	
/*
	FsSelectDlg dlg;
	if (IDOK != dlg.DoModal())
		return;
*/
	m_wndFileView.SelectItem(hRoot);
	m_wndFileView.DeleteChildItemsData(hRoot, FALSE); //CreateChildTree 내부에서 삭제했으므로 추가.. 한번에 지운다..FALSE
										   //	m_wndFileView.DeleteChildItemsRecursive(hRoot); //CreateChildTree 내부에서 삭제했으므로 추가..

	pData = (void*)m_wndFileView.GetItemData(hRoot);
	if(pData)
		delete pData;
	m_wndFileView.DeleteAllItems();

	FillFileView();
	hRoot = m_wndFileView.GetRootItem();
	if (hRoot == NULL)
	{
		gscan_event.SetEvent();
		return;
	}
	
	CEFSExplorer2Doc* efsexplorerdoc = (CEFSExplorer2Doc*)((CMainFrame*)AfxGetMainWnd())->GetActiveDocument();
	CEFSExplorer2View* efsexplorerview = (CEFSExplorer2View*)((CMainFrame*)AfxGetMainWnd())->GetActiveView();
	efsexplorerdoc->CStrOpenedPath.Empty();

	efsexplorerview->m_HEdit.SetData(&Data, 0);
	efsexplorerview->OnChangeTabName(" ");
	ScanningJobFinished = FALSE;
	m_wndFileView.strFailedList.RemoveAll();
	HndScannPopupDlg = NULL;
	pThreadScanningingPopup = ::AfxBeginThread(ThreadScanningPopup, this, THREAD_PRIORITY_LOWEST);
	g_PopUpDlgEvent.Lock();
	m_wndFileView.m_Hitem_FindedFolderList.RemoveAll();
	m_wndFileView.m_Hitem_FindedFolderList.Add(hRoot); //m_Hitem_FindedFolderList will be filled..
	do
	{
		index = m_wndFileView.m_Hitem_FindedFolderList.GetCount() - 1;
		hItem = m_wndFileView.m_Hitem_FindedFolderList.GetAt(index);
		m_wndFileView.m_Hitem_FindedFolderList.RemoveAt(index);
		//m_wndFileView.Expand(hItem, TVE_EXPAND);
		m_wndFileView.CreateChildTree(hItem);
		if(HndScannPopupDlg)
			::PostMessage(HndScannPopupDlg, _PROGRESS_UPDATE_, m_wndFileView.m_Hitem_FindedFolderList.GetCount(), NULL);
	} while (m_wndFileView.m_Hitem_FindedFolderList.GetCount());
	if (HndScannPopupDlg)
		::PostMessage(HndScannPopupDlg, _PROGRESS_CLOSE_, 0, NULL);

	m_wndFileView.Expand(hRoot, TVE_EXPAND);
	m_wndFileView.EnsureVisible(hRoot);

	ScanningJobFinished = TRUE;

	if (!strFailedList.IsEmpty())
	{
		CString StrOutMsg("Update Fail! \r\n");
		for (index = 0; index < strFailedList.GetSize(); index++)
		{
			strFailedList[index].Replace("//", "/");
			StrOutMsg += m_wndFileView.strFailedList[index] + "\r\n";
		}
		AfxMessageBox(StrOutMsg, MB_ICONWARNING);
	}
	//g_scan_cs.Unlock();	
	//gscan_mutex.Unlock();
	//gscan_event.SetEvent();
	
}

void CFileView::OnFindItem()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	HTREEITEM hRoot;
	HWND hwd;
	CString strtemp;
	if (!m_Port.m_SerialComm.GetOpenFlag())
	{
		CComPortDlg dlg;
		//AfxMessageBox("Comport is not ppened yet. First Connect Comport!", MB_ICONWARNING);
		dlg.DoModal();
	}
	if (!m_Port.m_SerialComm.GetOpenFlag())
		return;

	if (ScanningJobFinished == FALSE)
	{
		//AfxMessageBox("Scanning was not completed! First do scan device!", MB_ICONWARNING);
		//return;
		OnScanDevice();
	}

	for (mActiveDlgIndex = 0; mActiveDlgIndex < 5; mActiveDlgIndex++)
	{
		if (pFindResultDlg[mActiveDlgIndex] == NULL)
			break;
	}
	if (mActiveDlgIndex == 5)
	{
		AfxMessageBox("Find result dialog is opened over 5! Please close result dialog!", MB_ICONWARNING);
		return;
	}

	CFindItemDlg dlg;
	if (IDOK != dlg.DoModal())
		return;

	pFindResultDlg[mActiveDlgIndex] = new CFindResultDlg(pFindResultDlg[mActiveDlgIndex]);
	pFindResultDlg[mActiveDlgIndex]->Create(this);
	pFindResultDlg[mActiveDlgIndex]->ShowWindow(SW_SHOW);

	strtemp.Format("Find Result%d - %s", mActiveDlgIndex+1, strFindItem[mActiveDlgIndex]);

	hwd = ::FindWindow(NULL, strtemp);
	if (hwd)
		::SendMessage(hwd, _FIND_JOB_STARTED, NULL, NULL);
	
	//OnExpandAll();
	hRoot = m_wndFileView.GetRootItem();
	if (hRoot != NULL)
	{
		if (!bMatchCase)
			strFindItem[mActiveDlgIndex] = strFindItem[mActiveDlgIndex].MakeLower();
		FindItem(strFindItem[mActiveDlgIndex], m_wndFileView, hRoot);
	}

	hwd = ::FindWindow(NULL, strtemp);
	if(hwd)
		::SendMessage(hwd, _FIND_JOB_FINISHED , NULL, NULL); 
}

HTREEITEM CFileView::FindItem(const CString& name, CTreeCtrl& tree, HTREEITEM hRoot)
{
	int nImage;
	int nSelectedImage;
	// check whether the current item is the searched one
	if (pFindResultDlg[mActiveDlgIndex] == NULL)
		return NULL;

	CString text = tree.GetItemText(hRoot);
	if (!bMatchCase)
		text = text.MakeLower();

	if (StrStr(text, name))
	{
		//m_wndFileView.SelectItem(hRoot);
		m_wndFileView.EnsureVisible(hRoot);
		m_wndFileView.GetItemImage(hRoot, nImage, nSelectedImage);
		if (!bIncludeFolder)
		{
			if(nImage != IMAGE_ICON_FOLDER && nImage != IMAGE_ICON_PROHIBITED_DIR) // Folder or Prohibited Folder
				pFindResultDlg[mActiveDlgIndex]->InsertItemWithHITEM(hRoot); // 찾으면 List 에 추가한다..
		}
		else if(!bIncludeFile)
		{
			if (nImage == IMAGE_ICON_FOLDER || nImage == IMAGE_ICON_PROHIBITED_DIR) // Folder or Prohibited Folder
				pFindResultDlg[mActiveDlgIndex]->InsertItemWithHITEM(hRoot); // 찾으면 List 에 추가한다..
		}
		else
			pFindResultDlg[mActiveDlgIndex]->InsertItemWithHITEM(hRoot); // 찾으면 List 에 추가한다..

	//	m_wndFileView.Expand(hRoot, TVE_EXPAND);
	//	return hRoot;  //하나만 보여주는 것이 아니라 모드 찾아서 리스트로 보여주므로.. return 을 막음..
	}
	
	// get a handle to the first child item
	HTREEITEM hSub = tree.GetChildItem(hRoot);
	// iterate as long a new item is found
	while (hSub)
	{
		// check the children of the current item
		HTREEITEM hFound = FindItem(name, tree, hSub);
		//if (hFound)
		//	return hFound; 

		// get the next sibling of the current item
		hSub = tree.GetNextSiblingItem(hSub);
	} 

	// return NULL if nothing was found
	return NULL;
}




BOOL CFileView::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	// 키보드 메시지를 WM_COMMAND 메시지로 변경하여 액셀러레이터가 동작할 수 있도록 한다.
	// 예를 들어, 위의 그림과 같이 액셀러레이터에 Ctrl+A 가 입력되었을 때 Ctrl+A 는 액셀러레이터이기
	// 이전에 키보드로부터 입력을 먼저 받았기 때문에 WM_KEYDOWN 메시지가 발생할 것이다.
	// 그러면 WndProc 의 WM_KEYDOWN 메시지 처리루틴에서 먼저 이 키값을 처리해 버릴 것이다.
	// TranslateAccelerator 함수는 pMsg 의 키보드 입력값을 읽어 이 키값이 hAccTable 에 있는지 
	// 먼저 살펴보고 테이블에 있을 경우 그 키에 해당하는 WM_COMMAND 메시지를 hWnd 윈도우로
	// 전달하고 TRUE 를 반환하다.
	if (::TranslateAccelerator(this->m_hWnd, m_accelerators_key, pMsg)) return TRUE;
	return CDockablePane::PreTranslateMessage(pMsg);
}


