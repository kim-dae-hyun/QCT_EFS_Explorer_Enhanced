
// EFSExplorer2Doc.cpp : CEFSExplorer2Doc 클래스의 구현
//

#include "stdafx.h"
// SHARED_HANDLERS는 미리 보기, 축소판 그림 및 검색 필터 처리기를 구현하는 ATL 프로젝트에서 정의할 수 있으며
// 해당 프로젝트와 문서 코드를 공유하도록 해 줍니다.
#ifndef SHARED_HANDLERS
#include "EFSExplorer2.h"
#endif

#include "EFSExplorer2Doc.h"


#include <propkey.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

#include "..\Communication\EnumSerial.h"
#include "..\Communication\Port.h"
#include "..\Communication\Diagpkt.h"
#include "..\Communication\Fs_fcntl.h"

extern CPort	m_Port;
extern diag_req_type	Request;
extern diag_rsp_type	Response;

#include "MainFrm.h"
#define  DINAMIC_SELECT_FS ((CMainFrame*)AfxGetMainWnd())->bFS_efs_modem ? DIAG_SUBSYS_FS_MODEM : DIAG_SUBSYS_FS_ALTERNATE

// CEFSExplorer2Doc

IMPLEMENT_DYNCREATE(CEFSExplorer2Doc, CDocument)

BEGIN_MESSAGE_MAP(CEFSExplorer2Doc, CDocument)
	ON_COMMAND(ID_COPY_FULL_PATH, &CEFSExplorer2Doc::OnCopyFullPath)
END_MESSAGE_MAP()


// CEFSExplorer2Doc 생성/소멸

CEFSExplorer2Doc::CEFSExplorer2Doc()
{
	// TODO: 여기에 일회성 생성 코드를 추가합니다.
	//buffer = new unsigned char[0xFFFF];
	buf_len = 0;
	buffer = NULL;
}

CEFSExplorer2Doc::~CEFSExplorer2Doc()
{
	if (buffer)
	{
		delete[]buffer;
		buffer = NULL;
	}
}

BOOL CEFSExplorer2Doc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;

	// TODO: 여기에 재초기화 코드를 추가합니다.
	// SDI 문서는 이 문서를 다시 사용합니다.

	return TRUE;
}




// CEFSExplorer2Doc serialization

void CEFSExplorer2Doc::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
		// TODO: 여기에 저장 코드를 추가합니다.
	}
	else
	{
		// TODO: 여기에 로딩 코드를 추가합니다.
	}
}

#ifdef SHARED_HANDLERS

// 축소판 그림을 지원합니다.
void CEFSExplorer2Doc::OnDrawThumbnail(CDC& dc, LPRECT lprcBounds)
{
	// 문서의 데이터를 그리려면 이 코드를 수정하십시오.
	dc.FillSolidRect(lprcBounds, RGB(255, 255, 255));

	CString strText = _T("TODO: implement thumbnail drawing here");
	LOGFONT lf;

	CFont* pDefaultGUIFont = CFont::FromHandle((HFONT) GetStockObject(DEFAULT_GUI_FONT));
	pDefaultGUIFont->GetLogFont(&lf);
	lf.lfHeight = 36;

	CFont fontDraw;
	fontDraw.CreateFontIndirect(&lf);

	CFont* pOldFont = dc.SelectObject(&fontDraw);
	dc.DrawText(strText, lprcBounds, DT_CENTER | DT_WORDBREAK);
	dc.SelectObject(pOldFont);
}

// 검색 처리기를 지원합니다.
void CEFSExplorer2Doc::InitializeSearchContent()
{
	CString strSearchContent;
	// 문서의 데이터에서 검색 콘텐츠를 설정합니다.
	// 콘텐츠 부분은 ";"로 구분되어야 합니다.

	// 예: strSearchContent = _T("point;rectangle;circle;ole object;");
	SetSearchContent(strSearchContent);
}

void CEFSExplorer2Doc::SetSearchContent(const CString& value)
{
	if (value.IsEmpty())
	{
		RemoveChunk(PKEY_Search_Contents.fmtid, PKEY_Search_Contents.pid);
	}
	else
	{
		CMFCFilterChunkValueImpl *pChunk = NULL;
		ATLTRY(pChunk = new CMFCFilterChunkValueImpl);
		if (pChunk != NULL)
		{
			pChunk->SetTextValue(PKEY_Search_Contents, value, CHUNK_TEXT);
			SetChunkValue(pChunk);
		}
	}
}

#endif // SHARED_HANDLERS

// CEFSExplorer2Doc 진단

#ifdef _DEBUG
void CEFSExplorer2Doc::AssertValid() const
{
	CDocument::AssertValid();
}

void CEFSExplorer2Doc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG


// CEFSExplorer2Doc 명령


void CEFSExplorer2Doc::FileSave()
{
	int seq_num = 0;
	int nRet = 0;
	int pkt_len;
	uint32 fd;
	uint32 offset;
	int32 bytes_left;
	int32 req_write_len;
	if (!m_Port.m_SerialComm.GetOpenFlag())
	{
		m_Port.m_SerialComm.DispError();
		return;
	}
	if (CStrOpenedPath.IsEmpty())
	{
		AfxMessageBox("First Open File and Modify it");
		return;
	}
	
	fd = OpenFileHander(CStrOpenedPath, O_WRONLY);
	if (fd == -1)
		return;

	offset = 0;
	bytes_left = buf_len;

	Request.efs2_req.hdr.command_code = DIAG_SUBSYS_CMD_F;
	Request.efs2_req.hdr.subsys_id = DINAMIC_SELECT_FS;
	Request.efs2_req.hdr.subsys_cmd_code = EFS2_DIAG_WRITE;
	Request.efs2_req.write.fd = fd;

	do {
		Request.efs2_req.write.offset = offset;
		req_write_len = (bytes_left > FS_DIAG_MAX_WRITE_REQ) ? FS_DIAG_MAX_WRITE_REQ : bytes_left;
		
		memcpy(Request.efs2_req.write.data, buffer+ offset, req_write_len);
		pkt_len = req_write_len + FPOS(efs2_diag_write_req_type, data);

		nRet = m_Port.AsyncTxRx(&Request, &Response, pkt_len, 1000, FALSE);

		if (nRet != RX_ACK || Response.cmd_code != DIAG_SUBSYS_CMD_F)
		{
		//	AfxMessageBox("Receive Packet Fail");
			break;
		}
		if (Response.efs2_rsp.write.diag_errno != NOERROR || Response.efs2_rsp.write.bytes_written == -1)
		{
			break;
		}

		offset += Response.efs2_rsp.write.bytes_written;
		bytes_left = buf_len - offset;

	} while (bytes_left > 0);

	CloseFileHandle(fd);

#if 0
	Request.fs_op.header.cmd_code = DIAG_FS_OP_F;
	Request.fs_op.header.op = FS_DIAG_WRITE_FILE;
	StrCpy(Request.fs_op.fwrite.filename.file, CStrOpenedPath);
	Request.fs_op.fwrite.filename.len = strlen(Request.fs_op.fwrite.filename.file) + 1;
	Request.fs_op.fwrite.truncate = 1;
	Request.fs_op.fwrite.file_size = buf_len;
	
	Request.fs_op.fwrite.seq_num = seq_num;

	fs_diag_data_block* block = (fs_diag_data_block *)((&Request.fs_op.fwrite.filename.file[0]) + Request.fs_op.fwrite.filename.len);

	if (FS_DIAG_MAX_FILENAME_SIZE - Request.fs_op.fwrite.filename.len > buf_len)
	{
		block->len = buf_len;
		Request.fs_op.fwrite.more = 0;
	}
	else
	{
		block->len = FS_DIAG_MAX_FILENAME_SIZE - Request.fs_op.fwrite.filename.len;
		Request.fs_op.fwrite.more = 1;
	}
	memcpy(block->data, buffer, block->len);
	sent_size = block->len;


	pkt_len = sizeof(fs_diag_write_first_req_type) + Request.fs_op.fwrite.filename.len - sizeof(Request.fs_op.fwrite.filename.file) + +block->len + sizeof(block->len);


	memset(&Response, 0x00, sizeof(diag_rsp_type));

	nRet = m_Port.AsyncTxRx(&Request, &Response, pkt_len, 1000, FALSE);

	if (nRet != RX_ACK || Response.cmd_code != DIAG_FS_OP_F)
	{
		AfxMessageBox("Receive Packet Fail");
		return;
	}

	if (Response.fs_op.header.status != EFS1_OKAY_S)
	{
		AfxMessageBox("File Write Fail");
		return;
	}
	
	if (Request.fs_op.fwrite.more)
	{

		do {
			seq_num++;
			Request.fs_op.nwrite.seq_num = seq_num;

			if (buf_len - sent_size > FS_DIAG_MAX_BLOCK_SIZE_BYTES)
			{
				Request.fs_op.nwrite.block.len = FS_DIAG_MAX_BLOCK_SIZE_BYTES;
				Request.fs_op.nwrite.more = 1;
			}
			else
			{
				Request.fs_op.nwrite.block.len = buf_len - sent_size;
				Request.fs_op.nwrite.more = 0;
			}

			memcpy(Request.fs_op.nwrite.block.data, buffer + sent_size, Request.fs_op.nwrite.block.len);
			sent_size += Request.fs_op.nwrite.block.len;

			pkt_len = sizeof(fs_diag_write_next_req_type) + Request.fs_op.nwrite.block.len - sizeof(Request.fs_op.nwrite.block.data);


			memset(&Response, 0x00, sizeof(diag_rsp_type));

			nRet = m_Port.AsyncTxRx(&Request, &Response, pkt_len, 1000, FALSE);

			if (nRet != RX_ACK || Response.cmd_code != DIAG_FS_OP_F)
			{
				AfxMessageBox("Receive Packet Fail");
				return;
			}

			if (Response.fs_op.header.status != EFS1_OKAY_S)
			{
				AfxMessageBox("File Write Fail");
				return;
			}
		} while (Request.fs_op.nwrite.more);
	}
#endif
}


void CEFSExplorer2Doc::CloseFileHandle(int fd)
{
	int nRet;
	Request.efs2_req.hdr.command_code = DIAG_SUBSYS_CMD_F;
	Request.efs2_req.hdr.subsys_id = DINAMIC_SELECT_FS;
	Request.efs2_req.hdr.subsys_cmd_code = EFS2_DIAG_CLOSE;
	Request.efs2_req.close.fd = fd;
	int pkt_len = sizeof(efs2_diag_close_req_type);
	nRet = m_Port.AsyncTxRx(&Request, &Response, pkt_len, 1000, FALSE);
}


unsigned int CEFSExplorer2Doc::OpenFileHander(CString CurPath, unsigned int oflag)
{
	int nRet;
	Request.efs2_req.hdr.command_code = DIAG_SUBSYS_CMD_F;
	Request.efs2_req.hdr.subsys_id = DINAMIC_SELECT_FS;
	Request.efs2_req.hdr.subsys_cmd_code = EFS2_DIAG_OPEN;
	StrCpy(Request.efs2_req.open.path, CurPath);
	Request.efs2_req.open.oflag = oflag;
	Request.efs2_req.open.mode = oflag;
	int pkt_len = FPOS(efs2_diag_open_req_type, path) + CurPath.GetLength()+1; // sizeof(efs2_diag_open_req_type);
	memset(&Response, 0x00, sizeof(diag_rsp_type));

	nRet = m_Port.AsyncTxRx(&Request, &Response, pkt_len, 1000, FALSE);

	if (nRet != RX_ACK || Response.cmd_code != DIAG_SUBSYS_CMD_F)
	{
		AfxMessageBox("Receive Packet Fail");
		return -1;
	}

	if (Response.efs2_rsp.open.diag_errno != ENOERR)
	{
		AfxMessageBox("Open Dir was failed");
		return -1;
	}

	return Response.efs2_rsp.open.fd;
}



void CEFSExplorer2Doc::OnCopyFullPath()
{
	HGLOBAL hGlobal = GlobalAlloc(GHND | GMEM_SHARE, (lstrlen(CStrOpenedPath) + 1) * sizeof(TCHAR));
	PSTR pGlobal = (PSTR)GlobalLock(hGlobal);
	lstrcpy(pGlobal, TEXT(CStrOpenedPath));
	GlobalUnlock(hGlobal);

	OpenClipboard(NULL);
	EmptyClipboard();
	SetClipboardData(CF_TEXT, hGlobal);
	CloseClipboard();
    GlobalFree(hGlobal);
	
}
