// MyDropTarget.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "EFSExplorer2.h"
#include "MyDropTarget.h"
#include"MainFrm.h"

#include "ViewTree.h"

#include "EFSExplorer2Doc.h"
#include "CopyingPopup.h"

#include "..\Communication\EnumSerial.h"
#include "..\Communication\Port.h"
#include "..\Communication\PacketProcess.h"
#include "..\Communication\Fs_fcntl.h"

// CMyDropTarget

#define  DINAMIC_SELECT_FS ((CMainFrame*)AfxGetMainWnd())->bFS_efs_modem ? DIAG_SUBSYS_FS_MODEM : DIAG_SUBSYS_FS_ALTERNATE

IMPLEMENT_DYNAMIC(CMyDropTarget, COleDropTarget)


extern CPort	m_Port;
extern diag_req_type	Request;
extern diag_rsp_type	Response;



CMyDropTarget::CMyDropTarget()
{
}

CMyDropTarget::~CMyDropTarget()
{
}


BEGIN_MESSAGE_MAP(CMyDropTarget, COleDropTarget)
END_MESSAGE_MAP()

UINT ThreadCopyingPopup(LPVOID pParam)
{
	CWnd* pWind = (CWnd*)pParam;
	CCopyingPopup dlg(pWind);
	dlg.DoModal();
	return 0;
}


// CMyDropTarget 메시지 처리기입니다.


DROPEFFECT CMyDropTarget::OnDragOver(CWnd* pWnd, COleDataObject* pDataObject, DWORD dwKeyState, CPoint point)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	CTreeCtrl* pTree = (CTreeCtrl*)pWnd;
	UINT nFlags;
	HTREEITEM hTopitem;
	HTREEITEM hBottomitem;
	HTREEITEM hitem = pTree->HitTest(point, &nFlags);
#define NUM_BUF_ITEM	25
	static HTREEITEM buf[NUM_BUF_ITEM];
	int i;
	bool bAllSame = TRUE;
	
	CRect rect;
	CPoint  p;
	hTopitem = pTree->GetFirstVisibleItem();
	pTree->GetClientRect(&rect);

	p.x = (rect.left + rect.right) / 2;
	p.y = rect.bottom - 10;

	hBottomitem = pTree->HitTest(p);

	
	if (hitem != NULL)
	{
		pTree->SelectDropTarget(hitem);
		if (hTopitem != NULL)
		{
			if (hTopitem == hitem)
			{
				hitem = pTree->GetPrevVisibleItem(hitem);
				if (hitem)
				{
					pTree->EnsureVisible(hitem);
					pTree->SelectItem(hitem);
				}
				return DROPEFFECT_SCROLL;
			}
		}
		if (hBottomitem != NULL)
		{
			if (hBottomitem == hitem)
			{
				hitem = pTree->GetNextVisibleItem(hitem);
				if (hitem)
				{
					pTree->EnsureVisible(hitem);
					pTree->SelectItem(hitem);
				}
				return DROPEFFECT_SCROLL;
			}
		}

		for (i = NUM_BUF_ITEM - 1; i > 0; i--)
			buf[i] = buf[i - 1];
		buf[0] = hitem;
		for (i = 0; i < NUM_BUF_ITEM - 1; i++)
		{
			if (buf[i] != buf[i + 1])
			{
				bAllSame = FALSE;
				break;
			}
		}
		if (bAllSame)
		{
			memset(buf, 0x00, sizeof(HTREEITEM)*NUM_BUF_ITEM);
			pTree->Expand(hitem, TVE_TOGGLE);
		}
	
		return(DROPEFFECT_LINK);
		//return COleDropTarget::OnDragOver(pWnd, pDataObject, dwKeyState, point);
	}
	return(DROPEFFECT_NONE); //else, show the "Don't Drop" pointer	
	//return COleDropTarget::OnDragOver(pWnd, pDataObject, dwKeyState, point);
}



BOOL CMyDropTarget::OnDrop(CWnd* pWnd, COleDataObject* pDataObject, DROPEFFECT dropEffect, CPoint point)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	CStringArray PcFileList;

	PcFileList.RemoveAll();
	if (dropEffect == DROPEFFECT_LINK) {
		CTreeCtrl* pTree = (CTreeCtrl*)pWnd;
		STGMEDIUM rSM;
		BOOL fRet = pDataObject->GetData(CF_HDROP, &rSM, 0);

		HDROP hDropInfo = (HDROP)rSM.hGlobal;
		HTREEITEM hDropItem = pTree->GetDropHilightItem();

		int nCntFiles = DragQueryFile(hDropInfo, -1, 0, 0);
		for (int j = 0; j<nCntFiles; j++) 
		{
			char szBuf[MAX_PATH];
			::DragQueryFile(hDropInfo, j, szBuf, sizeof(szBuf));
			if (PathIsDirectory(szBuf)) {
				AfxMessageBox("Directory can not be handled!", MB_ICONWARNING);
				continue;
			}
			PcFileList.Add(szBuf);
//			HTREEITEM hNew = pTree->InsertItem(szBuf, hDropItem);
			//pTree->SetItemData(hNew, 1);   // indicate not a folder
		}

		int nImage;
		int nSelectedImage;
		pTree->GetItemImage(hDropItem, nImage, nSelectedImage);

		if (nImage != 0) //Folder 가 아닌 경우
			hDropItem = pTree->GetParentItem(hDropItem);

		if (hDropItem == NULL)
			return FALSE;



		DropFileFromPC(pTree, &PcFileList, hDropItem);
		pTree->Expand(hDropItem, TVE_EXPAND); // show the dropped items
		pTree->SelectDropTarget(NULL);
		//AfxMessageBox(aaa);
	}
	return(1); // success
};


void CMyDropTarget::DropFileFromPC(CTreeCtrl* pTree, CStringArray* pSource, HTREEITEM Target)
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	//CFileDialog cfdlg(TRUE, )
	CStringArray strFileList;
	CViewTree* pTreeView = (CViewTree*)pTree;
	int numFile;
	int i,j;
	HTREEITEM current;
	CString efsPath;
	CString PcFileName;
	CString efsPathFileName;
	HTREEITEM hTreeItem;
	efs2_diag_readdir_rsp_type* pProperty;
	CArray <int>  FileSizeList;
	current = Target;
	efsPath.Empty();

	while (current != NULL)
	{
		CString thistext = pTree->GetItemText(current);
		efsPath = _T("/") + thistext + efsPath;
		current = pTree->GetParentItem(current);
	}

	efsPath.Replace("///", "/");
	efsPath.Replace("//", "/");

	numFile = pTreeView->GetCurrentFileNames(efsPath, &strFileList);
	int total_size = 0;
	for (i = 0; i < pSource->GetCount(); i++)
	{
		CFile cf;
		if (!cf.Open(pSource->GetAt(i), CFile::modeRead))
		{
			CString str;
			str.Format("%s File cold not be opend!", pSource->GetAt(i));
			AfxMessageBox(str, MB_ICONWARNING);
			return;
		}
		FileSizeList.Add(cf.GetLength());
		total_size += cf.GetLength();
		cf.Close();		
	}

	if ((total_size > 100 * 1024))
	{
		CopyingPCFileName.Empty();
		CopiedCnt = 0;
		CopyedEfsFileName.Empty();
		SaveJobFinished = FALSE;
		CopyingTotalCnt = pSource->GetCount();
		pThreadDumpingPopup = ::AfxBeginThread(ThreadCopyingPopup, this, THREAD_PRIORITY_LOWEST);
	}

	for (i = 0; i < pSource->GetCount(); i++)
	{
		int split = pSource->GetAt(i).ReverseFind('\\');
		PcFileName = pSource->GetAt(i).Mid(split+1);
		efsPathFileName = efsPath + "/"+ PcFileName;
		efsPathFileName.Replace("///", "/");
		efsPathFileName.Replace("//", "/");

		CopyingPCFileName = PcFileName;
		CopiedCnt = i;
		CopyedEfsFileName = efsPathFileName;


		for (j = 0; j < numFile; j++)
		{
			if (efsPathFileName.Compare(strFileList.GetAt(j)))
			{
				DeleteDuplicatedItem(efsPathFileName);
				break;
			}
		}
		WriteFileDataFromPC(pTree, pSource->GetAt(i), efsPathFileName);

		hTreeItem = pTreeView->InsertItem(CopyingPCFileName, 2/* nImage */, 2/* nSelectedImage */, Target, TVI_LAST);

		pProperty = new efs2_diag_readdir_rsp_type;
		StrCpy(pProperty->entry_name, CopyingPCFileName);
		pProperty->entry_type = FS_DIAG_FTYPE_REG;
		pProperty->mode = 0x8041;
		pProperty->size = FileSizeList.GetAt(i);
		pProperty->atime = 0x12d53d80;
		pProperty->mtime = 0x12d53d80;
		pProperty->ctime = 0x12d53d80;

		pTreeView->SetItemData(hTreeItem, (DWORD_PTR)pProperty);

	}
	//pTreeView->CreateChildTree(Target);

	SaveJobFinished = TRUE;
}
BOOL CMyDropTarget::DeleteDuplicatedItem(CString efsPath)
{
	return ((CMainFrame*)AfxGetMainWnd())->m_wndFileView.RemoveFile(efsPath, NULL);
}

void CMyDropTarget::CreateDummyFile(CTreeCtrl* pTree, CString efsPath)
{

}

void CMyDropTarget::WriteFileDataFromPC(CTreeCtrl* pTree, CString FileName, CString efsPathFileName)
{
	int pkt_len;
	int nRet;
	byte *pbuf;
	CEFSExplorer2Doc* efsexplorerdoc = (CEFSExplorer2Doc*)((CMainFrame*)AfxGetMainWnd())->GetActiveDocument();
	CFile cf;
	int fd;
	int offset;
	int32 bytes_left;
	int32 req_write_len;
	unsigned char buffer[1];
	int buf_len;


	if (!cf.Open(FileName, CFile::modeRead))
	{
		CString str;
		str.Format("%s File cold not be opend!", FileName);
		AfxMessageBox(str, MB_ICONWARNING);
		return;
	}


	int file_len = cf.GetLength();
	buf_len = file_len;
	pbuf = new byte[buf_len];
	if (pbuf == NULL)
	{
		CString str;
		str.Format("%s size is too big(%d)!\r\n Memory allocation was filed!", FileName, file_len);
		AfxMessageBox(str, MB_ICONWARNING);
		return;
	}
	cf.Read(pbuf, file_len);
	
	fd = efsexplorerdoc->OpenFileHander(efsPathFileName, O_WRONLY| O_CREAT);
	if (fd == -1)
		return;

	offset = 0;
	bytes_left = buf_len;

	
	do {
		Request.efs2_req.hdr.command_code = DIAG_SUBSYS_CMD_F;
		Request.efs2_req.hdr.subsys_id = DINAMIC_SELECT_FS;
		Request.efs2_req.hdr.subsys_cmd_code = EFS2_DIAG_WRITE;
		Request.efs2_req.write.fd = fd;
		Request.efs2_req.write.offset = offset;

		req_write_len = (bytes_left > FS_DIAG_MAX_WRITE_REQ) ? FS_DIAG_MAX_WRITE_REQ : bytes_left;

		memcpy(Request.efs2_req.write.data, pbuf + offset, req_write_len);
		pkt_len = req_write_len + FPOS(efs2_diag_write_req_type, data);

		nRet = m_Port.AsyncTxRx(&Request, &Response, pkt_len, 3000, FALSE);

		if (nRet != RX_ACK || Response.cmd_code != DIAG_SUBSYS_CMD_F)
		{
			AfxMessageBox("Copying File Failed");
			break;
		}
		if (Response.efs2_rsp.write.diag_errno != NOERROR || Response.efs2_rsp.write.bytes_written == -1)
		{
			AfxMessageBox("Copying File Failed");
			break;
		}

		offset += Response.efs2_rsp.write.bytes_written;
		bytes_left = buf_len - offset;

	} while (bytes_left > 0);

	efsexplorerdoc->CloseFileHandle(fd);

/*
	buf_len = FPOS(efs2_diag_put_deprecated_req_type, data) + file_len + efsPathFileName.GetLength() + 2;
	diag_req_type*	pRequest;
	pRequest = (diag_req_type*)pbuf;
	pRequest->efs2_req.hdr.command_code = DIAG_SUBSYS_CMD_F;
	pRequest->efs2_req.hdr.subsys_id = DINAMIC_SELECT_FS;
	pRequest->efs2_req.hdr.subsys_cmd_code = EFS2_DIAG_PUT_DEPRECATED;
	pRequest->efs2_req.put_deprecated.data_length = file_len;
	pRequest->efs2_req.put_deprecated.flags = 0xE1FF;
	cf.Read(pRequest->efs2_req.put_deprecated.data, file_len);
	StrCpy(pRequest->efs2_req.put_deprecated.data+file_len, efsPathFileName);
	

	pkt_len = buf_len ;

	nRet = m_Port.AsyncTxRx(pRequest, &Response, pkt_len, 3000, FALSE);

	if (nRet != RX_ACK || Response.cmd_code != DIAG_SUBSYS_CMD_F)
	{
		AfxMessageBox("Create File was Failed!", MB_ICONWARNING);
	}

	else if (Response.efs2_rsp.put_deprecated.diag_errno == ENOERR)
	{
		
	}
	*/

	cf.Close();
	delete(pbuf);
	return;
}

