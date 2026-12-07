
// EFSExplorer2Doc.h : CEFSExplorer2Doc 클래스의 인터페이스
//


#pragma once


class CEFSExplorer2Doc : public CDocument
{
protected: // serialization에서만 만들어집니다.
	CEFSExplorer2Doc();
	DECLARE_DYNCREATE(CEFSExplorer2Doc)

// 특성입니다.
public:

// 작업입니다.
public:

// 재정의입니다.
public:
	virtual BOOL OnNewDocument();
	virtual void Serialize(CArchive& ar);
#ifdef SHARED_HANDLERS
	virtual void InitializeSearchContent();
	virtual void OnDrawThumbnail(CDC& dc, LPRECT lprcBounds);
#endif // SHARED_HANDLERS

// 구현입니다.
public:
	virtual ~CEFSExplorer2Doc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:
// 생성된 메시지 맵 함수
protected:
	DECLARE_MESSAGE_MAP()

#ifdef SHARED_HANDLERS
	// 검색 처리기에 대한 검색 콘텐츠를 설정하는 도우미 함수
	void SetSearchContent(const CString& value);
#endif // SHARED_HANDLERS
public:
	unsigned char *buffer;
	int buf_len;
	CString CStrSelPath;
	CString CStrOpenedPath;
	int SelType;
//	afx_msg void OnFileSave();
	void FileSave();
	afx_msg void OnFileOpen();

	afx_msg void OnFileNew();

	void CloseFileHandle(int fd);
	unsigned int OpenFileHander(CString CurPath, unsigned int oflag);
	afx_msg void OnCopyFullPath();
};
