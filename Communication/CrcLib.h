#ifndef  __CRCLIB_H__
#define   __CRCLIB_H__

#ifndef MAX_BUF_SIZE
#define MAX_BUF_SIZE		4096
#endif

extern WORD crc_table[256];
/////////////////////////////////////////////////////////////////////////////

class CCRCLIB
{

// Attributes
public:
	CCRCLIB();
	
	int		m_nTxLen	: 12;
	int		m_nRxLen  : 12;
	BYTE	m_pTxBuf[MAX_BUF_SIZE];
	BYTE	m_pRxData[MAX_BUF_SIZE];
	
// Operations
public:
	WORD ComputeCRC(WORD x_crc, BYTE x_byte) 
		{ return (x_crc>>8) ^ crc_table[(x_crc ^ x_byte) & 0x00FF]; }
	BOOL CheckByte(BYTE *result, BYTE chk_byte);
	void ComputeTxCRC(BYTE *tx_byte, int tx_len);
	BOOL ComputeRxCRC(BYTE *buf, int len);

public:
	virtual ~CCRCLIB();
};

/////////////////////////////////////////////////////////////////////////////
#endif