// FindResultDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "EFSExplorer2.h"
#include "FindResultDlg.h"
#include "afxdialogex.h"
#include "MainFrm.h"
#include "..\Communication\Diagpkt.h"

// CFindResultDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CFindResultDlg, CDialogEx)

CFindResultDlg::CFindResultDlg(CFindResultDlg*& pOwnObjPtr)
	: CDialogEx(IDD_DIALOG_FIND_RESULT, NULL), m_pOwnObjPtr(pOwnObjPtr)

{
	m_nSortColumn = -1;
	m_bResultDirect = TRUE;
}

CFindResultDlg::~CFindResultDlg()
{
}

BOOL CFindResultDlg::Create(CWnd* pParentWnd)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	return CDialogEx::Create(IDD_DIALOG_FIND_RESULT, pParentWnd);
}


void CFindResultDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_FIND_RESULT, mListFindResult);
}


BEGIN_MESSAGE_MAP(CFindResultDlg, CDialogEx)
ON_MESSAGE(_FIND_JOB_STARTED, &CFindResultDlg::OnFindJobStarted)  // 사용자정의 메시지핸들러 수동 입력
ON_MESSAGE(_FIND_JOB_FINISHED, &CFindResultDlg::OnFindJobFinished)  // 사용자정의 메시지핸들러 수동 입력
ON_MESSAGE(_CLOSE_FIND_WINDOW, &CFindResultDlg::OnCloseFindWindow)  // 사용자정의 메시지핸들러 수동 입력
//ON_WM_DESTROY()
ON_WM_CLOSE()
//ON_WM_PAINT()
//ON_LBN_SELCHANGE(IDC_LIST_FIND_RESULT, &CFindResultDlg::OnLbnSelchangeList1)
//ON_LBN_DBLCLK(IDC_LIST_FIND_RESULT, &CFindResultDlg::OnLbnDblclkList1)
ON_NOTIFY(NM_CLICK, IDC_LIST_FIND_RESULT, &CFindResultDlg::OnClickListFindResult)
ON_NOTIFY(NM_DBLCLK, IDC_LIST_FIND_RESULT, &CFindResultDlg::OnDblclkListFindResult)
ON_NOTIFY(LVN_COLUMNCLICK, IDC_LIST_FIND_RESULT, &CFindResultDlg::OnColumnclickListFindResult)
END_MESSAGE_MAP()


// CFindResultDlg 메시지 처리기입니다.


BOOL CFindResultDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	CString strtemp;
	CFileView* pFileView = &(((CMainFrame*)AfxGetMainWnd())->m_wndFileView);
	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	mListFindResult.SetExtendedStyle(LVS_EX_SUBITEMIMAGES);

	//m_FileViewImages.Create(IDB_FILE_VIEW, 16, 0, RGB(255, 0, 255));
	//m_wndFileView.SetImageList(&m_FileViewImages, TVSIL_NORMAL);

	bmp.LoadBitmap(IDB_FILE_VIEW_24);
	bmp.GetBitmap(&bmpObj);
	ImgList.Create(16, bmpObj.bmHeight, ILC_COLOR24| ILC_MASK, 4, 16); //이미지 아이콘의 크기를 결정하는듯
	ImgList.Add(&bmp, RGB(255, 0, 255));  
	mListFindResult.SetImageList(&ImgList, LVSIL_SMALL);
	mListFindResult.SetExtendedStyle(LVS_EX_GRIDLINES | LVS_EX_FULLROWSELECT);

	mListFindResult.InsertColumn(0, _T("Path"), LVCFMT_LEFT, 500, -1);
	mListFindResult.InsertColumn(1, _T("Size"), LVCFMT_LEFT, 56, -1);
	mListFindResult.InsertColumn(2, _T("Type"), LVCFMT_LEFT, 36, -1);
	/*
	mListFindResult.InsertItem(0, "D", 0);
	mListFindResult.SetItemText(0, 1, "path");
	mListFindResult.SetItemText(0, 2, "size");

	mListFindResult.InsertItem(1, "F", 2);
	mListFindResult.SetItemText(1, 1, "path");
	mListFindResult.SetItemText(1, 2, "size");
*/


//	mListFindResult.SetColumnWidth(0, LVSCW_AUTOSIZE_USEHEADER);
	
	strtemp.Format("Find Result%d - %s", pFileView->mActiveDlgIndex+1, pFileView->strFindItem[pFileView->mActiveDlgIndex]);

	this->SetWindowTextA(strtemp);

	return TRUE;  // return TRUE unless you set the focus to a control
				  // 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

LRESULT CFindResultDlg::OnFindJobStarted(WPARAM wParam, LPARAM lParam)
{
	CString msg;
	msg.Format("받은 데이터 : %d, %d", wParam, lParam); // 1과 2를 전달 받음


	return 0L;

	//==================
}
LRESULT CFindResultDlg::OnFindJobFinished(WPARAM wParam, LPARAM lParam)
{
	CString msg;
	msg.Format("받은 데이터 : %d, %d", wParam, lParam); // 1과 2를 전달 받음

	return 0L;

}

LRESULT CFindResultDlg::OnCloseFindWindow(WPARAM wParam, LPARAM lParam)
{
	OnClose();
	return 0L;
}


void CFindResultDlg::PostNcDestroy()
{
		// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	CFileView* pFileView = &(((CMainFrame*)AfxGetMainWnd())->m_wndFileView);
	m_pOwnObjPtr = NULL;
	delete this; // 이것을 해야 함. PostNcDestroy 함수는 다이얼로그가 종료되면서
				 //  최종적으로 날리는 메시지여서 여기에서 this를 지워야 합니다.
	
	CDialogEx::PostNcDestroy();

}



void CFindResultDlg::OnOK()
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	OnClose();
}


void CFindResultDlg::InsertItemWithHITEM(HTREEITEM hItem)
{
	int index;
	HTREEITEM current;
	int nImage;
	int nSelectedImage;
	CString fullpath;
	CFileView* pFileView = &(((CMainFrame*)AfxGetMainWnd())->m_wndFileView);
	efs2_diag_readdir_rsp_type* pProperty;
	CString StrSize;
	HTREEITEM* pHItem;

	pProperty = (efs2_diag_readdir_rsp_type*)pFileView->m_wndFileView.GetItemData(hItem);

	current = hItem;
	while (current != NULL)
	{
		CString thistext = pFileView->m_wndFileView.GetItemText(current);
		fullpath = _T("/") + thistext + fullpath;
		current = pFileView->m_wndFileView.GetParentItem(current);
	}
	fullpath.Replace("///", "/");
	fullpath.Replace("//", "/");

	pFileView->m_wndFileView.GetItemImage(hItem, nImage, nSelectedImage);
	
	index = mListFindResult.GetItemCount();
	mListFindResult.InsertItem(index, fullpath, nImage);
	if(pProperty !=NULL)
		StrSize.Format("%d", pProperty->size);
	else
	{
		if(nImage == IMAGE_ICON_FOLDER)
			StrSize.Format("%d", 0);
		else
			StrSize.Format("%d", 2);
	}

	mListFindResult.SetItemText(index, 1, StrSize);

	switch (nImage)
	{
	case 0:
		mListFindResult.SetItemText(index, 2, "D");
		break;
	case 1:
		mListFindResult.SetItemText(index, 2, "F");
		break;
	case 2:
		mListFindResult.SetItemText(index, 2, "F");
		break;
	case 3:
		mListFindResult.SetItemText(index, 2, "D");
		break;
	default:
		mListFindResult.SetItemText(index, 2, "F");
		break;
	}
	pHItem = new HTREEITEM;
	*pHItem = hItem;
	mListFindResult.SetItemData(index, (DWORD_PTR)pHItem);

	//mListFindResult.SetCheck(index);
	mListFindResult.EnsureVisible(index, TRUE);
	mListFindResult.UpdateWindow();
	return;
}




void CFindResultDlg::OnClose()
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	void* ptr;
	int index;
	for (index = 0; index < mListFindResult.GetItemCount(); index++)
	{
		ptr = (void*)mListFindResult.GetItemData(index);
		delete ptr;
	}
	DestroyWindow();
	//CDialogEx::OnClose();
}


#if 0
void CFindResultDlg::OnLbnSelchangeList1()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	HTREEITEM* pHItem;
	CListCtrl* pListCtrl;
	int index;
	pListCtrl = (CListCtrl*)GetDlgItem(IDC_LIST_FIND_RESULT);
	
	POSITION pos = pListCtrl->GetFirstSelectedItemPosition();
	if (pos != NULL)
	{
		while (pos)
		{
			int nItem = pListCtrl->GetNextSelectedItem(pos);
			index = nItem;
		}
	}
	if (index >= 0 && index < pListCtrl->GetItemCount()) // 표시된 아이템들중에 클릭시 아래 코드 실행 
	{

		int data = pListCtrl->GetItemData(index);
		CFileView* pFileView = &(((CMainFrame*)AfxGetMainWnd())->m_wndFileView);
		pHItem = (HTREEITEM*)pListCtrl->GetItemData(index);
		pFileView->m_wndFileView.EnsureVisible(*pHItem);
		pFileView->m_wndFileView.SelectItem(*pHItem);
		//	pFileView->m_wndFileView.OpenFile();
	}
}


void CFindResultDlg::OnLbnDblclkList1()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CListCtrl* pListCtrl;
	int index;
	pListCtrl = (CListCtrl*)GetDlgItem(IDC_LIST_FIND_RESULT);
	HTREEITEM* pHItem;

	POSITION pos = pListCtrl->GetFirstSelectedItemPosition();
	if (pos != NULL)
	{
		while (pos)
		{
			int nItem = pListCtrl->GetNextSelectedItem(pos);
			index = nItem;
		}
	}

	if (index >= 0 && index < pListCtrl->GetItemCount()) // 표시된 아이템들중에 클릭시 아래 코드 실행 
	{

		int data = pListCtrl->GetItemData(index);
		CFileView* pFileView = &(((CMainFrame*)AfxGetMainWnd())->m_wndFileView);
		pHItem = (HTREEITEM*)pListCtrl->GetItemData(index);
		pFileView->m_wndFileView.EnsureVisible(*pHItem);
		pFileView->m_wndFileView.SelectItem(*pHItem);
		pFileView->m_wndFileView.OpenFile();
	}
}
#endif

void CFindResultDlg::OnClickListFindResult(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int index = pNMItemActivate->iItem;
	HTREEITEM* pHItem;
	if (index >= 0 && index < mListFindResult.GetItemCount()) // 표시된 아이템들중에 클릭시 아래 코드 실행 
	{
		CFileView* pFileView = &(((CMainFrame*)AfxGetMainWnd())->m_wndFileView);
		pHItem = (HTREEITEM*)mListFindResult.GetItemData(index);
		pFileView->m_wndFileView.EnsureVisible(*pHItem);
		pFileView->m_wndFileView.SelectItem(*pHItem);
		//	pFileView->m_wndFileView.OpenFile();
	}
	*pResult = 0;
}


void CFindResultDlg::OnDblclkListFindResult(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int index = pNMItemActivate->iItem;
	HTREEITEM* pHItem;
	if (index >= 0 && index < mListFindResult.GetItemCount()) // 표시된 아이템들중에 클릭시 아래 코드 실행 
	{
		CFileView* pFileView = &(((CMainFrame*)AfxGetMainWnd())->m_wndFileView);
		pHItem = (HTREEITEM*)mListFindResult.GetItemData(index);
		pFileView->m_wndFileView.EnsureVisible(*pHItem);
		pFileView->m_wndFileView.SelectItem(*pHItem);

		CString Typestr = mListFindResult.GetItemText(index, 2);
		if(Typestr =="F")
			pFileView->m_wndFileView.OpenFile();
	}
	*pResult = 0;
}

static int CALLBACK CompareFunc(LPARAM lParam1, LPARAM lParam2, LPARAM lParam)
{
	CString* pStr1 = (CString*)lParam1; // ItemData을 문자열로 형 변환
	CString* pStr2 = (CString*)lParam2;
	BOOL bSortAscending = (BOOL)lParam; // 정렬 방식



	int result = strcmp(*pStr1, *pStr2); // strcmp 로 비교해서

	if (bSortAscending == TRUE) // 오름 차순이면 그냥 리턴
		return result;
	else // 아니면 반대로 리턴
		return -result;

	return 0;
}

int CALLBACK CFindResultDlg::CompareFunc(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort)
{
	CListCtrl *pList = ((SORTPARAM*)lParamSort)->pList;
	int iSortColumn = ((SORTPARAM*)lParamSort)->iSortColumn;
	bool bSortDirect = ((SORTPARAM*)lParamSort)->bSortDirect;

	LVFINDINFO info1, info2;
	info1.flags = LVFI_PARAM;
	info1.lParam = lParam1;
	info2.flags = LVFI_PARAM;
	info2.lParam = lParam2;
	int irow1 = pList->FindItem(&info1, -1);
	int irow2 = pList->FindItem(&info2, -1);

	CString strItem1 = pList->GetItemText(irow1, iSortColumn);
	CString strItem2 = pList->GetItemText(irow2, iSortColumn);

	if (iSortColumn == 1)
		return bSortDirect ? (_ttoi(strItem1) - _ttoi(strItem2)) : (_ttoi(strItem2) - _ttoi(strItem1));
	else
		return bSortDirect ? strcmp(strItem1, strItem2) : -strcmp(strItem1, strItem2);
}


void CFindResultDlg::OnColumnclickListFindResult(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int iColumn = pNMLV->iSubItem;

	if (iColumn == m_nSortColumn) { // m_nSortColumn 은 멤버 변수로 전에 정렬했던 Column 번호이다.
		m_bResultDirect = !m_bResultDirect; // 만약 이 Columns을 오름차순으로 정렬한거면, 내림차순으로 정렬한다.
	}
	else { // 전과 다른 Column이면 오름차순 정렬
		m_bResultDirect = TRUE;
	}
	m_nSortColumn = iColumn; // 정렬한 Column을 멤버변수로 저장.

	SORTPARAM sParam;
	sParam.pList = &mListFindResult;
	sParam.iSortColumn = iColumn;
	sParam.bSortDirect = m_bResultDirect;

	mListFindResult.SortItems(CompareFunc, (LPARAM)&sParam);
	*pResult = 0;
}


BOOL CFindResultDlg::PreTranslateMessage(MSG* pMsg)
{
	// TODO: Add your specialized code here and/or call the base class
	if (pMsg->message == WM_KEYDOWN && pMsg->wParam == VK_RETURN)
	{
		// Enter 키가 눌렸을 때 수행할 작업을 여기에 작성합니다.
		int index = mListFindResult.GetNextItem(-1, LVNI_SELECTED);
		HTREEITEM* pHItem;
		if (index >= 0 && index < mListFindResult.GetItemCount()) // 표시된 아이템들중에 클릭시 아래 코드 실행 
		{
			CFileView* pFileView = &(((CMainFrame*)AfxGetMainWnd())->m_wndFileView);
			pHItem = (HTREEITEM*)mListFindResult.GetItemData(index);
			pFileView->m_wndFileView.EnsureVisible(*pHItem);
			pFileView->m_wndFileView.SelectItem(*pHItem);

			CString Typestr = mListFindResult.GetItemText(index, 2);
			if (Typestr == "F")
				pFileView->m_wndFileView.OpenFile();
		}

		// TRUE를 반환하여 기본 Enter 키 처리를 방지합니다.
		return TRUE;
	}
	return CDialogEx::PreTranslateMessage(pMsg);
}
