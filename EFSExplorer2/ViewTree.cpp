
#include "stdafx.h"
#include "ViewTree.h"

#include "resource.h"

#include"MainFrm.h"
#include"EFSExplorer2Doc.h"
#include"EFSExplorer2View.h"

#include "..\Communication\EnumSerial.h"
#include "..\Communication\Port.h"
#include "..\Communication\Diagpkt.h"
#include "..\Communication\Fs_fcntl.h"

#include "SysUtil.h"
#include "ComPortDlg.h"

#include "OpenningPopup.h"

#define  DINAMIC_SELECT_FS ((CMainFrame*)AfxGetMainWnd())->bFS_efs_modem ? DIAG_SUBSYS_FS_MODEM : DIAG_SUBSYS_FS_ALTERNATE

extern CPort	m_Port;
extern diag_req_type	Request;
extern diag_rsp_type	Response;


#define req_pkt Resquest

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CViewTree


UINT ThreadOpenningPopup(LPVOID pParam)
{
	CWnd* pWind = (CWnd*)pParam;
	COpenningPopup dlg(pWind);
	dlg.DoModal();
	return 0;
}


CViewTree::CViewTree() : m_bUseDnDHelper(false), m_piDropHelper(NULL)
{
	if (SUCCEEDED(CoCreateInstance(CLSID_DragDropHelper, NULL,
		CLSCTX_INPROC_SERVER,
		IID_IDropTargetHelper,
		(void**)&m_piDropHelper)))
	{
		m_bUseDnDHelper = true;
	}

	m_pTreeDragImage = NULL; // 드래그시 생성된 이미지 사용
	m_hDragItem = NULL;           // 드래그시 처음 선택된 아이템 핸들 기억용


	tinyxml2::XMLDocument m_xmlDocument;
	tinyxml2::XMLNode *m_pNode;
	tinyxml2::XMLError m_error;
	tinyxml2::XMLElement* m_pElement;
	CString CStrTemp;

	ProhibitFolder.RemoveAll();
	m_error = m_xmlDocument.LoadFile("ProhibitFolder.xml");
	if (m_error == tinyxml2::XML_ERROR_FILE_NOT_FOUND)
	{
		AfxMessageBox("ProhibitFolder.xml could not be found!");
		return;
	}
	else if (m_error != tinyxml2::XML_SUCCESS)
	{
		AfxMessageBox("ProhibitFolder.xml could not be parsed!");
		return;
	}
	m_pNode = m_xmlDocument.FirstChild();
	if (m_pNode == NULL)
		return;
	m_pElement = m_pNode->FirstChildElement("Prohibit");

	while (m_pElement != NULL) {
		CStrTemp.Empty();
		CStrTemp = m_pElement->Attribute("name");
		if(!CStrTemp.IsEmpty())
			ProhibitFolder.Add(CStrTemp);
		m_pElement = m_pElement->NextSiblingElement();
	}
	bItemRenameStatus = FALSE;
}

CViewTree::~CViewTree()
{

}

BEGIN_MESSAGE_MAP(CViewTree, CTreeCtrl)
	ON_NOTIFY_REFLECT(TVN_ITEMEXPANDING, &CViewTree::OnTvnItemexpanding)
	ON_NOTIFY_REFLECT(NM_DBLCLK, &CViewTree::OnNMDblclk)
	ON_NOTIFY_REFLECT(TVN_SELCHANGED, &CViewTree::OnTvnSelchanged)
	ON_WM_DESTROY()
	ON_WM_KEYUP()
	ON_NOTIFY_REFLECT(TVN_BEGINLABELEDIT, &CViewTree::OnTvnBeginlabeledit)
	ON_NOTIFY_REFLECT(TVN_ENDLABELEDIT, &CViewTree::OnTvnEndlabeledit)
	ON_NOTIFY_REFLECT(TVN_BEGINDRAG, &CViewTree::OnTvnBegindrag)
	ON_WM_CREATE()
//	ON_NOTIFY_REFLECT(TVN_BEGINRDRAG, &CViewTree::OnTvnBeginrdrag)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CViewTree 메시지 처리기

BOOL CViewTree::OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult)
{
	BOOL bRes = CTreeCtrl::OnNotify(wParam, lParam, pResult);

	NMHDR* pNMHDR = (NMHDR*)lParam;
	ASSERT(pNMHDR != NULL);

	if (pNMHDR && pNMHDR->code == TTN_SHOW && GetToolTips() != NULL)
	{
		GetToolTips()->SetWindowPos(&wndTop, -1, -1, -1, -1, SWP_NOMOVE | SWP_NOACTIVATE | SWP_NOSIZE);
	}

	if (pNMHDR && pNMHDR->code == TVN_ENDLABELEDIT)
	{


	}
	return bRes;
}


void CViewTree::OnTvnItemexpanding(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMTREEVIEW pNMTreeView = reinterpret_cast<LPNMTREEVIEW>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if (!m_Port.m_SerialComm.GetOpenFlag())
	{
	//	CComPortDlg dlg;
		//m_Port.m_SerialComm.DispError();

	//	dlg.DoModal();
	}

	if (!m_Port.m_SerialComm.GetOpenFlag())
	{
		*pResult = 0;
		return;
	}

	*pResult = 0;
	return;

/*
	if (pNMTreeView->action == TVE_EXPAND) {// 확장할 때만...
		HTREEITEM hItem = pNMTreeView->itemNew.hItem;
		int nSelectedImage;
		int nImage;
		int index;

		GetItemImage(hItem, nImage, nSelectedImage);

		if (nImage == IMAGE_ICON_FOLDER) //Folder 인 경우..
		{
			CreateChildTree(hItem);
		}

		*pResult = 0;
		return;
	}
	*/
}
void CViewTree::CreateChildTree(HTREEITEM hItem)
{
	int i, j;
	bool bMatched = FALSE;

	CString	strFullName;
	CString fullpath;
	CString StrTemp;

	strFolderList.RemoveAll();
	strFileList.RemoveAll();
	strLinkList.RemoveAll();
	FolderPropertyDB.RemoveAll();
	FilePropertyDB.RemoveAll();

	HTREEITEM current = hItem;

	while (current != NULL)
	{
		CString thistext = this->GetItemText(current);
		fullpath = _T("/") + thistext + fullpath;
		current = this->GetParentItem(current);
	}
	fullpath.Replace("///", "/");
	fullpath.Replace("//", "/");


	//GetFullPathName(hItem);

	//DeleteChildItems(hItem);

	for (j = 0; j < ProhibitFolder.GetSize(); j++)
	{
		if (!ProhibitFolder.GetAt(j).Compare(fullpath))
		{
			return;
		}
	}

	int numItem= GetCurrentItemsWithProperty(fullpath, strFolderList, strFileList, strLinkList, FolderPropertyDB, FilePropertyDB);

	if (numItem == -1)
	{	
		CString strPath;
		strPath = fullpath + "/";
		strPath.Replace("//", "/");
		strFailedList.Add(strPath);
		return;
	}

	for (i = 0; i < strFolderList.GetSize(); i++) {
		bMatched = FALSE;
		for (j = 0; j < ProhibitFolder.GetSize(); j++)
		{
			StrTemp = fullpath + "/" + strFolderList.GetAt(i);
			StrTemp.Replace("//", "/");
			if (!ProhibitFolder.GetAt(j).Compare(StrTemp))
			{
				bMatched = TRUE;
				break;
			}
		}
		if (bMatched)
		{
			hTreeItem = InsertItem(strFolderList.GetAt(i), 3/* nImage */, 3/* nSelectedImage */, hItem, TVI_LAST);
			SetItemData(hTreeItem, FolderPropertyDB.GetAt(i));
		}
		else
		{
			hTreeItem = InsertItem(strFolderList.GetAt(i), 0/* nImage */, 0/* nSelectedImage */, hItem, TVI_LAST);
			SetItemData(hTreeItem, FolderPropertyDB.GetAt(i));
			m_Hitem_FindedFolderList.Add(hTreeItem); //ProhibitFolder and Empty Folder should be skipped...
		}
	}

	for (i = 0; i < strFileList.GetSize(); i++) {
		//	hChild = InsertFolder(strFileList.GetAt(i), hItem, imageIndex);
		efs2_diag_readdir_rsp_type *pReadDirProperty;
		pReadDirProperty = (efs2_diag_readdir_rsp_type*)FilePropertyDB.GetAt(i);
		if (pReadDirProperty->entry_type == 2) // Link
			hTreeItem = InsertItem(strFileList.GetAt(i), 1/* nImage */, 1/* nSelectedImage */, hItem, TVI_LAST);
		else
			hTreeItem = InsertItem(strFileList.GetAt(i), 2/* nImage */, 2/* nSelectedImage */, hItem, TVI_LAST);
		SetItemData(hTreeItem, FilePropertyDB.GetAt(i));
	}

	if (!fullpath.Compare("/"))
	{
		efs2_diag_readdir_rsp_type* pProperty;
		pProperty = (efs2_diag_readdir_rsp_type*)GetItemData(GetRootItem());
		pProperty->size = numItem + 2; // . .. 갯수 추가 필요..
	}	
}



void CViewTree::TreeCtrlRefresh(CString CurPath)
{




}

int CViewTree::GetCurrentItemsWithProperty(CString CurPath, CStringArray &ArraySubDir, CStringArray &ArraySubFile, CStringArray &pArraySubLink, CArray <int, int&> &FolderPropertyDB, CArray<int, int&> &FilePropertyDB)
{
	int nRet = 0;
	CString Cresult, Ctemp;
	uint32 seq_num = 0;
	CString CStrResult;
	uint32 dirp;
	efs2_diag_readdir_rsp_type* pProperty;

#if 1								
	dirp = OpenDirHandle(CurPath);
	if (dirp == -1)
		return -1;
	seq_num = 1;

	do {
		Request.efs2_req.hdr.command_code = DIAG_SUBSYS_CMD_F;
		Request.efs2_req.hdr.subsys_id = DINAMIC_SELECT_FS;
		Request.efs2_req.hdr.subsys_cmd_code = EFS2_DIAG_READDIR;
		Request.efs2_req.readdir.dirp = dirp;
		Request.efs2_req.readdir.seqno = seq_num;


		int pkt_len = sizeof(efs2_diag_readdir_req_type);
		memset(&Response, 0x00, sizeof(diag_rsp_type));

		nRet = m_Port.AsyncTxRx(&Request, &Response, pkt_len, 1000, TRUE);

		if (nRet != RX_ACK || Response.cmd_code != DIAG_SUBSYS_CMD_F)
		{
			//AfxMessageBox("Receive Packet Fail");
			return -1;
		}
		if (Response.efs2_rsp.readdir.diag_errno == ENOERR && Response.efs2_rsp.readdir.entry_name[0] != NULL)
		{
			if (Response.efs2_rsp.readdir.entry_type == FS_DIAG_FTYPE_DIR)
			{
				ArraySubDir.Add(Response.efs2_rsp.readdir.entry_name);
				pProperty = new efs2_diag_readdir_rsp_type;
				if (pProperty)
				{
					*pProperty = Response.efs2_rsp.readdir;
					FolderPropertyDB.Add((int&)pProperty);
				}
				//efs2_diag_readdir_rsp_type
				//				pFolderPropertyDB[0] = Response.efs2_rsp.readdir;

			}
			//		else if(Response.efs2_rsp.readdir.entry_type == FS_DIAG_FTYPE_REG)
			//			pArraySubFile->Add(Response.efs2_rsp.readdir.entry_name);
			else// if (Response.efs2_rsp.readdir.entry_type == FS_DIAG_FTYPE_LINK)
			{
				ArraySubFile.Add(Response.efs2_rsp.readdir.entry_name);
				pProperty = new efs2_diag_readdir_rsp_type;
				if (pProperty)
				{
					*pProperty = Response.efs2_rsp.readdir;
					FilePropertyDB.Add((int&)pProperty);
				}
			}
			seq_num++;
		}
	} while (Response.efs2_rsp.readdir.entry_name[0] != NULL);


	CloseDirHandle(dirp);
	return seq_num - 1;
#endif
	}



int CViewTree::GetCurrentItemsName(CString CurPath, CStringArray *pArraySubDir, CStringArray *pArraySubFile, CStringArray *pArraySubLink)
{
	int nRet = 0;
	CString Cresult, Ctemp;
	uint32 seq_num = 0;
	CString CStrResult;
	uint32 dirp;

#if 1								
	dirp = OpenDirHandle(CurPath);
	if (dirp == -1)
		return -1;
	seq_num = 1;
	
	do {
		Request.efs2_req.hdr.command_code = DIAG_SUBSYS_CMD_F;
		Request.efs2_req.hdr.subsys_id = DINAMIC_SELECT_FS;
		Request.efs2_req.hdr.subsys_cmd_code = EFS2_DIAG_READDIR;
		Request.efs2_req.readdir.dirp = dirp;
		Request.efs2_req.readdir.seqno = seq_num;


		int pkt_len = sizeof(efs2_diag_readdir_req_type);
		memset(&Response, 0x00, sizeof(diag_rsp_type));

		nRet = m_Port.AsyncTxRx(&Request, &Response, pkt_len, 1000, FALSE);

		if (nRet != RX_ACK || Response.cmd_code != DIAG_SUBSYS_CMD_F)
		{
			//AfxMessageBox("Receive Packet Fail");
			return -1;
		}
		if (Response.efs2_rsp.readdir.diag_errno == ENOERR && Response.efs2_rsp.readdir.entry_name[0] != NULL)
		{
			if (Response.efs2_rsp.readdir.entry_type == FS_DIAG_FTYPE_DIR)
			{
				pArraySubDir->Add(Response.efs2_rsp.readdir.entry_name);
			}
	//		else if(Response.efs2_rsp.readdir.entry_type == FS_DIAG_FTYPE_REG)
	//			pArraySubFile->Add(Response.efs2_rsp.readdir.entry_name);
			else// if (Response.efs2_rsp.readdir.entry_type == FS_DIAG_FTYPE_LINK)
			{
				pArraySubFile->Add(Response.efs2_rsp.readdir.entry_name);
			}	

			seq_num++;
		}
	} while (Response.efs2_rsp.readdir.entry_name[0] != NULL);
	

	CloseDirHandle(dirp);
	return seq_num -1;
#endif



#if 0
	do {
		Request.fs_op.header.cmd_code = DIAG_FS_OP_F;
		Request.fs_op.header.op = FS_DIAG_ITER_DIRS;
		StrCpy(Request.fs_op.iter.filename.file, CurPath);
		Request.fs_op.iter.filename.len = strlen(Request.fs_op.iter.filename.file) + 1;
		Request.fs_op.iter.seq_num = seq_num;
		int pkt_len = (Request.fs_op.iter.filename.len + sizeof(fs_diag_iter_req_type) - sizeof(Request.fs_op.iter.filename.file));

		memset(&Response, 0x00, sizeof(diag_rsp_type));

		nRet = m_Port.AsyncTxRx(&Request, &Response, pkt_len, 1000, FALSE);


		if (nRet != RX_ACK || Response.cmd_code != DIAG_FS_OP_F)
		{
			AfxMessageBox("Receive Packet Fail");
			return 0;
		}

		if (Response.fs_op.header.status == EFS1_OKAY_S)
		{
			Response.fs_op.iter.filename.file[Response.fs_op.iter.filename.len] = NULL;

			CString CStrResult(Response.fs_op.iter.filename.file);
			int start = CStrResult.ReverseFind('/');
			CStrResult = CStrResult.Mid(start+1);
			pArraySubDir->Add(CStrResult);
			seq_num++;
		}
	} while (Response.fs_op.header.status == EFS1_OKAY_S);
	if (Response.fs_op.header.status != EFS1_ENUM_DONE_S)
		seq_num = -1;
	return seq_num;
#endif
}


int CViewTree::GetCurrentItemsName(CString CurPath, CStringArray *pArraySubDir, CStringArray *pArraySubFile, CStringArray *pArraySubLink, CString ParentPath)
{
	int nRet = 0;
	CString Cresult, Ctemp;
	uint32 seq_num = 0;
	CString CStrResult;
	uint32 dirp;
#if 1
	dirp = OpenDirHandle(CurPath);
	if (dirp == -1)
		return -1;
	seq_num = 1;

	do {
		Request.efs2_req.hdr.command_code = DIAG_SUBSYS_CMD_F;
		Request.efs2_req.hdr.subsys_id = DINAMIC_SELECT_FS;
		Request.efs2_req.hdr.subsys_cmd_code = EFS2_DIAG_READDIR;
		Request.efs2_req.readdir.dirp = dirp;
		Request.efs2_req.readdir.seqno = seq_num;


		int pkt_len = sizeof(efs2_diag_readdir_req_type);
		memset(&Response, 0x00, sizeof(diag_rsp_type));

		nRet = m_Port.AsyncTxRx(&Request, &Response, pkt_len, 1000, TRUE);

		if (nRet != RX_ACK || Response.cmd_code != DIAG_SUBSYS_CMD_F)
		{
		//	AfxMessageBox("Receive Packet Fail");
			return -1;
		}
		if (Response.efs2_rsp.readdir.diag_errno == ENOERR && Response.efs2_rsp.readdir.entry_name[0] != NULL)
		{
			char temp_name[FS_PATH_MAX];
			strcpy_s(temp_name, FS_PATH_MAX, Response.efs2_rsp.readdir.entry_name);
			int j = 0;
			memset(Response.efs2_rsp.readdir.entry_name, 0x00, FS_PATH_MAX);
			for (int i = 0; i < (int)strlen(temp_name); i++)
			{
				unsigned char c = (unsigned char)temp_name[i];
				if (c < 0x20)
					continue;
				Response.efs2_rsp.readdir.entry_name[j++] = c;
			}

			if (Response.efs2_rsp.readdir.entry_type == FS_DIAG_FTYPE_DIR)
				pArraySubDir->Add(ParentPath + "/" + Response.efs2_rsp.readdir.entry_name);
			else
				pArraySubFile->Add(ParentPath + "/" + Response.efs2_rsp.readdir.entry_name);

			// Dir 아니면 모두 file list에 넣는다..
			//else if (Response.efs2_rsp.readdir.entry_type == FS_DIAG_FTYPE_REG)
			//	pArraySubFile->Add(ParentPath + "/" + Response.efs2_rsp.readdir.entry_name);
			//else if (Response.efs2_rsp.readdir.entry_type == FS_DIAG_FTYPE_LINK)
			//	pArraySubLink->Add(ParentPath + "/" + Response.efs2_rsp.readdir.entry_name);

			seq_num++;
		}
	} while (Response.efs2_rsp.readdir.entry_name[0] != NULL);

	CloseDirHandle(dirp);
	return seq_num - 1;

#endif



#if 0
	do {
		Request.fs_op.header.cmd_code = DIAG_FS_OP_F;
		Request.fs_op.header.op = FS_DIAG_ITER_DIRS;
		StrCpy(Request.fs_op.iter.filename.file, CurPath);
		Request.fs_op.iter.filename.len = strlen(Request.fs_op.iter.filename.file) + 1;
		Request.fs_op.iter.seq_num = seq_num;
		int pkt_len = (Request.fs_op.iter.filename.len + sizeof(fs_diag_iter_req_type) - sizeof(Request.fs_op.iter.filename.file));

		memset(&Response, 0x00, sizeof(diag_rsp_type));

		nRet = m_Port.AsyncTxRx(&Request, &Response, pkt_len, 1000, FALSE);


		if (nRet != RX_ACK || Response.cmd_code != DIAG_FS_OP_F)
		{
		//	AfxMessageBox("Receive Packet Fail");
			return -1;
		}

		if (Response.fs_op.header.status == EFS1_OKAY_S)
		{
			Response.fs_op.iter.filename.file[Response.fs_op.iter.filename.len] = NULL;

			CString CStrResult(Response.fs_op.iter.filename.file);
			int start = CStrResult.ReverseFind('/');
			CStrResult = CStrResult.Mid(start);
			pArraySubDir->Add(ParentPath + CStrResult);
			seq_num++;
		}
	} while (Response.fs_op.header.status == EFS1_OKAY_S);

	if (Response.fs_op.header.status != EFS1_OKAY_S && Response.fs_op.header.status != EFS1_ENUM_DONE_S)
		return -1;

	return seq_num;
#endif
}

int CViewTree::GetCurrentDirNames(CString CurPath, CStringArray *pArraySubDir, CString ParentPath)
{
	int nRet = 0;
	CString Cresult, Ctemp;
	uint32 seq_num = 0;
	CString CStrResult;
	uint32 dirp;
#if 1
	dirp = OpenDirHandle(CurPath);
	if (dirp == -1)
		return -1;
	seq_num = 1;

	do {
		Request.efs2_req.hdr.command_code = DIAG_SUBSYS_CMD_F;
		Request.efs2_req.hdr.subsys_id = DINAMIC_SELECT_FS;
		Request.efs2_req.hdr.subsys_cmd_code = EFS2_DIAG_READDIR;
		Request.efs2_req.readdir.dirp = dirp;
		Request.efs2_req.readdir.seqno = seq_num;


		int pkt_len = sizeof(efs2_diag_readdir_req_type);
		memset(&Response, 0x00, sizeof(diag_rsp_type));

		nRet = m_Port.AsyncTxRx(&Request, &Response, pkt_len, 1000, FALSE);

		if (nRet != RX_ACK || Response.cmd_code != DIAG_SUBSYS_CMD_F)
		{
		//	AfxMessageBox("Receive Packet Fail");
			return -1;
		}
		if (Response.efs2_rsp.readdir.diag_errno == ENOERR && Response.efs2_rsp.readdir.entry_name[0] != NULL)
		{
			if (Response.efs2_rsp.readdir.entry_type == FS_DIAG_FTYPE_DIR)
				pArraySubDir->Add(ParentPath + "/" + Response.efs2_rsp.readdir.entry_name);
			seq_num++;
		}
	} while (Response.efs2_rsp.readdir.entry_name[0] != NULL);
	CloseDirHandle(dirp);
	
	return pArraySubDir->GetCount();;

#endif



#if 0
	do {
		Request.fs_op.header.cmd_code = DIAG_FS_OP_F;
		Request.fs_op.header.op = FS_DIAG_ITER_DIRS;
		StrCpy(Request.fs_op.iter.filename.file, CurPath);
		Request.fs_op.iter.filename.len = strlen(Request.fs_op.iter.filename.file) + 1;
		Request.fs_op.iter.seq_num = seq_num;
		int pkt_len = (Request.fs_op.iter.filename.len + sizeof(fs_diag_iter_req_type) - sizeof(Request.fs_op.iter.filename.file));

		memset(&Response, 0x00, sizeof(diag_rsp_type));

		nRet = m_Port.AsyncTxRx(&Request, &Response, pkt_len, 1000, FALSE);


		if (nRet != RX_ACK || Response.cmd_code != DIAG_FS_OP_F)
		{
			//	AfxMessageBox("Receive Packet Fail");
			return -1;
		}

		if (Response.fs_op.header.status == EFS1_OKAY_S)
		{
			Response.fs_op.iter.filename.file[Response.fs_op.iter.filename.len] = NULL;

			CString CStrResult(Response.fs_op.iter.filename.file);
			int start = CStrResult.ReverseFind('/');
			CStrResult = CStrResult.Mid(start);
			pArraySubDir->Add(ParentPath + CStrResult);
			seq_num++;
		}
	} while (Response.fs_op.header.status == EFS1_OKAY_S);

	if (Response.fs_op.header.status != EFS1_OKAY_S && Response.fs_op.header.status != EFS1_ENUM_DONE_S)
		return -1;

	return seq_num;
#endif
}

int CViewTree::GetCurrentDirNames(CString CurPath, CStringArray *pArraySubDir)
{
	int nRet = 0;
	CString Cresult, Ctemp;
	uint32 seq_num = 0;
	CString CStrResult;
	uint32 dirp;
#if 1
	dirp = OpenDirHandle(CurPath);
	if (dirp == -1)
		return -1;
	seq_num = 1;

	do {
		Request.efs2_req.hdr.command_code = DIAG_SUBSYS_CMD_F;
		Request.efs2_req.hdr.subsys_id = DINAMIC_SELECT_FS;
		Request.efs2_req.hdr.subsys_cmd_code = EFS2_DIAG_READDIR;
		Request.efs2_req.readdir.dirp = dirp;
		Request.efs2_req.readdir.seqno = seq_num;


		int pkt_len = sizeof(efs2_diag_readdir_req_type);
		memset(&Response, 0x00, sizeof(diag_rsp_type));

		nRet = m_Port.AsyncTxRx(&Request, &Response, pkt_len, 1000, FALSE);

		if (nRet != RX_ACK || Response.cmd_code != DIAG_SUBSYS_CMD_F)
		{
			//	AfxMessageBox("Receive Packet Fail");
			return -1;
		}
		if (Response.efs2_rsp.readdir.diag_errno == ENOERR && Response.efs2_rsp.readdir.entry_name[0] != NULL)
		{
			if (Response.efs2_rsp.readdir.entry_type == FS_DIAG_FTYPE_DIR)
				pArraySubDir->Add(Response.efs2_rsp.readdir.entry_name);
			seq_num++;
		}
	} while (Response.efs2_rsp.readdir.entry_name[0] != NULL);
	CloseDirHandle(dirp);

	return pArraySubDir->GetCount();;

#endif



#if 0
	do {
		Request.fs_op.header.cmd_code = DIAG_FS_OP_F;
		Request.fs_op.header.op = FS_DIAG_ITER_DIRS;
		StrCpy(Request.fs_op.iter.filename.file, CurPath);
		Request.fs_op.iter.filename.len = strlen(Request.fs_op.iter.filename.file) + 1;
		Request.fs_op.iter.seq_num = seq_num;
		int pkt_len = (Request.fs_op.iter.filename.len + sizeof(fs_diag_iter_req_type) - sizeof(Request.fs_op.iter.filename.file));

		memset(&Response, 0x00, sizeof(diag_rsp_type));

		nRet = m_Port.AsyncTxRx(&Request, &Response, pkt_len, 1000, FALSE);


		if (nRet != RX_ACK || Response.cmd_code != DIAG_FS_OP_F)
		{
			//	AfxMessageBox("Receive Packet Fail");
			return -1;
		}

		if (Response.fs_op.header.status == EFS1_OKAY_S)
		{
			Response.fs_op.iter.filename.file[Response.fs_op.iter.filename.len] = NULL;

			CString CStrResult(Response.fs_op.iter.filename.file);
			int start = CStrResult.ReverseFind('/');
			CStrResult = CStrResult.Mid(start);
			pArraySubDir->Add(ParentPath + CStrResult);
			seq_num++;
		}
	} while (Response.fs_op.header.status == EFS1_OKAY_S);

	if (Response.fs_op.header.status != EFS1_OKAY_S && Response.fs_op.header.status != EFS1_ENUM_DONE_S)
		return -1;

	return seq_num;
#endif
}


int CViewTree::GetCurrentFileNames(CString CurPath, CStringArray *pArraySubDir)
{
	int nRet = 0;
	CString Cresult, Ctemp;
	uint32 seq_num = 0;
	CString CStrResult;
	uint32 dirp;
#if 1
	dirp = OpenDirHandle(CurPath);
	if (dirp == -1)
		return -1;
	seq_num = 1;

	do {
		Request.efs2_req.hdr.command_code = DIAG_SUBSYS_CMD_F;
		Request.efs2_req.hdr.subsys_id = DINAMIC_SELECT_FS;
		Request.efs2_req.hdr.subsys_cmd_code = EFS2_DIAG_READDIR;
		Request.efs2_req.readdir.dirp = dirp;
		Request.efs2_req.readdir.seqno = seq_num;


		int pkt_len = sizeof(efs2_diag_readdir_req_type);
		memset(&Response, 0x00, sizeof(diag_rsp_type));

		nRet = m_Port.AsyncTxRx(&Request, &Response, pkt_len, 1000, FALSE);

		if (nRet != RX_ACK || Response.cmd_code != DIAG_SUBSYS_CMD_F)
		{
			//AfxMessageBox("Receive Packet Fail");
			return -1;
		}
		if (Response.efs2_rsp.readdir.diag_errno == ENOERR && Response.efs2_rsp.readdir.entry_name[0] != NULL)
		{
			if (Response.efs2_rsp.readdir.entry_type != FS_DIAG_FTYPE_DIR) //FS_DIAG_FTYPE_REG, FS_DIAG_FTYPE_LINK, FS_DIAG_FTYPE_IMVBL
				pArraySubDir->Add(Response.efs2_rsp.readdir.entry_name);
			seq_num++;
		}
	} while (Response.efs2_rsp.readdir.entry_name[0] != NULL);
	CloseDirHandle(dirp);

	return pArraySubDir->GetCount();;

#endif

#if 0
	do {
		Request.fs_op.header.cmd_code = DIAG_FS_OP_F;
		Request.fs_op.header.op = FS_DIAG_ITER_FILES;
		StrCpy(Request.fs_op.iter.filename.file, CurPath);
		Request.fs_op.iter.filename.len = strlen(Request.fs_op.iter.filename.file) + 1;
		Request.fs_op.iter.seq_num = seq_num;
		int pkt_len = (Request.fs_op.iter.filename.len + sizeof(fs_diag_iter_req_type) - sizeof(Request.fs_op.iter.filename.file));

		memset(&Response, 0x00, sizeof(diag_rsp_type));

		nRet = m_Port.AsyncTxRx(&Request, &Response, pkt_len, 1000, FALSE);


		if (nRet != RX_ACK || Response.cmd_code != DIAG_FS_OP_F)
		{
			AfxMessageBox("Receive Packet Fail");
			return 0;
		}

		if (Response.fs_op.header.status == EFS1_OKAY_S)
		{
			
			Response.fs_op.iter.filename.file[Response.fs_op.iter.filename.len] = NULL;

			CString CStrResult(Response.fs_op.iter.filename.file);
			int start = CStrResult.ReverseFind('/');
			CStrResult = CStrResult.Mid(start + 1);
			pArraySubDir->Add(CStrResult);
			seq_num++;
		}
		
	} while (Response.fs_op.header.status == EFS1_OKAY_S);

	if (Response.fs_op.header.status != EFS1_OKAY_S && Response.fs_op.header.status != EFS1_ENUM_DONE_S)
		return -1;
	
	return seq_num;
#endif
}

int CViewTree::GetCurrentFileNames(CString CurPath, CStringArray *pArraySubDir, CString ParentPath)
{
	int nRet = 0;
	CString Cresult, Ctemp;
	uint32 seq_num = 0;
	CString CStrResult;
	uint32 dirp;

#if 1
	dirp = OpenDirHandle(CurPath);
	if (dirp == -1)
		return -1;
	seq_num = 1;

	do {
		Request.efs2_req.hdr.command_code = DIAG_SUBSYS_CMD_F;
		Request.efs2_req.hdr.subsys_id = DINAMIC_SELECT_FS;
		Request.efs2_req.hdr.subsys_cmd_code = EFS2_DIAG_READDIR;
		Request.efs2_req.readdir.dirp = dirp;
		Request.efs2_req.readdir.seqno = seq_num;


		int pkt_len = sizeof(efs2_diag_readdir_req_type);
		memset(&Response, 0x00, sizeof(diag_rsp_type));

		nRet = m_Port.AsyncTxRx(&Request, &Response, pkt_len, 1000, FALSE);

		if (nRet != RX_ACK || Response.cmd_code != DIAG_SUBSYS_CMD_F)
		{
			//AfxMessageBox("Receive Packet Fail");
			return -1;
		}
		if (Response.efs2_rsp.readdir.diag_errno == ENOERR && Response.efs2_rsp.readdir.entry_name[0] != NULL)
		{
			if (Response.efs2_rsp.readdir.entry_type != FS_DIAG_FTYPE_DIR) //FS_DIAG_FTYPE_REG, FS_DIAG_FTYPE_LINK, FS_DIAG_FTYPE_IMVBL
				pArraySubDir->Add(ParentPath + "/" + Response.efs2_rsp.readdir.entry_name);
			seq_num++;
		}
	} while (Response.efs2_rsp.readdir.entry_name[0] != NULL);
	CloseDirHandle(dirp);

	return pArraySubDir->GetCount();;

#endif

#if 0
	do {
		Request.fs_op.header.cmd_code = DIAG_FS_OP_F;
		Request.fs_op.header.op = FS_DIAG_ITER_FILES;
		StrCpy(Request.fs_op.iter.filename.file, CurPath);
		Request.fs_op.iter.filename.len = strlen(Request.fs_op.iter.filename.file) + 1;
		Request.fs_op.iter.seq_num = seq_num;
		int pkt_len = (Request.fs_op.iter.filename.len + sizeof(fs_diag_iter_req_type) - sizeof(Request.fs_op.iter.filename.file));

		memset(&Response, 0x00, sizeof(diag_rsp_type));

		nRet = m_Port.AsyncTxRx(&Request, &Response, pkt_len, 1000, FALSE);


		if (nRet != RX_ACK || Response.cmd_code != DIAG_FS_OP_F)
		{
			AfxMessageBox("Receive Packet Fail");
			return 0;
		}

		if (Response.fs_op.header.status == EFS1_OKAY_S)
		{
			Response.fs_op.iter.filename.file[Response.fs_op.iter.filename.len] = NULL;

			CString CStrResult(Response.fs_op.iter.filename.file);
			int start = CStrResult.ReverseFind('/');
			CStrResult = CStrResult.Mid(start);
			pArraySubDir->Add(ParentPath + CStrResult);
			seq_num++;
		}
	} while (Response.fs_op.header.status == EFS1_OKAY_S);

	if (Response.fs_op.header.status != EFS1_OKAY_S && Response.fs_op.header.status != EFS1_ENUM_DONE_S)
		return -1;

	return seq_num;
#endif
}


void CViewTree::DeleteChildItemsData(HTREEITEM hItem, BOOL bDelTree)
{
	HTREEITEM serchItem;
	HTREEITEM backupItem;
	CArray <HTREEITEM, HTREEITEM&> hDeleteList;
	int nImage, nSelectedImage;
	void* pData;

	if (ItemHasChildren(hItem) == FALSE)
		return;

	GetItemImage(hItem, nImage, nSelectedImage);

	if (nImage != IMAGE_ICON_FOLDER) //Folder 가 아니면..
		return;

	htreeItemList.Add(hItem);
	do
	{
		int num = htreeItemList.GetCount();
		serchItem = htreeItemList[htreeItemList.GetCount() - 1];
		htreeItemList.RemoveAt(htreeItemList.GetCount() - 1);
		
		pData = (void*)GetItemData(serchItem);
		if (pData && (serchItem != hItem))
			delete((void*)pData);

		HTREEITEM hSub = GetChildItem(serchItem);
		while (hSub)
		{
			GetItemImage(hSub, nImage, nSelectedImage);
			if (nImage == IMAGE_ICON_FOLDER) //Foder 이면.. Arrary 에 추가해서 Child를 검색하게 한다.. 그외는 Data만 삭제..
				htreeItemList.Add(hSub);
			else
			{
				pData = (void*)GetItemData(hSub);
				if (pData)
					delete((void*)pData);
			}
			backupItem = hSub;
			hSub = GetNextSiblingItem(hSub);//Delete 함수 전에 실행되어야 하므로 위로 올림
			if(nImage != IMAGE_ICON_FOLDER && bDelTree)
				DeleteItem(backupItem);
		}//while (hSub)
	
	} while (htreeItemList.GetCount());

/*
	if (bDelTree)
	{
		for (i = hDeleteList.GetCount() - 1; i > 0; i--) //Index 0 should not be delete.
			DeleteItem(hDeleteList.GetAt(i));
	}
*/
}

void CViewTree::DeleteChildItemsRecursive(HTREEITEM hItem)
{
	HTREEITEM childitem;
	HTREEITEM hNextItem;
	HTREEITEM CurrItem;

	int nImage, nSelectedImage;
	void* pData;

	if (ItemHasChildren(hItem) == FALSE)
		return;

	GetItemImage(hItem, nImage, nSelectedImage);

	if (nImage != IMAGE_ICON_FOLDER)
	{
		pData = (void*)GetItemData(hItem);
		if (pData != NULL)
			delete((void*)pData);
		DeleteItem(hItem);
		return;
	}

	childitem = GetChildItem(hItem);
	if (childitem != NULL)
	{
		CurrItem = childitem;
		do
		{
			hNextItem = GetNextSiblingItem(CurrItem);//Delete 함수 전에 실행되어야 하므로 위로 올림
			GetItemImage(childitem, nImage, nSelectedImage);
			if (nImage == IMAGE_ICON_FOLDER)//Folder 일 경우..
				DeleteChildItemsRecursive(childitem);
			else
			{
				pData = (void*)GetItemData(childitem);
				if (pData)
					delete((void*)pData);
				DeleteItem(childitem);
			}
			CurrItem = hNextItem;
		} while (CurrItem != NULL);
	}//if (childitem != NULL)
	pData = (void*)GetItemData(hItem);
	if (pData)
		delete((void*)pData);
	DeleteItem(hItem);
}

HTREEITEM CViewTree::InsertFolder(CString strFolderName, HTREEITEM hParentItem)  //아직 불안함..
{
	TV_INSERTSTRUCT tvStruct;

	tvStruct.hParent = hParentItem;
	tvStruct.hInsertAfter = TVI_SORT;
	tvStruct.item.iImage = 0;
	tvStruct.item.iSelectedImage = 1;
	tvStruct.item.cchTextMax = strFolderName.GetLength();
	tvStruct.item.pszText = (LPSTR)(LPCTSTR)strFolderName;
	tvStruct.item.mask = TVIF_TEXT | TVIF_IMAGE | TVIF_SELECTEDIMAGE;

	return this->InsertItem(&tvStruct);
}

void CViewTree::OnNMDblclk(NMHDR *pNMHDR, LRESULT *pResult)
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	LPNMTREEVIEW pNMTreeView = reinterpret_cast<LPNMTREEVIEW>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	OpenFile();

#if 0		
	CString				strFullName;
	CString fullpath;
	HTREEITEM current = GetSelectedItem();

	int nImage;
	int nSelectedImage;

	GetItemImage(current, nImage, nSelectedImage);

	if (nImage == IMAGE_ICON_FILE) //파일 인 경우에만..
	{
		CEFSExplorer2View* efsexplorerview = (CEFSExplorer2View*)((CMainFrame*)AfxGetMainWnd())->GetActiveView();


		if (efsexplorerview->m_HEdit.bDataUpdated)
		{
			if (IDYES != AfxMessageBox("Current data will be discarded.\n Do you want to continue?", MB_YESNO))
			{
				return;
			}
		}
		efsexplorerview->m_HEdit.bDataUpdated = FALSE;
		while (current != NULL)
		{
			CString thistext = this->GetItemText(current);
			fullpath = _T("/") + thistext + fullpath;
			current = this->GetParentItem(current);
		}
		fullpath.Replace("///", "/");
//		fullpath.Replace("//", "/");
		GetFileData(fullpath);
	}
#endif 
	*pResult = 0;
}




int CViewTree::GetFileData(CString CurPath )
{
	int nRet = 0;
	CString Cresult, Ctemp;
	uint32 seq_num = 0;
	CString CStrResult;
	CFile f;
//	CArchive *ar;
	uint32 fd;
	uint32 offset;
	efs2_diag_readdir_rsp_type* pProperty;

	CEFSExplorer2Doc* efsexplorerdoc = (CEFSExplorer2Doc*)(((CMainFrame*)AfxGetMainWnd())->GetActiveFrame())->GetActiveDocument();
	CEFSExplorer2View* efsexplorerview = (CEFSExplorer2View*)(((CMainFrame*)AfxGetMainWnd())->GetActiveFrame())->GetActiveView();

	efsexplorerdoc->buf_len = 0;

	fd = OpenFileHander(CurPath, O_RDONLY);
	if (fd == -1)
		return -1;

	offset = 0;

	pProperty = (efs2_diag_readdir_rsp_type*)GetItemData(mOpenedItem);

	if (pProperty->size > 100 * 1024)
	{
		OpenningJobFinished = FALSE;
		pThreadOpenningPopup = ::AfxBeginThread(ThreadOpenningPopup, this, THREAD_PRIORITY_LOWEST);
	}

	if (efsexplorerdoc->buffer != NULL)
	{
		delete[] efsexplorerdoc->buffer;
	}
	efsexplorerdoc->buffer = new unsigned char[pProperty->size];

	if (efsexplorerdoc->buffer == NULL)
	{
		AfxMessageBox("Memory Alloction was failed!", MB_ICONERROR);
		return -1;
	}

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
			return -1;
		}
		if (Response.efs2_rsp.read.diag_errno == ENOERR && Response.efs2_rsp.read.bytes_read != -1)
		{
			if (efsexplorerdoc->buf_len + Response.efs2_rsp.read.bytes_read > EDIT_BUFFER_MAX_SIZZE)
				Response.efs2_rsp.read.bytes_read = EDIT_BUFFER_MAX_SIZZE - efsexplorerdoc->buf_len;

			memcpy(efsexplorerdoc->buffer + efsexplorerdoc->buf_len, (void*)Response.efs2_rsp.read.data, Response.efs2_rsp.read.bytes_read);
			efsexplorerdoc->buf_len += Response.efs2_rsp.read.bytes_read;

			if (efsexplorerdoc->buf_len >= EDIT_BUFFER_MAX_SIZZE)
			{
				CString msg;
				msg.Format("File size is over 0xFFFF, Just show only under 0x%X byte!!", EDIT_BUFFER_MAX_SIZZE);
				AfxMessageBox(msg, MB_ICONWARNING);
				break;
			}

		}
		offset += Response.efs2_rsp.read.bytes_read;

	}while(Response.efs2_rsp.read.bytes_read >= FS_DIAG_MAX_READ_REQ);
	OpenningJobFinished = TRUE;
	CloseFileHandle(fd);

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
		return;
	}

	if (Response.fs_op.header.status == EFS1_OKAY_S)
	{
	//	if (!f.Open("c:\\Temp\\temp.dat", CFile::modeCreate | CFile::modeWrite))
		{
//			AfxMessageBox("C:\\Temp does not exist");
//			return;
		}
		if (f != NULL)
		{
	//		ar = new CArchive(&f, CArchive::store);
	//		ar->Write((void*)Response.fs_op.fread.block.data, Response.fs_op.fread.block.len);
	//		delete ar;
		}

		memcpy(efsexplorerdoc->buffer, (void*)Response.fs_op.fread.block.data, Response.fs_op.fread.block.len);
		efsexplorerdoc->buf_len = Response.fs_op.fread.block.len;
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
				return;
			}

			if (Response.fs_op.header.status == EFS1_OKAY_S)
			{
				if (f != NULL)
				{
		//			ar = new CArchive(&f, CArchive::store);
		//			ar->Write((void*)Response.fs_op.nread.block.data, Response.fs_op.nread.block.len);
		//			delete ar;
				}
				if (efsexplorerdoc->buf_len + Response.fs_op.nread.block.len > 0xFFFF)
					Response.fs_op.nread.block.len = 0xFFFF - efsexplorerdoc->buf_len;

				memcpy(efsexplorerdoc->buffer + efsexplorerdoc->buf_len, (void*)Response.fs_op.nread.block.data, Response.fs_op.nread.block.len);
				efsexplorerdoc->buf_len += Response.fs_op.nread.block.len;
			}
		} while (Response.fs_op.nread.more);
	}
//	if(f != NULL)
//		f.Close();

#endif


	if (efsexplorerdoc != NULL)
	{
		efsexplorerview->OnViewRefresh();
		efsexplorerdoc->UpdateAllViews(NULL);
		efsexplorerdoc->CStrOpenedPath.SetString(CurPath);
		efsexplorerview->m_HEdit.SetTopPos(0);
	}
	return 0;
}


void CViewTree::OpenFile()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	CString				strFullName;
	CString CStrTmp;
	int size;

	CString fullpath;
	SysUtil sysutil;
	time_julian_type time_julian;
	efs2_diag_readdir_rsp_type* pData;
	static const char *EntryData[] = { "Regular File(0)", "Dir(1)", "Link(2)", "IMVBL(3)", "(4)","(5)","(6)","(7)","(8)","(9)","(10)","(11)","(12)","(13)","(14)","Item File(15)" };
	HTREEITEM current = GetSelectedItem();

	int nImage;
	int nSelectedImage;

	if (m_bDataReading)
		return;

	m_bDataReading = true;

	GetItemImage(current, nImage, nSelectedImage);
	if (nImage == IMAGE_ICON_LINK) //파일 인 경우에만..
		AfxMessageBox(_T("Warning: Editing this symbolic link file will change another file."), MB_ICONWARNING | MB_OK);

	if (nImage == IMAGE_ICON_FILE || nImage == IMAGE_ICON_LINK) //파일 인 경우에만..
	{
		CEFSExplorer2View* efsexplorerview = (CEFSExplorer2View*)(((CMainFrame*)AfxGetMainWnd())->GetActiveFrame())->GetActiveView();

		TCITEM item;
		char cTableName[256];
		item.mask = TCIF_TEXT;
		item.pszText = cTableName;
		item.cchTextMax = 255;
		efsexplorerview->mTabCtrl.GetItem(0, &item);

		if (efsexplorerview->m_HEdit.bDataUpdated && strlen(item.pszText) > 0)
		{
			if (IDYES != AfxMessageBox("Current data will be discarded.\n Do you want to continue?", MB_YESNO))
			{
				SelectItem(mOpenedItem);
				return;
			}
		}

		pData = (efs2_diag_readdir_rsp_type*)GetItemData(current);

		CPropertiesWnd* pPropertiesWnd = (CPropertiesWnd*)&((CMainFrame*)AfxGetMainWnd())->m_wndProperties;

		pPropertiesWnd->pGroup2->AllowEdit(FALSE);
		//	pPropertiesWnd->pGroup1->SetName(pData->entry_name);

		CMFCPropertyGridProperty* pNameProperty = pPropertiesWnd->pGroup2->GetSubItem(0);
		pNameProperty->SetValue((_variant_t)pData->entry_name);

		CMFCPropertyGridProperty* pEntryProperty = pPropertiesWnd->pGroup2->GetSubItem(1);
		int index = (unsigned int)pData->entry_type > 0x0f ? 0x0f : pData->entry_type;
		pEntryProperty->SetValue((_variant_t)EntryData[index]);

		CMFCPropertyGridProperty* pSizeProperty = pPropertiesWnd->pGroup2->GetSubItem(2);
		if (pData->entry_type == FS_DIAG_FTYPE_DIR)
			size = pData->size - 2;
		else
			size = pData->size;

		CStrTmp.Format("%d", size);
		pSizeProperty->SetValue((_variant_t)CStrTmp);

		CMFCPropertyGridProperty* pModeProperty = pPropertiesWnd->pGroup2->GetSubItem(3);
		CStrTmp.Format("0x%04X", pData->mode);
		pModeProperty->SetValue((_variant_t)CStrTmp);

		CMFCPropertyGridProperty* pAtimeProperty = pPropertiesWnd->pGroup2->GetSubItem(4);
		sysutil.time_jul_from_secs(pData->atime, &time_julian);
		CStrTmp.Format("%04d.%02d.%02d (%02d:%02d:%02d)", time_julian.year, time_julian.month, time_julian.day, time_julian.hour, time_julian.minute, time_julian.second);
		pAtimeProperty->SetValue((_variant_t)CStrTmp);

		CMFCPropertyGridProperty* pMtimeProperty = pPropertiesWnd->pGroup2->GetSubItem(5);
		sysutil.time_jul_from_secs(pData->mtime, &time_julian);
		CStrTmp.Format("%04d.%02d.%02d (%02d:%02d:%02d)", time_julian.year, time_julian.month, time_julian.day, time_julian.hour, time_julian.minute, time_julian.second);
		pMtimeProperty->SetValue((_variant_t)CStrTmp);

		CMFCPropertyGridProperty* pCtimeProperty = pPropertiesWnd->pGroup2->GetSubItem(6);
		sysutil.time_jul_from_secs(pData->ctime, &time_julian);
		CStrTmp.Format("%04d.%02d.%02d (%02d:%02d:%02d)", time_julian.year, time_julian.month, time_julian.day, time_julian.hour, time_julian.minute, time_julian.second);
		pCtimeProperty->SetValue((_variant_t)CStrTmp);


		mOpenedItem = current;

		efsexplorerview->m_HEdit.bDataUpdated = FALSE;
		while (current != NULL)
		{
			CString thistext = this->GetItemText(current);
			fullpath = _T("/") + thistext + fullpath;
			current = this->GetParentItem(current);
		}
		fullpath.Replace("///", "/");
		//		fullpath.Replace("//", "/");
		int result = GetFileData(fullpath);
		if(result != -1)
			efsexplorerview->OnChangeTabName(fullpath);
	}
	m_bDataReading = false;
}


void CViewTree::OnTvnSelchanged(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMTREEVIEW pNMTreeView = reinterpret_cast<LPNMTREEVIEW>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	CEFSExplorer2Doc* efsexplorerdoc = (CEFSExplorer2Doc*)(((CMainFrame*)AfxGetMainWnd())->GetActiveFrame())->GetActiveDocument();
	CString fullpath;
	HTREEITEM selitem = GetSelectedItem();
	HTREEITEM current = selitem;
	int nImage;
	int nSelectedImage;

	GetItemImage(current, nImage, nSelectedImage);
	
	while (current != NULL)
	{
		CString thistext = this->GetItemText(current);
		fullpath = _T("/") + thistext + fullpath;
		current = this->GetParentItem(current);
	}
	fullpath.Replace("///", "/");
	//fullpath.Replace("//", "/");
	if (efsexplorerdoc != NULL)
	{
		efsexplorerdoc->CStrSelPath.SetString(fullpath);
	}

	UpdatePropertyInformation(selitem);
	*pResult = 0;
}


void CViewTree::CloseDirHandle(int dirp)
{
	int nRet;
	Request.efs2_req.hdr.command_code = DIAG_SUBSYS_CMD_F;
	Request.efs2_req.hdr.subsys_id = DINAMIC_SELECT_FS;
	Request.efs2_req.hdr.subsys_cmd_code = EFS2_DIAG_CLOSEDIR;
	Request.efs2_req.closedir.dirp = dirp;
	int pkt_len = sizeof(efs2_diag_closedir_req_type);
	nRet = m_Port.AsyncTxRx(&Request, &Response, pkt_len, 1000, FALSE);
}


unsigned int CViewTree::OpenDirHandle(CString CurrPath)
{
	int nRet;
	Request.efs2_req.hdr.command_code = DIAG_SUBSYS_CMD_F;
	Request.efs2_req.hdr.subsys_id = DINAMIC_SELECT_FS;
	Request.efs2_req.hdr.subsys_cmd_code = EFS2_DIAG_OPENDIR;
	StrCpy(Request.efs2_req.opendir.path, CurrPath);
	int pkt_len = FPOS(efs2_diag_opendir_req_type, path) + CurrPath.GetLength()+1;//efs2_diag_opendir_req_type
	
	memset(&Response, 0x00, sizeof(diag_rsp_type));

	nRet = m_Port.AsyncTxRx(&Request, &Response, pkt_len, 1000, FALSE);

	if (nRet != RX_ACK || Response.cmd_code != DIAG_SUBSYS_CMD_F)
	{
		//AfxMessageBox("Receive Packet Fail");
		return -1;
	}

	if (Response.efs2_rsp.opendir.diag_errno != ENOERR)
	{
		//AfxMessageBox("Open Dir was failed");
		return -1;
	}

	return Response.efs2_rsp.opendir.dirp;
}



void CViewTree::CloseFileHandle(int fd)
{
	int nRet;
	Request.efs2_req.hdr.command_code = DIAG_SUBSYS_CMD_F;
	Request.efs2_req.hdr.subsys_id = DINAMIC_SELECT_FS;
	Request.efs2_req.hdr.subsys_cmd_code = EFS2_DIAG_CLOSE;
	Request.efs2_req.close.fd = fd;
	int pkt_len = sizeof(efs2_diag_close_req_type);
	nRet = m_Port.AsyncTxRx(&Request, &Response, pkt_len, 1000, FALSE);
}


unsigned int CViewTree::OpenFileHander(CString CurPath, unsigned int oflag)
{
	int nRet;
	Request.efs2_req.hdr.command_code = DIAG_SUBSYS_CMD_F;
	Request.efs2_req.hdr.subsys_id = DINAMIC_SELECT_FS;
	Request.efs2_req.hdr.subsys_cmd_code = EFS2_DIAG_OPEN;
	StrCpy(Request.efs2_req.open.path, CurPath);
	Request.efs2_req.open.oflag = oflag;
	Request.efs2_req.open.mode = oflag;
	int pkt_len = FPOS(efs2_diag_open_req_type, path) + CurPath.GetLength()+1; //efs2_diag_open_req_type

	memset(&Response, 0x00, sizeof(diag_rsp_type));

	nRet = m_Port.AsyncTxRx(&Request, &Response, pkt_len, 1000, FALSE);

	if (nRet != RX_ACK || Response.cmd_code != DIAG_SUBSYS_CMD_F)
	{
		//AfxMessageBox("Receive Packet Fail");
		return -1;
	}

	if (Response.efs2_rsp.open.diag_errno != ENOERR)
	{
		//AfxMessageBox("Open Dir was failed");
		return -1;
	}

	return Response.efs2_rsp.open.fd;
}


void CViewTree::OnDestroy()
{
	HTREEITEM root = GetRootItem();
	HTREEITEM item = root;
	void *pData;

	DeleteChildItemsData(root, FALSE);
	pData = (void*)GetItemData(root);
	if (pData)
		delete pData;
	DeleteAllItems();

	CTreeCtrl::OnDestroy();

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
}


void CViewTree::UpdatePropertyInformation(HTREEITEM selitem)
{

	SysUtil sysutil;
	time_julian_type time_julian;
	efs2_diag_readdir_rsp_type* pData;
	CString CStrTmp;
	int size;
	static const char *EntryData[] = { "Regular File(0)", "Dir(1)", "Link(2)", "IMVBL(3)", "(4)","(5)","(6)","(7)","(8)","(9)","(10)","(11)","(12)","(13)","(14)","Item File(15)" };
	pData = (efs2_diag_readdir_rsp_type*)GetItemData(selitem);

	if (pData == NULL)
		return;

	CPropertiesWnd* pPropertiesWnd = (CPropertiesWnd*)&((CMainFrame*)AfxGetMainWnd())->m_wndProperties;

	if (pPropertiesWnd == NULL)
		return;

	if (pPropertiesWnd->m_hWnd == NULL)
		return;

	pPropertiesWnd->pGroup1->AllowEdit(FALSE);
//	pPropertiesWnd->pGroup1->SetName(pData->entry_name);
	CMFCPropertyGridProperty* pNameProperty = pPropertiesWnd->pGroup1->GetSubItem(0);
	if(pNameProperty)
		pNameProperty->SetValue((_variant_t)pData->entry_name);
	
	CMFCPropertyGridProperty* pEntryProperty = pPropertiesWnd->pGroup1->GetSubItem(1);
	int index = (unsigned int)pData->entry_type > 0x0f ? 0x0f : pData->entry_type;
	if(pEntryProperty)
		pEntryProperty->SetValue((_variant_t)EntryData[index]);

	CMFCPropertyGridProperty* pSizeProperty = pPropertiesWnd->pGroup1->GetSubItem(2);
	if (pData->entry_type == FS_DIAG_FTYPE_DIR)
		size = pData->size -2;
	else
		size = pData->size;

	CStrTmp.Format("%d", size);
	pSizeProperty->SetValue((_variant_t)CStrTmp);


	CMFCPropertyGridProperty* pModeProperty = pPropertiesWnd->pGroup1->GetSubItem(3);
	CStrTmp.Format("0x%04X", pData->mode);
	if(pModeProperty)
		pModeProperty->SetValue((_variant_t)CStrTmp);

	CMFCPropertyGridProperty* pAtimeProperty = pPropertiesWnd->pGroup1->GetSubItem(4);
	sysutil.time_jul_from_secs(pData->atime, &time_julian);
	CStrTmp.Format("%04d.%02d.%02d (%02d:%02d:%02d)", time_julian.year, time_julian.month, time_julian.day, time_julian.hour, time_julian.minute, time_julian.second);
	if(pAtimeProperty)
		pAtimeProperty->SetValue((_variant_t)CStrTmp);

	CMFCPropertyGridProperty* pMtimeProperty = pPropertiesWnd->pGroup1->GetSubItem(5);
	sysutil.time_jul_from_secs(pData->mtime, &time_julian);
	CStrTmp.Format("%04d.%02d.%02d (%02d:%02d:%02d)", time_julian.year, time_julian.month, time_julian.day, time_julian.hour, time_julian.minute, time_julian.second);
	if(pMtimeProperty)
		pMtimeProperty->SetValue((_variant_t)CStrTmp);

	CMFCPropertyGridProperty* pCtimeProperty = pPropertiesWnd->pGroup1->GetSubItem(6);
	sysutil.time_jul_from_secs(pData->ctime, &time_julian);
	CStrTmp.Format("%04d.%02d.%02d (%02d:%02d:%02d)", time_julian.year, time_julian.month, time_julian.day, time_julian.hour, time_julian.minute, time_julian.second);
	if(pCtimeProperty)
		pCtimeProperty->SetValue((_variant_t)CStrTmp);

}

void CViewTree::OnKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	HTREEITEM selitem = GetSelectedItem();
	switch (nChar)
	{
		case VK_RETURN:
			OpenFile();
			break;
		case VK_DELETE:
			((CMainFrame*)AfxGetMainWnd())->m_wndFileView.OnDeleteDirFile();
			break;
		case VK_F2:
			EditLabel(selitem);
			break;

		default:
			break;
	}
	CTreeCtrl::OnKeyUp(nChar, nRepCnt, nFlags);
}


void CViewTree::OnTvnBeginlabeledit(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMTVDISPINFO pTVDispInfo = reinterpret_cast<LPNMTVDISPINFO>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if (pTVDispInfo && pTVDispInfo->item.pszText)
		OldName = pTVDispInfo->item.pszText;

	bItemRenameStatus = TRUE;

	*pResult = 0;
}


void CViewTree::OnTvnEndlabeledit(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMTVDISPINFO pTVDispInfo = reinterpret_cast<LPNMTVDISPINFO>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	int pkt_len;
	int nRet;
	CString PreFixPath;
	CString TmpOldFullPath;
	CString TmpNewFullPath;
	CString NewName;
	HTREEITEM current;
	HTREEITEM selitem = GetSelectedItem();

	bItemRenameStatus = FALSE;

	if (pTVDispInfo && pTVDispInfo->item.pszText)
	{
		NewName = pTVDispInfo->item.pszText;
		if (!NewName.Compare(OldName))
			return;
	}
	else
		return;

	if (PressedKeywParam == 0x1B) // ESC Key
	{
		SetItemText(selitem, OldName);  //이름을 원래데로 돌려 놓는다.
		PressedKeywParam = NULL;
		return;
	}

	PressedKeywParam = NULL;

	if (NewName.GetLength() < 1)
		return;

	PreFixPath.Empty();

	current = selitem;
	current = GetParentItem(current);
	while (current != NULL)
	{
		CString thistext = GetItemText(current);
		PreFixPath = _T("/") + thistext + PreFixPath;
		current = GetParentItem(current);
	}
	PreFixPath.Replace("///", "/");
	PreFixPath.Replace("//", "/");

	TmpOldFullPath = PreFixPath + "/" + OldName;
	TmpOldFullPath.Replace("//", "/");

	TmpNewFullPath = PreFixPath + "/" + NewName;
	TmpNewFullPath.Replace("//", "/");

	Request.efs2_req.hdr.command_code = DIAG_SUBSYS_CMD_F;
	Request.efs2_req.hdr.subsys_id = DINAMIC_SELECT_FS;
	Request.efs2_req.hdr.subsys_cmd_code = EFS2_DIAG_RENAME;

	StrCpy(Request.efs2_req.rename.oldpath, TmpOldFullPath);
	StrCpy(Request.efs2_req.rename.oldpath + TmpOldFullPath.GetLength() + 1, TmpNewFullPath);
	pkt_len = FPOS(efs2_diag_rename_req_type, oldpath) + TmpOldFullPath.GetLength() + 1 + TmpNewFullPath.GetLength() +1; // sizeof(efs2_diag_rename_req_type);
		


	nRet = m_Port.AsyncTxRx(&Request, &Response, pkt_len, 1000, FALSE);

	if (nRet != RX_ACK || Response.cmd_code != DIAG_SUBSYS_CMD_F)
	{
		//AfxMessageBox("Receive Packet Fail");

		return;
	}

	if (Response.efs2_rsp.rename.diag_errno == ENOERR)
	{
		SetItemText(selitem, NewName);
#if 1

		efs2_diag_readdir_rsp_type* pData;
		CEFSExplorer2Doc* efsexplorerdoc = (CEFSExplorer2Doc*)((CMainFrame*)AfxGetMainWnd())->GetActiveDocument();
		CEFSExplorer2View* efsexplorerview = (CEFSExplorer2View*)((CMainFrame*)AfxGetMainWnd())->GetActiveView();
		if (efsexplorerdoc != NULL)
		{
			if (!OldNameofNewFile.Compare(efsexplorerdoc->CStrOpenedPath))	//이름 변경한 파일이 열린 파일이면 Data를 업데이트 한다.
			{
				efsexplorerdoc->CStrOpenedPath.SetString(NewName);
				int nImage, nSelectedImage;
				efsexplorerdoc->CStrSelPath.SetString(TmpNewFullPath);
				GetItemImage(selitem, nImage, nSelectedImage);
				if (nImage == IMAGE_ICON_FILE)
					efsexplorerview->OnChangeTabName(TmpNewFullPath);

				pData = (efs2_diag_readdir_rsp_type*)GetItemData(selitem);

				CPropertiesWnd* pPropertiesWnd = (CPropertiesWnd*)&((CMainFrame*)AfxGetMainWnd())->m_wndProperties;

				pPropertiesWnd->pGroup2->AllowEdit(FALSE);
				//	pPropertiesWnd->pGroup1->SetName(pData->entry_name);

				CMFCPropertyGridProperty* pNameProperty = pPropertiesWnd->pGroup1->GetSubItem(0);
				if (pNameProperty)
					pNameProperty->SetValue((_variant_t)NewName);

				pNameProperty = pPropertiesWnd->pGroup2->GetSubItem(0);
				pNameProperty->SetValue((_variant_t)NewName);

			}
		}
#endif
	}
	else
	{
		AfxMessageBox("Rename processing was Failed!", MB_ICONWARNING);
	}

	*pResult = 0;
}


BOOL CViewTree::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	if (bItemRenameStatus == TRUE && pMsg->message == WM_KEYUP)
	{
		// Check whether its enter key.  
		PressedKeywParam = pMsg->wParam;

		if (pMsg->wParam == VK_RETURN || pMsg->wParam == 0x1B) // ESC키와 Enter키는 Edit 모드를 종료한다.
		{
			// Get the edit control.  
			CEdit* pEdit = GetEditControl();

			// If Edit control is null, then user is not   
			// editing the label of tree control. 
			if (pEdit)
			{
				// Send Mouse LeftButton click to end edit.  
				// Use PostMessage since its async and won't   
				// distrub PreTranslateMessage() flow.  
				PostMessage(WM_LBUTTONDOWN, 0, MAKELPARAM(-1, -1));
				return TRUE;
			}
		}
	}

	return CTreeCtrl::PreTranslateMessage(pMsg);
}





int CViewTree::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CTreeCtrl::OnCreate(lpCreateStruct) == -1)
		return -1;
	// TODO:  여기에 특수화된 작성 코드를 추가합니다.
	HRESULT hr = OleInitialize(0);   // <<<---- note: Required!
	gcMyTreeDropTarget.Register(this);
	return 0;
}


void CViewTree::OnTvnBegindrag(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMTREEVIEW pNMTreeView = reinterpret_cast<LPNMTREEVIEW>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	*pResult = 0;
	pNMTreeView = (NM_TREEVIEW*)pNMHDR;
	// TODO: Add your control notification handler code here
	HTREEITEM hItem = pNMTreeView->itemNew.hItem;
	*pResult = 0;
#if 0
	UINT uBuffSize = GetItemText(hItem).GetLength() + 1;

	COleDataSource datasrc;
	FORMATETC etc = { CF_HDROP, NULL, DVASPECT_CONTENT,-1, TYMED_HGLOBAL };

	uBuffSize = sizeof(DROPFILES) + sizeof(TCHAR) * (uBuffSize + 1);

	HGLOBAL hgDrop;
	hgDrop = GlobalAlloc(GHND | GMEM_SHARE, uBuffSize);
	if (hgDrop == NULL) return;

	DROPFILES* pDrop;
	pDrop = (DROPFILES *)GlobalLock(hgDrop);
	if (pDrop == NULL) {
		GlobalFree(hgDrop);
		return;
	}

	pDrop->pFiles = sizeof(DROPFILES);
#ifdef _UNICODE 
	pDrop->fWide = TRUE;
#endif 

	TCHAR* pszBuff;
	pszBuff = (TCHAR *)(LPBYTE(pDrop) + sizeof(DROPFILES));

	LPCTSTR str;
	CString name = GetItemText(hItem);
	str = (LPCTSTR)name;// .utf16();

	lstrcpy(pszBuff, str);
	pszBuff = 1 + _tcschr(pszBuff, '\0 ');

	GlobalUnlock(hgDrop);


	datasrc.CacheGlobalData (CF_HDROP, hgDrop, &etc); 

	HGLOBAL hgBool;
	hgBool = GlobalAlloc(GHND | GMEM_SHARE, sizeof(bool));
	if (hgBool == NULL) {
		GlobalFree(hgDrop);
		return;
	}
	etc.cfFormat = g_uCustomClipbrdFormat;
	datasrc.CacheGlobalData (g_uCustomClipbrdFormat, hgBool, &etc);

	DROPEFFECT dwEffect = datasrc.DoDragDrop(DROPEFFECT_COPY| DROPEFFECT_MOVE | DROPEFFECT_LINK);
	int a = 10;
	switch (dwEffect)
	{
		case DROPEFFECT_COPY:
			a = 10;
			break;
		case DROPEFFECT_MOVE:
			a = 20;
			break;
		case DROPEFFECT_LINK:
			a = 30;
			break;

		case DROPEFFECT_NONE:
			a = 30;
			GlobalFree(hgDrop);
			GlobalFree(hgBool);
			break;
	}
#endif

#if 0
	COleDataSource *datasrc;
	HGLOBAL        hgDrop;
	DROPFILES*     pDrop;
	CStringList    lsDraggedFiles;
	POSITION       pos;
	int            nSelItem;
	CString        sFile;
	UINT           uBuffSize = 0;
	TCHAR*         pszBuff;
	FORMATETC      etc = { CF_HDROP, NULL, DVASPECT_CONTENT, -1, TYMED_HGLOBAL };
	datasrc = new COleDataSource();
	// For every selected item in the list, put the filename into lsDraggedFiles.


	m_hDragItem = pNMTreeView->itemNew.hItem;
	uBuffSize = GetItemText(m_hDragItem).GetLength() + 1;
	uBuffSize = sizeof(DROPFILES) + sizeof(TCHAR) * (uBuffSize + 1);
	hgDrop = GlobalAlloc(GHND | GMEM_SHARE, uBuffSize);
	if(NULL == hgDrop)
		return;

	pDrop = (DROPFILES*)GlobalLock(hgDrop);
	if (NULL == pDrop)
	{
		GlobalFree(hgDrop);
		return;
	}
	pDrop->pFiles = sizeof(DROPFILES);

#ifdef _UNICODE
	// If we're compiling for Unicode, set the Unicode flag in the struct to
	// indicate it contains Unicode strings.
	pDrop->fWide = TRUE;
#endif
	// Copy all the filenames into memory after the end of the DROPFILES struct.

	//pos = lsDraggedFiles.GetHeadPosition();
	//pszBuff = (TCHAR*)(LPBYTE(pDrop) + sizeof(DROPFILES));

	//lstrcpy(pszBuff, (LPCSTR)(LPCTSTR)GetItemText(m_hDragItem));
	//pszBuff = 1 + _tcschr(pszBuff, '\0');

	GlobalUnlock(hgDrop);

	// Put the data in the data source.

	//datasrc->CacheGlobalData(CF_HDROP, hgDrop);// , &etc);

	// Add in our own custom data, so we know that the drag originated from our 
	// window.  OnDragEnter() checks for this custom format, and
	// doesn't allow the drop if it's present.  This is how we prevent the user
	// from dragging and then dropping in our own window.
	// The data will just be a dummy bool.
	HGLOBAL hgBool;
	hgBool = GlobalAlloc(GHND | GMEM_SHARE, sizeof(bool));
	if (NULL == hgBool)
	{
		GlobalFree(hgDrop);
		return;
	}
	// Put the data in the data source.
	etc.cfFormat = g_uCustomClipbrdFormat;

	//datasrc->CacheGlobalData(g_uCustomClipbrdFormat, hgBool, &etc);

	DROPEFFECT dwEffect = datasrc->DoDragDrop(DROPEFFECT_COPY);
	//Clear();      // get rid of it

	GlobalFree(hgDrop);
	GlobalFree(hgBool);
	//datasrc.Empty();
	
#endif	

#if 0
	// 드래그 이미지 생성
	if (m_pTreeDragImage) m_pTreeDragImage->DeleteImageList();
	m_pTreeDragImage = CreateDragImage(pNMTreeView->itemNew.hItem);
	// 드래그시 사용할 이미지 크기 계산
	RECT  rc;
	GetItemRect(pNMTreeView->itemNew.hItem, &rc, TRUE); // 아이콘을 포함하는 크기

														// 드래그를 시작
	m_pTreeDragImage->BeginDrag(0, CPoint(pNMTreeView->ptDrag.x - rc.left + 16,

		pNMTreeView->ptDrag.y - rc.top));
	// 드래그 이미지 표시
	m_pTreeDragImage->DragEnter(this, pNMTreeView->ptDrag);

	// 마우스 메시지를 잡아두고
	SetCapture();


	// 현재 선택된 아이템 핸들을 기억
	m_hDragItem = pNMTreeView->itemNew.hItem;
#endif

	*pResult = 0;

}
#if 0

DROPEFFECT CViewTree::OnDragEnter(COleDataObject* pDataObject, DWORD dwKeyState, CPoint point)
{
	DROPEFFECT dwEffect = DROPEFFECT_NONE;

	// Check for our own custom clipboard format in the data object.  If it's
	// present, then the DnD was initiated from our own window, and we won't
	// accept the drop.
	// If it's not present, then we check for CF_HDROP data in the data object.

	if (NULL == pDataObject->GetGlobalData(g_uCustomClipbrdFormat))
	{
		// Look for CF_HDROP data in the data object, and accept the drop if
		// it's there.

		if (NULL != pDataObject->GetGlobalData(CF_HDROP))
			dwEffect = DROPEFFECT_COPY;
	}

	// Call the DnD helper.

	if (m_bUseDnDHelper)
	{
		// The DnD helper needs an IDataObject interface, so get one from
		// the COleDataObject.  Note that the FALSE param means that
		// GetIDataObject will not AddRef() the returned interface, so 
		// we do not Release() it.

		IDataObject* piDataObj = pDataObject->GetIDataObject(FALSE);

		m_piDropHelper->DragEnter(GetSafeHwnd(), piDataObj,
			&point, dwEffect);
	}

	return dwEffect;
}



DROPEFFECT CViewTree::OnDragOver(COleDataObject* pDataObject, DWORD dwKeyState, CPoint point)
{
	DROPEFFECT dwEffect = DROPEFFECT_NONE;

	// Check for our own custom clipboard format in the data object.  If it's
	// present, then the DnD was initiated from our own window, and we won't
	// accept the drop.
	// If it's not present, then we check for CF_HDROP data in the data object.

	if (NULL == pDataObject->GetGlobalData(g_uCustomClipbrdFormat))
	{
		// Look for CF_HDROP data in the data object, and accept the drop if
		// it's there.

		if (NULL != pDataObject->GetGlobalData(CF_HDROP))
			dwEffect = DROPEFFECT_COPY;
	}

	// Call the DnD helper.

	if (m_bUseDnDHelper)
	{
		m_piDropHelper->DragOver(&point, dwEffect);
	}

	return dwEffect;
}

BOOL CViewTree::OnDrop(COleDataObject* pDataObject, DROPEFFECT dropEffect, CPoint point)
{
	BOOL bRet = false;

	// Read the CF_HDROP data and put the files in the main window's list.

	//bRet = ReadHdropData(pDataObject);

	// Call the DnD helper.

	if (m_bUseDnDHelper)
	{
		// The DnD helper needs an IDataObject interface, so get one from
		// the COleDataObject.  Note that the FALSE param means that
		// GetIDataObject will not AddRef() the returned interface, so 
		// we do not Release() it.

		IDataObject* piDataObj = pDataObject->GetIDataObject(FALSE);

		m_piDropHelper->Drop(piDataObj, &point, dropEffect);
	}

	return bRet;
}

void CViewTree::OnDragLeave()
{
	if (m_bUseDnDHelper)
	{
		m_piDropHelper->DragLeave();
	}
}



void CViewTree::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	// TODO: Add your message handler code here and/or call default
	// 드래그 중이라면
	if (m_pTreeDragImage)
	{

		// 트리컨트롤 기준으로 마우스 좌표 계산
		CPoint  p = point;
		ClientToScreen(&p);
		::ScreenToClient(this->m_hWnd, &p);

		// 마우스가 위치한 아이템을 검사한다.항목이 트리 뷰 항목위에 있는지 확인하고 그렇다면 항목이 밝게 표시되도록한다.
		HTREEITEM hItem = HitTest(p);

		// 밝게 표시된 부분과 현재 선택된 아이템이 틀리다면

		if (hItem != GetDropHilightItem())
		{
			// 드래그 이미지 그리기 중지
			m_pTreeDragImage->DragLeave(this);

			// 새로운 항목을 밝게 표시한다.
			SelectDropTarget(hItem);

			// 드래그 이미지를 다시 보여준다.
			m_pTreeDragImage->DragEnter(this, p);
		}
		else
		{
			m_pTreeDragImage->DragMove(p);
		}
	}

	CTreeCtrl::OnMouseMove(nFlags, point);
}


void CViewTree::OnLButtonUp(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	// 드래그 중이 었다면
	int nImage, nSelectedImage;
	if (m_pTreeDragImage)
	{
		// 마우스 메시지 캡쳐 기능을 제거한다.
		

		ReleaseCapture();



		// 드래그 과정을 중단한다.
		m_pTreeDragImage->DragLeave(this);
		m_pTreeDragImage->EndDrag();
		m_pTreeDragImage->DeleteImageList();
		m_pTreeDragImage = NULL;

		// 일단 마지막으로 밝게 표시되었던 항목을 찾는다.
		HTREEITEM hTargetItem = GetDropHilightItem();
		GetItemImage(hTargetItem, nImage, nSelectedImage);
		if (nImage != IMAGE_ICON_FOLDER) //Folder 가 아닌 경우
			hTargetItem = GetParentItem(hTargetItem);

		// 밝게 표시된 드롭 항목의 선택을 취소한다.
		SelectDropTarget(NULL);

		return;



		// 선택된 항목(아이템)이 있다면

		if (hTargetItem)
		{
			// 선택된 아이템과 이동될 곳의 아이템이 같다면 이동할 필요가 없다.
			if (m_hDragItem != hTargetItem)
			{

				// 현재 자식의 부모 아이템 핸들을 구한다.
				HTREEITEM hParentItem = GetNextItem(m_hDragItem,TVGN_PARENT);



				// 이동하려는 곳이 자신이 직접속한 항목 이라면 이동할 필요가 없다.
				if (hParentItem != hTargetItem)
				{
					// 트리의 내용을 이동하자.
					MoveTreeItem(this, m_hDragItem, hTargetItem);



					// 이동된 곳의 트리를 확장하자.
					Expand(hTargetItem, TVE_EXPAND);


					// 이미지도 확장한걸로 바꾸자
					SetItemImage(hTargetItem, 0, 0);

					// 원본 트리의 모든 아이템이 사라졌다면 이미지 그림을 기본으로 바꾸자.
					HTREEITEM hItem = GetChildItem(hParentItem);
					if (!hItem)
					{
						SetItemImage(hParentItem, 0, 0);
					}
				}
			}
		}

		m_hDragItem = NULL;
	}

	CTreeCtrl::OnLButtonUp(nFlags, point);
}


BOOL CViewTree::MoveTreeItem(CTreeCtrl* pTree, HTREEITEM hSrcItem, HTREEITEM hDestItem)
{
	// 이동할 아이템의 정보를 알아내자.
	TVITEM    TV;
	char    str[256];
	ZeroMemory(str, sizeof(str));
	TV.hItem = hSrcItem;
	TV.mask = TVIF_TEXT | TVIF_IMAGE | TVIF_SELECTEDIMAGE;
	TV.pszText = str;
	TV.cchTextMax = sizeof(str);
	GetItem(&TV);
	DWORD dwData = pTree->GetItemData(hSrcItem);



	// 아이템을 추가 하자.
	TVINSERTSTRUCT  TI;
	TI.hParent = hDestItem;
	TI.hInsertAfter = TVI_LAST;
	TI.item.mask = TVIF_TEXT | TVIF_IMAGE | TVIF_SELECTEDIMAGE;
	TI.item.iImage = TV.iImage;
	TI.item.iSelectedImage = TV.iSelectedImage;
	TI.item.pszText = TV.pszText;
	HTREEITEM hItem = pTree->InsertItem(&TI);
	pTree->SetItemData(hItem, dwData);



	// 현재 아이템에 자식 아이템이 있다면
	HTREEITEM hChildItem = pTree->GetChildItem(hSrcItem);
	if (hChildItem)
	{
		// 자식 아이템이 있다면 같이 이동하자.
		MoveChildTreeItem(pTree, hChildItem, hItem);
	}

	// 확장 여부를 알아서 똑같이 하자.
	TVITEM  item;
	item.mask = TVIF_HANDLE;
	item.hItem = hSrcItem;
	pTree->GetItem(&item);
	if (item.state & TVIS_EXPANDED)
	{
		pTree->Expand(hItem, TVE_EXPAND);
	}



	// 아이템을 선택하자.
	pTree->SelectItem(hItem);



	// 기존 아이템을 제거한다.
	pTree->DeleteItem(hSrcItem);



	return TRUE;
}


BOOL CViewTree::MoveChildTreeItem(CTreeCtrl* pTree, HTREEITEM hChildItem, HTREEITEM hDestItem)
{
	HTREEITEM hSrcItem = hChildItem;



	while (hSrcItem)
	{
		// 이동할 아이템의 정보를 알아내자.
		TVITEM    TV;
		char    str[256];
		ZeroMemory(str, sizeof(str));
		TV.hItem = hSrcItem;
		TV.mask = TVIF_TEXT | TVIF_IMAGE | TVIF_SELECTEDIMAGE;
		TV.pszText = str;
		TV.cchTextMax = sizeof(str);
		GetItem(&TV);
		DWORD dwData = pTree->GetItemData(hSrcItem);



		// 아이템을 추가 하자.
		TVINSERTSTRUCT  TI;
		TI.hParent = hDestItem;
		TI.hInsertAfter = TVI_LAST;
		TI.item.mask = TVIF_TEXT | TVIF_IMAGE | TVIF_SELECTEDIMAGE;
		TI.item.iImage = TV.iImage;
		TI.item.iSelectedImage = TV.iSelectedImage;
		TI.item.pszText = TV.pszText;
		HTREEITEM hItem = pTree->InsertItem(&TI);
		pTree->SetItemData(hItem, dwData);



		// 현재 아이템에 자식 아이템이 있다면
		HTREEITEM hChildItem = pTree->GetChildItem(hSrcItem);

		// pTree->GetNextItem(hSrcItem, TVGN_CHILD);
		if (hChildItem)
		{
			MoveChildTreeItem(pTree, hChildItem, hItem);
		}



		// 확장 여부를 알아서 똑같이 하자.
		TVITEM  item;
		item.mask = TVIF_HANDLE;
		item.hItem = hSrcItem;
		pTree->GetItem(&item);
		if (item.state & TVIS_EXPANDED)
		{
			pTree->Expand(hItem, TVE_EXPAND);
		}



		// 다음 아이템을 알아보자.
		hSrcItem = pTree->GetNextItem(hSrcItem, TVGN_NEXT);
	}

	// 기존 아이템을 제거한다.
	pTree->DeleteItem(hChildItem);
	return TRUE;
}
#endif
