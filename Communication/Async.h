#ifndef  __ASYNC_H__
#define  __ASYNC_H__
// Async.h : header file
//

#define CRC_SEED           0xFFFF
#define CRC_END            0xF0B8

#define	ESC_ASYNC			0x7d	/* Escapes special chars (0x7d, 0x7e) */
#define	FLAG_ASYNC			0x7e	/* Ends each frame */
#define	ESC_COMPL			0x20	/* XORed with special chars in data */

#define MAX_BUF_SIZE		4096

extern WORD crc_table[256];
/////////////////////////////////////////////////////////////////////////////
// CAsync command target

class CAsync : public CCmdTarget
{
	DECLARE_DYNCREATE(CAsync)

// Attributes
public:
	CAsync();
	
	int		m_nTxLen;
	int		m_nRxLen;
	BYTE	m_pTxBuf[MAX_BUF_SIZE];
	BYTE	m_pRxData[MAX_BUF_SIZE];
	
// Operations
public:
	WORD ComputeCRC(WORD x_crc, BYTE x_byte) 
		{ return (x_crc>>8) ^ crc_table[(x_crc ^ x_byte) & 0x00FF]; }
	BOOL CheckByte(BYTE *result, BYTE chk_byte);
	void ComputeTxCRC(BYTE *tx_byte, int tx_len);
	BOOL ComputeRxCRC(BYTE *buf, int len);

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CAsync)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CAsync();

protected:


	// Generated message map functions
	//{{AFX_MSG(CAsync)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
#endif