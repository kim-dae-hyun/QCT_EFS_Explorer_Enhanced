#if !defined(AFX_PACKETPROCESS_H__CEC8223D_4CB8_4498_9891_C838461E6F13__INCLUDED_)
#define AFX_PACKETPROCESS_H__CEC8223D_4CB8_4498_9891_C838461E6F13__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PacketProcess.h : header file
//
#include "Port.h"

#include "api.h"

/*---------------------------------------------------------------------------
                         STANDARD TYPES
---------------------------------------------------------------------------*/

//typedef  unsigned char  byte;        /* Unsigned 8  bit value type. */
//typedef  WORD			word;        /* Unsigned 16 bit value type. */
//typedef  unsigned long  dword;       /* Unsigned 32 bit value type. */
 
//typedef  signed char	int1;        /* Signed 8  bit value type. */
//typedef  short int		int2;        /* Signed 16 bit value type. */
//typedef  int			int4;        /* Signed 32 bit value type. */
//typedef  signed char	INT1;        /* Signed 8  bit value type. */
//typedef  short int		INT2;        /* Signed 16 bit value type. */
//typedef  int			INT4;        /* Signed 32 bit value type. */

//typedef  byte           boolean;     /* Boolean value type. */
//typedef  __int64			QWORD;		 /* Unsigned 64 bit value type. */
//typedef  __int64			qword;		 /* Unsigned 64 bit value type. */

#define SIGN 0x100
#define ZERO 0x200

// Constants for Min conversion routines
#define PREFIX_MASK		0x00FFC000
#define PREFIX_SHIFT	14
#define THOUSANDS_MASK	0x00003C00
#define THOUSANDS_SHIFT	10
#define LAST_3_MASK		0x000003FF
#define LAST_3_SHIFT	0


/////////////////////////////////////////////////////////////////////////////
// CPacketProcess view

class CPacketProcess : public CWnd
{
	DECLARE_DYNCREATE(CPacketProcess)

// Attributes
public:
	CPacketProcess();           // protected constructor used by dynamic creation
	virtual ~CPacketProcess();

// Operations
public:
	BOOL EnableNVPoke();

	diag_req_type Request;			
	diag_rsp_type Response;
	short	GetStatus(void);
	short	GetState(void);
	short	GetVersionNo(void);
	BOOL	SendSPC(BYTE *pbySPC);
	BOOL	NVRead(nv_items_enum_type Item, nv_item_type *Data);
	BOOL	NVWrite(nv_items_enum_type Item, nv_item_type *Data);
	BOOL	NVPeek(WORD wAddress, BYTE* pbySPC);
	BOOL	SetTaParm(WORD wWide, BOOL bDraw_neighs);
	BOOL	GetMessage(WORD wLevel);
	BOOL	SetModeOffline(BYTE Mode);
	int		ModeReset(void);
	BOOL	Dload_F(void);

	BOOL	ResetMarkov(void);
	BOOL	ResetParm(void);

	BOOL	ActKeyLock(BYTE LockCommand);
	BOOL	ActKey(BYTE Key, BOOL Hold);

	BOOL	GetDipSwitch(void);
	BOOL	SetDipSwitch(WORD wMask);

	BOOL	GetMarkovStatistics(void);

	BOOL	ActDial(char *key_char, WORD wOption);
	BOOL	ActDialEnd(void);

	BOOL	GetTimeStamp(void);

	BOOL	ActDloadNoop(void);

	BOOL	DloadModeCheck(void);	

	// DOS DM의 dm_stat.c 의 함수들 
	BYTE*	EIA553Decode(WORD number, BYTE *num_str);	
	WORD	EIA553Encode(BYTE *num_str);
	BOOL	MINToStr(DWORD min1, WORD  min2, char *num_string);	
	void	MCCToStr(WORD MCC, BYTE* num_string);
	void	MNCToStr(WORD number, BYTE* num_str);
	// DOS DM clk.c 의 함수들 
	void	clk_fmt(DWORD secs, char* buf_ptr);
	void	clk_secs_to_julian(DWORD secs, clk_julian_type *julian_ptr);
	dword	clk_julian_to_secs(clk_julian_type *julian_ptr);
	dword	clk_ulmul(dword x, dword y) ;
	// DOS DM dm_qw.c 의 함수 
	DWORD	qw_lo(__int64 qw);
	// DOS DM dm_misc.c의 함수 
	void	word_to_dec(WORD val, char buff[], int len, char pad);
	DWORD	div4x2(DWORD dividend, WORD divisor, WORD *rem_ptr);

	int		ModeOffline_D(void);

	short	Diag_Esn_Pck();

	//Packet 통신 기본 함수
	short	Change_DM();
	BOOL	Comport_Open(short nPort);
	void	Comport_Close();

	//PRL 관련 함수 추가
	BOOL WritePrlFile_MSM3000(int Nam, FILE *fptr, int PRLListSize);
	BOOL WritePrlFile(int Nam, FILE *fptr, int PRLListSize);
	BOOL ReadPrlFile(int PrlNam, FILE *fptr);
	BOOL UnLockWrongBossCode();
	BOOL UnLockBossCode();
	DWORD ConvertJulianTime2DWORD();
	void ConvertDWORD2JulianTime(DWORD dwTime, WORD* pYear, BYTE* pMonth, BYTE* pDay, BYTE* pDayOfWeek, BYTE* pHour, BYTE* pMinute, BYTE* pSecond);
	BOOL NVPoke(word address, byte data, byte length);
	void DeScramble_Passwd(unsigned char passwd_num, unsigned char *passwd);
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPacketProcess)
	//}}AFX_VIRTUAL

// Implementation


	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPacketProcess)
	protected:
//	virtual void OnDraw(CDC* pDC);      // overridden to draw this view
	//}}AFX_VIRTUAL

protected:
	// Generated message map functions
	//{{AFX_MSG(CPacketProcess)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()


private:
	BOOL		m_bLocked;
	// Generated message map functions
	//{{AFX_MSG(CPacketProcess)
	//}}AFX_MSG

};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PACKETPROCESS_H__CEC8223D_4CB8_4498_9891_C838461E6F13__INCLUDED_)
