#if !defined(AFX_PORT_H__BE63E0A1_DA98_4665_9C60_DBC802863DDD__INCLUDED_)
#define AFX_PORT_H__BE63E0A1_DA98_4665_9C60_DBC802863DDD__INCLUDED_
#include "Comdef.h"
#include "LGComm.h"
class CPort
{
public:
	CPort();
	virtual ~CPort();

public:
	CLGComm		m_SerialComm;
public:
	bool PortOpen(int nPort);
	void PortClose();
	
	UINT AsyncTxRx(diag_req_type *pReq, diag_rsp_type* pRsp, int nTxLen, int nWait = 1000, bool bDispatchMsg = TRUE);
	int SPCWrite();
	BOOL SPCWriteProc();
};
#endif // !defined(AFX_PORT_H__BE63E0A1_DA98_4665_9C60_DBC802863DDD__INCLUDED_)
