/*===========================================================================

                           EDIT HISTORY FOR FILE
when       who     what, where, why
--------   ---     ----------------------------------------------------------
2002.05.05 Joe     DLOAD_NOOP 추가 
2002.05.25 sandman WritePrlFile_MSM3000,WritePrlFile 함수를 SKT의 PRL Write방식으로 수정 
===============================================================================*/


// PacketProcess.cpp : implementation file
//

#include "stdafx.h"

#include "PacketProcess.h"
#include "ERROR_DEF.h"
//#include <direct.h>
#include "api.h" //julian_type
#include "2dload.h" //julian_type
//--KCH


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/*#############################################################



						Define                                             



#############################################################*/

// 통신모듈의 객체 선언
extern CPort			m_Port;

//Define
#define		MAX_RETRY			3	//Packet Comm 통신 Retry 횟수
#define		NV_SEC_CODE_SIZE	6	//SPC Code Size



/* IMPORTANT NOTE: This module is only valid for dates and times occurring
   from 6 Jan 1988, 00:00:00 to 28 Feb 2100, 23:59:59. This is due to the
   fact that this module assumes that all years evenly divisible by 4 are
   leap years. Unfortunately, century years (e.g., 1900, 2000, 2100) must
   also be evenly divisible by 400 in order to be leap years, and so the
   year 2100 does not qualify as a leap year. */

#define  BASE_YEAR  1980  /* This is the year upon which all values used
                             by the Clock Services are based. */

/* ANOTHER IMPORTANT NOTE:  The user base day is Jan 6 1980 but the internal
   base date is Jan 1 1980 to simplify calcuations */

#define  CLK_OFFSET_MS 432000000L /* Number of milliseconds between internal
                                    base date of 1 Jan 1980 00:00:00 and user
                                    base date of 6 Jan 1980 00:00:00. */

//#define  CLK_OFFSET_S 432000      /* Number of seconds between internal 
                                    //base date of 1 Jan 1980 00:00:00 and
                                    //user base date of 6 Jan 1980 00:00:00 */
#define  KOREAN_HOUR_OFFSET 9     



#define  QUAD_YEAR  (366+(3*365))  /* This is the number of days in a
                                      leap year set. A leap year set 
                                      includes 1 leap year, and 3 normal
                                      years. */






/////////////////////////////////////////////////////////////////////////////
// CPacketProcess

IMPLEMENT_DYNCREATE(CPacketProcess, CWnd)

CPacketProcess::CPacketProcess()
{
}

CPacketProcess::~CPacketProcess()
{
}


BEGIN_MESSAGE_MAP(CPacketProcess, CWnd)
	//{{AFX_MSG_MAP(CPacketProcess)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// CPacketProcess diagnostics

#ifdef _DEBUG
void CPacketProcess::AssertValid() const
{
	CWnd::AssertValid();
}

void CPacketProcess::Dump(CDumpContext& dc) const
{
	CWnd::Dump(dc);
}
#endif //_DEBUG



/*#############################################################



			Packet통신 기본 함수



#############################################################*/

// ComPort Open

BOOL CPacketProcess::Comport_Open(short nPort){
	return m_Port.m_SerialComm.SetComPort((COMM_PORT) nPort);
}

// ComPort Close

void CPacketProcess::Comport_Close(){
	m_Port.m_SerialComm.CommClose();
}

// Change DM

short CPacketProcess::Change_DM(){
	char	szBuff[20];
	int	nRet;

	sprintf_s(szBuff, "%s%c", "AT$LGDMGO", 0x0d);

//	if(m_Port.m_bUSB)
//	{
//		m_Port.m_USBComm.WriteToPipe(szBuff,strlen(szBuff));
//	}
//	else
//	{

		m_Port.m_SerialComm.SetComBaudRate(19200);

		m_Port.m_SerialComm.SioSendS(szBuff, strlen(szBuff));
		Sleep(1000);

		m_Port.m_SerialComm.SetComBaudRate(115200);

		m_Port.m_SerialComm.SioSendS(szBuff, strlen(szBuff));
		Sleep(1000);
		
		m_Port.m_SerialComm.SetComBaudRate(38400);
//	}

	//김찬홍 임시 막음
	///*
	Request.esn.cmd_code = DIAG_ESN_F;

	//for (int i = 0 ; i < 10; i++)
	for (int i = 0 ; i < 1; i++)
	{
		nRet = m_Port.AsyncTxRx(&Request, &Response, (int)sizeof(diag_esn_req_type), 800, false);

		TRACE("nRet is %d\n", nRet);
		if (nRet != RX_OVER_TIME_ERR)
		{
			m_Port.m_SerialComm.SetComBaudRate(38400);
			return nRet;
		}
	}

	// EFS Command 번호가 폰마다 틀리므로 (92 or 89) 어떤 번호가 맞는지를 
	// 간단히 EFS 명령을 날림으로 찾아낸다.
	//g_realFS_OP = 89;
	
	return nRet; //*/
	//return 1;
}

short CPacketProcess::Diag_Esn_Pck(){
	int nRet;
	Request.esn.cmd_code = DIAG_ESN_F;
	nRet = m_Port.AsyncTxRx(&Request,  &Response, (int)sizeof(diag_esn_req_type), 1500, false);
	return nRet;
}



/*#############################################################



			Packet통신 수행 함수



#############################################################*/

// DIAG_STATUS_F Packet

short CPacketProcess::GetStatus(void){
	int nRet;

	Request.stat.cmd_code = DIAG_STATUS_F;
	nRet = m_Port.AsyncTxRx(&Request, &Response, (int)sizeof(diag_status_req_type), 3500, false);
	
	return nRet;
}


// DIAG_STATE_F Packet

short CPacketProcess::GetState(void){
	int nRet;

	Request.state_req.cmd_code = DIAG_STATE_F;
	nRet = m_Port.AsyncTxRx(&Request, &Response, (int)sizeof(diag_state_req_type), 1500, false);

	return nRet;
}

// DIAG_VERNO_F Packet

short CPacketProcess::GetVersionNo(void){
	int nRet;
	Request.verno.cmd_code = DIAG_VERNO_F;
	nRet = m_Port.AsyncTxRx(&Request, &Response, (int)sizeof(diag_verno_req_type), 1500, false);
	
	return nRet;
}

// DIAG_SPC_F

BOOL CPacketProcess::SendSPC(BYTE *pbySPC)
{
	int nRet;
	BYTE	bySPCValue[7] = {0,};

	memcpy(bySPCValue, pbySPC, 6);
	Request.spc_req.cmd_code = DIAG_SPC_F;

	for(int i=0; i<NV_SEC_CODE_SIZE ;i++)
		Request.spc_req.sec_code.digits[i] = bySPCValue[i];

	nRet = m_Port.AsyncTxRx(&Request, &Response, (int)sizeof(diag_spc_req_type), 1500, false);

	if(Response.spc_rsp.cmd_code != DIAG_SPC_F || !Response.spc_rsp.sec_code_ok)
		return FALSE;

	if(nRet == RX_ACK)
		return TRUE;

	return FALSE;
}

// DIAG_NV_READ_F Packet

BOOL CPacketProcess::NVRead(nv_items_enum_type Item, nv_item_type *Data){
	int nRet;
	
	//Nam 값 있는 아이템 Nam 값 셋팅

	if(Item == NV_IMSI_MCC_I) // Mobile Country Code
		Request.nv_read.item_data.imsi_mcc.nam = 0;
	if(Item == NV_IMSI_11_12_I)	// Internation Mobile Code
		Request.nv_read.item_data.imsi_11_12.nam = 0;
	if(Item == NV_MOB_TERM_HOME_I)
		Request.nv_read.item_data.mob_term_home.nam = 0;
	if(Item == NV_MOB_TERM_FOR_SID_I)
		Request.nv_read.item_data.mob_term_for_sid.nam = 0;
	if(Item == NV_MOB_TERM_FOR_NID_I)
		Request.nv_read.item_data.mob_term_for_nid.nam = 0;

	//Packet 정의

	memset(&Request, 0,  sizeof(diag_req_pkt_type));
	Request.nv_read.item = Item;
	Request.nv_read.cmd_code = DIAG_NV_READ_F;

	//Packet 송신
	nRet = m_Port.AsyncTxRx(&Request, &Response, (int)sizeof(diag_nv_read_req_type), 1500, false);

	if(Response.cmd_code != DIAG_NV_READ_F)
		return FALSE;
	
	if (nRet == RX_ACK)
		return TRUE;

	return FALSE;
}

// DIAG_NV_WRITE_F Packet

BOOL CPacketProcess::NVWrite(nv_items_enum_type Item, nv_item_type *Data){
	int nRet;
	BOOL	rv = TRUE;

	memset(&Request, 0, sizeof(diag_req_pkt_type));
	Request.nv_write.cmd_code = DIAG_NV_WRITE_F;
	Request.nv_write.item = Item;

	switch(Item){
	case NV_CONT_KEY_DTMF_I :
		Request.nv_write.item_data.cont_key_dtmf = Data->cont_key_dtmf;
		break;
	
	case NV_AUTO_ANSWER_I :
		Request.nv_write.item_data.auto_answer.enable = Data->auto_answer.enable;
		Request.nv_write.item_data.auto_answer.rings = Data->auto_answer.rings;
		break;

	case NV_AUTO_REDIAL_I :
		Request.nv_write.item_data.auto_redial.enable = Data->auto_redial.enable;
		Request.nv_write.item_data.auto_redial.rings = Data->auto_redial.rings;
		break;	
	}

	//Packet 송신
	nRet = m_Port.AsyncTxRx(&Request, &Response, (int)sizeof(diag_nv_write_req_type), 1500, false);

	if(Response.cmd_code != DIAG_NV_WRITE_F) {
		return FALSE;
	}
	if(Response.nv_write.nv_stat != NV_DONE_S) {
		return FALSE;
	}

	return TRUE;
}

// DIAG_NV_PEEK_F

BOOL CPacketProcess::NVPeek(WORD wAddress, BYTE* pbySPC){
	int nRet;

	Request.nv_peek.cmd_code = DIAG_NV_PEEK_F;   
	Request.nv_peek.address =  wAddress ;  
	Request.nv_peek.length = 6;			// peek length is 6byte...

	//Packet 송신
	nRet = m_Port.AsyncTxRx(&Request, &Response, (int)sizeof(diag_nv_peek_req_type), 1500, false);

	if(Response.cmd_code != DIAG_NV_PEEK_F) {
		return FALSE;
	}

	memcpy(pbySPC, &Response.nv_peek.peeknv.mem, 6);

	return TRUE;
}

// DIAG_TA_PARM_F Packet

BOOL CPacketProcess::SetTaParm(WORD wWide, BOOL bDraw_neighs)
{
	int nRet;

	Request.ta_parm.cmd_code = DIAG_TA_PARM_F;
	Request.ta_parm.set_mask = bDraw_neighs ? 0xF800 : 0xC0000;
	Request.ta_parm.win_siz = wWide * 2;

	//Packet 송신
	nRet = m_Port.AsyncTxRx(&Request, &Response, (int)sizeof(diag_ta_parm_req_type), 1500, false);

	if(Response.cmd_code != DIAG_TA_PARM_F) {
		return FALSE;
	}

	if (nRet == RX_ACK)
		return TRUE;

	return FALSE;
}


BOOL CPacketProcess::GetMessage(WORD wLevel)
{
	int nRet;

	Request.msg_req.cmd_code = DIAG_MSG_F;
    Request.msg_req.msg_level = wLevel;

	//Packet 송신
	nRet = m_Port.AsyncTxRx(&Request, &Response, (int)sizeof(diag_msg_req_type), 1500, false);

	if(Response.cmd_code != DIAG_MSG_F) {
		return FALSE;
	}

	if (nRet == RX_ACK)
		return TRUE;

	return FALSE;
}

/*#############################################################



                   PhoneControl 함수



#############################################################*/

// Mode offline

//typedef enum {
#define  MCC_ACQUISITION	0   /* Enter normal CDMA mode of operation */
#define  MCC_CONTINUE       1   /* Continue previous operation (quick reacquisition) */
#define  MCC_ENTER_OFFLINE  2   /* Enter offline CDMA mode of operation */
#define  MCC_ORIGINATION    3   /* Originate call in CDMA mode of operation */
//} mcc_entry_name_type;

//typedef enum {
#define  ACP_ACQUISITION              0 /* Enter normal Analog mode of operation   */
#define  ACP_CDMA_TO_ANALOG_HANDOFF   1 /* Digital to Analog handoff               */
#define  ACP_ORIGINATION              2 /* Originate Call in Analog System         */
#define  ACP_PAGE_rsp            3 /* Perform a Page response                 */
#define  ACP_VOICE_CHAN_ASSIGNMENT    4 /* Analog Voice channel assignment         */
#define  ACP_CONTINUE                 5 /* Continue Analog operation (no changes)  */
#define  ACP_ENTER_OFFLINE            6 /* Enter analog in OFFLINE mode            */
//} acp_entry_name_type;

BOOL CPacketProcess::SetModeOffline(BYTE Mode)
{
	int nRet;

	if(GetStatus()) {
		if( (Mode == MODE_OFFLINE_D_F && Response.stat.entry_reason == MCC_ENTER_OFFLINE) ||
			(Mode == MODE_OFFLINE_A_F && Response.stat.entry_reason == ACP_ENTER_OFFLINE) )
		return TRUE;
	}

	Request.cont.cmd_code = DIAG_CONTROL_F;
	Request.cont.mode = Mode;

	//Packet 송신
	nRet = m_Port.AsyncTxRx(&Request, &Response, (int)sizeof(diag_control_req_type), 1500, false);	
	
	if(Response.cmd_code != DIAG_CONTROL_F) 
		return FALSE;

	if (nRet == RX_ACK)
		return TRUE;

	return FALSE;
}

//Mode offline-d

int CPacketProcess::ModeOffline_D(void)
{
	int		nRet;

	bool	MODE_STATE = FALSE;
	int		cnt = 0;

	do {
		Request.cont.cmd_code = DIAG_CONTROL_F;
		Request.cont.mode = MODE_OFFLINE_D_F;

		//Packet 송신
		nRet = m_Port.AsyncTxRx(&Request, &Response, (int)sizeof(diag_control_req_type), 1500, false);	

		if(Response.cmd_code != DIAG_CONTROL_F) {
			return ERROR_MODEOFFLINED_RSPCMDCODE;
		}
		if (nRet != RX_ACK)
			return ERROR_MODEOFFLINED_NOTRXACK;

		Sleep(600);

		Request.stat.cmd_code = DIAG_STATUS_F ;

		//Packet 송신
		nRet = m_Port.AsyncTxRx(&Request, &Response, (int)sizeof(diag_status_req_type), 1500, false);	

		if( (Response.stat.rf_mode == 0 && Response.stat.entry_reason == 6) ||
			(Response.stat.rf_mode != 0 && Response.stat.entry_reason == 2)){// re_mode =0 Analog , 1= CDMA , 2=PCN  {
			MODE_STATE = TRUE;
		}
		else{
			MODE_STATE = FALSE;
		}

		if (cnt > 10/*5*/){
			return ERROR_MODEOFFLINED_OVERTIME;
		}
		cnt++;

	}while(MODE_STATE == FALSE) ;

	return PASS;
}

// Mode Reset 

int CPacketProcess::ModeReset(void)
{
	int nRet;

	if(!ModeOffline_D()){
	//	AfxMessageBox("Can't Change Mode Offline-d!");
	}
	
	Request.cont.cmd_code = DIAG_CONTROL_F;
    Request.cont.mode = MODE_RESET_F;

	//Packet 송신
	nRet = m_Port.AsyncTxRx(&Request, &Response, (int)sizeof(diag_control_req_type), 1500, false);	

	m_Port.PortClose();  //USB by kok 02.11.23

	if(Response.cmd_code != DIAG_CONTROL_F) {
		return ERROR_MODERESET_RSPCMDCODE;
	}
	if (nRet != RX_ACK)
		return ERROR_MODERESET_NOTRXACK;

	return PASS;
}

// Dload_F

BOOL CPacketProcess::Dload_F(void)
{
	int nRet;

	Request.cont.cmd_code = DIAG_DLOAD_F;
    
	//Packet 송신
	nRet = m_Port.AsyncTxRx(&Request, &Response, (int)sizeof(diag_dload_req_type), 20000, false);	

	if(Response.cmd_code != DIAG_DLOAD_F) {
		return FALSE;
	}
	if (nRet != RX_ACK)
		return FALSE;

	return TRUE;
}


// Reset Markov Statistics

BOOL CPacketProcess::ResetMarkov(void)
{
	int nRet;

	Request.logmask.cmd_code = DIAG_MARKOV_RESET_F;	// DOS DM에서 Why?
	
	//Packet 송신
	nRet = m_Port.AsyncTxRx(&Request, &Response, (int)sizeof(diag_markov_reset_req_type), 1500, false);	

	if(Response.m_reset.cmd_code != DIAG_MARKOV_RESET_F)
		return FALSE;

	if (nRet != RX_ACK)
		return FALSE;

	return TRUE;
}

// Parameter Values Reset

#define RESET	-1	//<<-- Win DM에서의 정의(Wind DM:TryLay2View.cpp)
					// RESET을 0xFF값을 입력하면 Packet Error가 발생한다. 
					// 그러나 -1값을 입력하면 Packet이 정상적으로 동작한다. 
					// 이유는 더 고민을 해 봐야할 문제임. 

BOOL CPacketProcess::ResetParm(void)
{
	int nRet;

	Request.parm_set.cmd_code	= DIAG_PARM_SET_F;
	Request.parm_set.parm_id	= RESET;
	Request.parm_set.parm_value = (DWORD)0;

	//Packet 송신
	nRet = m_Port.AsyncTxRx(&Request, &Response, (int)sizeof(diag_parm_set_req_type), 1500, false);	

	if(Response.parm_set.cmd_code != DIAG_PARM_SET_F)
		return FALSE;

	if (nRet != RX_ACK)
		return FALSE;

	return TRUE;
}


/*#############################################################



                   KeyPad 관련 함수



#############################################################*/

BOOL CPacketProcess::ActKeyLock(BYTE LockCommand)
{
	int nRet;

	if(LockCommand == HS_LOCK_F && m_bLocked)
		return TRUE;
	if(LockCommand == HS_REL_F && !m_bLocked)
		return TRUE;

	Request.hs_lock.cmd_code = DIAG_HS_LOCK_F;
	Request.hs_lock.lock  =  (WORD)LockCommand;

	//Packet 송신
	nRet = m_Port.AsyncTxRx(&Request, &Response, (int)sizeof(diag_hs_lock_req_type), 1500, false);	
	if (nRet != RX_ACK)
		return FALSE;

	if(Response.hs_lock.cmd_code != DIAG_HS_LOCK_F) 
		return FALSE;
	
	if(LockCommand == HS_LOCK_F)
		m_bLocked = TRUE;
	if(LockCommand == HS_REL_F)
		m_bLocked = FALSE;

	return TRUE;
}

BOOL CPacketProcess::ActKey(BYTE Key, BOOL Hold)
{
	int nRet;
	if(!m_bLocked)
		return TRUE;
	Sleep(100);
	Request.hs_key.cmd_code = DIAG_HS_KEY_F;
	Request.hs_key.hold     = Hold;
	Request.hs_key.key      = Key;

	//Packet 송신
	nRet = m_Port.AsyncTxRx(&Request, &Response, (int)sizeof(diag_hs_key_req_type), 1500, false);	
	if (nRet != RX_ACK)
		return FALSE;
	
	if(Response.hs_key.cmd_code != DIAG_HS_KEY_F) 
		return FALSE;

	return TRUE;
}

/*#############################################################



                   기타 패킷 통신 수행 함수



#############################################################*/

// Dip Swich 함수 


BOOL CPacketProcess::SetDipSwitch(WORD wMask)
{
	int nRet;
	Request.dipsw_req.cmd_code = DIAG_SET_DIPSW_F;
	Request.dipsw_req.switches = wMask;

	//Packet 송신
	nRet = m_Port.AsyncTxRx(&Request, &Response, (int)sizeof(diag_dipsw_req_type), 1500, false);	
	if (nRet != RX_ACK)
		return FALSE;

	if(Response.dipsw_rsp.cmd_code != DIAG_SET_DIPSW_F)
		return FALSE;

	return TRUE;
}

BOOL CPacketProcess::GetDipSwitch(void)
{
	int nRet;

	Request.dipsw_req.cmd_code = DIAG_GET_DIPSW_F;

	//Packet 송신
	nRet = m_Port.AsyncTxRx(&Request, &Response, (int)sizeof(diag_dipsw_req_type), 1500, false);	
	if (nRet != RX_ACK)
		return FALSE;

	if(Response.dipsw_rsp.cmd_code != DIAG_GET_DIPSW_F)
		return FALSE;

	return TRUE;
}

// Markov Statistics 관련 함수 

// Get Markov Statistics
BOOL CPacketProcess::GetMarkovStatistics(void)
{
	int nRet;

	Request.logmask.cmd_code = DIAG_MARKOV_F;	// DOS DM에서 Why?
	
	//Packet 송신
	nRet = m_Port.AsyncTxRx(&Request, &Response, (int)sizeof(diag_markov_req_type), 1500, false);	
	if (nRet != RX_ACK)
		return FALSE;

	if(Response.markov.cmd_code != DIAG_MARKOV_F)
		return FALSE;

	return TRUE;
}


BOOL CPacketProcess::ActDial(char *key_char, WORD wOption)
{
	int nRet;
	int	nLengthString;
	int i, j;
	
	Request.orig.cmd_code = DIAG_ORIG_F; /* The dial command code */
	Request.orig.so = wOption;           /* The dial option */

	nLengthString = strlen(key_char);    /* The length of the whole string */

	/* Fill in the digits array */
	for( i=0, j=0;i < nLengthString; i++ ) {
		if( isdigit( *key_char )) {
			Request.orig.dialed_digits[j] = *key_char;
			key_char++;           /* Move to next charater */
			j++;
		}
		else{
			key_char++;           /* Move to next charater */
		}
	}

	/* The digit count */
	Request.orig.cnt = (BYTE)j;

	//Packet 송신
	nRet = m_Port.AsyncTxRx(&Request, &Response, (int)sizeof(diag_orig_req_type), 1500, false);	
	if (nRet != RX_ACK)
		return FALSE;

	if(Response.orig.cmd_code != DIAG_ORIG_F)
		return FALSE;

	return TRUE;
}

BOOL CPacketProcess::ActDialEnd(void)
{
	int nRet;

	Request.end.cmd_code = DIAG_END_F;

	//Packet 송신
	nRet = m_Port.AsyncTxRx(&Request, &Response, (int)sizeof(diag_end_req_type), 1500, false);	
	if (nRet != RX_ACK)
		return FALSE;

	if(Response.end.cmd_code != DIAG_END_F)
		return FALSE;

	return TRUE;
}


// Get TimeStamp
BOOL CPacketProcess::GetTimeStamp(void)
{
	int nRet;

	Request.ts.cmd_code = DIAG_TS_F;

	//Packet 송신
	nRet = m_Port.AsyncTxRx(&Request, &Response, (int)sizeof(diag_ts_req_type), 1500, false);	
	if (nRet != RX_ACK)
		return FALSE;

	if(Response.ts.cmd_code != DIAG_TS_F)
		return FALSE;

	return TRUE;
}


// DLOAD_NOOP (Dload No Operration)
BOOL CPacketProcess::ActDloadNoop(void)
{
	int nRet;
	
	ZeroMemory(&Request, sizeof(Request));

	Request.ts.cmd_code = DLOAD_NOOP_F;

	//Packet 송신
	nRet = m_Port.AsyncTxRx(&Request, &Response, sizeof(diag_dload_noop_req_type), 1000, true);

	if (nRet != RX_ACK)
		return false;

	if(Response.ts.cmd_code != DLOAD_NOOP_F)
		return false;

	return true;
}


// DLOAD_NOOP (Dload No Operration)
BOOL CPacketProcess::DloadModeCheck(void)
{
	int nRet;
	
	ZeroMemory(&Request, sizeof(Request));

	Request.ts.cmd_code = CMD_VERREQ;

	//Packet 송신
	nRet = m_Port.AsyncTxRx(&Request, &Response, sizeof(diag_dload_noop_req_type), 1000, true);

	if (nRet != RX_ACK)
		return false;

	if(Response.ts.cmd_code != CMD_VERRSP)
		return false;

	return true;
}




/*#############################################################



                   기타



#############################################################*/

/*===========================================================================

FUNCTION EIA553Encode

DESCRIPTION
  This function takes a character string containing 3 decimal digits and
  encodes them per EIA/TIA-553 paragraph 2.3.1, step 1.  This encoding
  is as follows:
  1) The three digits are mapped into 10 bits by the following coding algorithm:
     a) Represent the 3 digit field as D D D WITH THE DIGIT 0 HAVING VALUE 10!
                                        1 2 3
     b) Compute 100D  + 10D  + D  - 111.
                   1      2    3
     c) Convert the result in step (b) to binary by a standard decimal-to-
        binary conversion.

DEPENDENCIES
  Assumes that the input string contains three valid decimal digits.

RETURN VALUE
  Returns the binary value.

===========================================================================*/

WORD CPacketProcess::EIA553Encode(BYTE *num_str)	// String of numbers to encode.
{
	WORD	rval;	// For function return.
	WORD	i;		// Loop index.
  
	//
	// For each decimal ASCII char, add in corresponding binary value (except
	// that zero gets a 10).
	//
	for(rval=0, i=0; i<3; i++) {
		if(num_str[i] == '0')
			rval = (rval * 10) + 10;
		else
			rval = (rval * 10) + (num_str[i] - '0');
	}
	rval -= 111;
	return(rval);
}

/*===========================================================================

FUNCTION EIA553Decode

DESCRIPTION
  This function, given a 3-digit portion of a Mobile Identification Number,
  converts it to a 3-character string by reversing the encoding specified
  by EIA/TIA-553 paragraph 2.3.1, step 1.  See eia_553_encode for a
  description of this encoding.

DEPENDENCIES
  Assumes that the input number is valid.

RETURN VALUE
  None.
  
===========================================================================*/

BYTE *CPacketProcess::EIA553Decode(WORD number,	// The number to decode.
						 BYTE *num_str)	// The string destination.
{
	int		ones_digit_is_nine;		// Whether number is XX9.
	int		tens_digit_is_nine;		// Whether number is X9X.
	int		hundreds_digit_is_nine;	// Whether number is 9XX.
	BYTE	cvt[5];

	//
	// Figure out whether the encoded number has any nines in it, and if so,
	// where.  That'll let us undo the bizarre zero encoding.  Any place
	// there's a nine in the encoded number indicates a zero in the
	// original value.
	//
	ones_digit_is_nine = ((number % 10) == 9);
	tens_digit_is_nine = (((number / 10) % 10) == 9);
	hundreds_digit_is_nine = ((number / 100) == 9);

	// Undo the last encoding step.  That's easy.
	number += 111;

	// Now adjust the number for the "nines" we found.
	if(ones_digit_is_nine)
		number -= 10;
	if(tens_digit_is_nine)
		number -= 100;
	if(hundreds_digit_is_nine)
		number -= 1000;

	// Now convert the result to character.
	sprintf_s((char *)cvt,5,"%03d", number);
	*num_str++ = cvt[0];
	*num_str++ = cvt[1];
	*num_str++ = cvt[2];

	return((BYTE *)num_str);
}

/*===========================================================================

FUNCTION MINToStr

DESCRIPTION
  This function takes a CAI-encoded Mobile Identification Number (encoded
  per EIA/TIA-553 section 2.3.1) and converts it to a character string
  phone number suitable for display, in the format "XXXYYYYYYY".
  See str_to_min for a description of the encoding.

DEPENDENCIES
  Uses bcd_to_binary.

RETURN VALUE
  Returns PASS if successful, FAIL if not.

SIDE EFFECTS
  None

===========================================================================*/

BOOL CPacketProcess::MINToStr(DWORD min1,	// MIN1, i.e., 7 digit phone number.
						WORD  min2,		// MIN2, i.e., area code.
//						BYTE *num_string)	// String to receive the number.
						char *num_string)	// String to receive the number. //qunam qunam
{
	int		bcd_to_binary[16] =
				{-1,  1,  2,  3,  4,  5,  6,  7,
				  8,  9,  0, -1, -1, -1, -1, -1};
	BYTE	*str_ptr;
	DWORD	last_3_digits;	// Last 3 digits of phone number.
	WORD	thousands;		// Thousands digit in last 4 digits.
	DWORD	prefix;			// Prefix.

	//str_ptr =  num_string;
	str_ptr =  (unsigned char *) num_string; //qunam qunam 

	prefix = (min1 & PREFIX_MASK) >> PREFIX_SHIFT;							// PREFIX_MASK : 0x00FFC000, 
																			// PREFIX_SHIFT :	14
	thousands = bcd_to_binary[(min1 & THOUSANDS_MASK) >> THOUSANDS_SHIFT];  // THOUSANDS_MASK :	0x00003C00, 
																			// THOUSANDS_SHIFT	: 10
	last_3_digits = (min1 & LAST_3_MASK) >> LAST_3_SHIFT;					// LAST_3_MASK : 0x000003FF, 
																			// LAST_3_SHIFT : 0

	if(min2 > 999)
		return FALSE;
	else if ((int)thousands < 0)
		return FALSE;
	else if (last_3_digits > 999)
		return FALSE;
	else {
		if(min2 != 0) {
			*str_ptr++ = '(';
			str_ptr = EIA553Decode((WORD) min2, str_ptr);
			*str_ptr++ = ')';
			*str_ptr++ = ' ';
		}
		if(min1 != 0) {
			str_ptr = EIA553Decode((WORD) prefix, str_ptr);
			*str_ptr++ = '-';
			*str_ptr++ = (BYTE)(thousands + '0');
			str_ptr = EIA553Decode((WORD)last_3_digits, str_ptr);
			*str_ptr = 0;
		}
	} // End else inputs are in range.

	return TRUE;
}

/*===========================================================================

FUNCTION MCCToStr

DESCRIPTION
  This function takes a CAI-encoded Mobile Country Code(See IS-95-A 6.3.1.3)
  and converts it to a character string suitable for display, 
  in the format "XXX".
  See str_to_min(dm_stat.c) for a description of the encoding.
  Uses bcd_to_binary.

DEPENDENCIES
  Uses bcd_to_binary.

RETURN VALUE
  Returns PASS if successful, FAIL if not.

SIDE EFFECTS
  None

===========================================================================*/

void CPacketProcess::MCCToStr(WORD MCC, 
					  BYTE *num_string)	//String to receive the number
{
	EIA553Decode(MCC, num_string);
}


/*===========================================================================

FUNCTION MNCToStr

DESCRIPTION
  This function takes a CAI-encoded Mobile Network Code( See IS-95-A 6.3.1.2)
  and converts it to a character string suitable for display, 
  in the format "XX".
  See str_to_mnc for a description of the encoding.

DEPENDENCIES
  Uses bcd_to_binary.

RETURN VALUE
  Returns PASS if successful, FAIL if not.

SIDE EFFECTS
  None

===========================================================================*/

void CPacketProcess::MNCToStr(WORD number,		// Encoded mnc
					  BYTE* num_str)	// String to receive the number
					  
{
	int		ones_digit_is_nine;		// Whether number is X9
	int		tens_digit_is_nine;		// Whether number is 9X
	BYTE	cvt[5];

	// Figure out whether the encoded number has any nines in it, and if so,
	// where.  That'll let us undo the bizarre zero encoding.  Any place
	// there's a nine in the encoded number indicates a zero in the
	// original value.
	ones_digit_is_nine = ((number % 10) == 9);
	tens_digit_is_nine = (((number / 10) % 10) == 9);

	// Undo the last encoding step.  That's easy.
	number += 11;
	
	//Now adjust the number for the "nines" we found.
	if (ones_digit_is_nine)
		number -= 10;
	if (tens_digit_is_nine)
		number -= 100;

	//Now convert the result to character.
	sprintf_s((char *)cvt, 5, "%02d", number);
	*num_str++ = cvt[0];
	*num_str++ = cvt[1];	

}


/////////////////////////////////////////////////////////////////////////////
//DESCRIPTION
//  This procedure converts a specified number of elapsed seconds   
//  since the base date to its equivalent Julian date and time and  
//  then formats the fields of the Julian date and time into a      
//  specified character buffer as follows: MM/DD/YY HH:MM:SS        

void  CPacketProcess::clk_fmt(DWORD  secs,	/* Elapsed seconds since base date. */
						char*	buf_ptr)/* Ptr to char buffer of len 17. */
{  
	clk_julian_type  julian;				/* For converting to Julian date. */

	clk_secs_to_julian ( secs, &julian );	/* Convert to Julian date. */

	word_to_dec ( julian.month, buf_ptr+0, 2, ' ' );	/* Format month(2자리) */
	*(buf_ptr + 2) = '/';								/* Format slash */

	word_to_dec ( julian.day, buf_ptr+3, 2, '0' );		/* Format day(2자리) */
	*(buf_ptr + 5) = '/';								/* Format slash */

	word_to_dec ( julian.year, buf_ptr+6, 4, '0' );		/* Format year(4자리) */
	*(buf_ptr + 10) = ' ';								/* Format blank */

	///word_to_dec ( julian.hour, buf_ptr+11, 2, '0' );	/* Format hours(2자리) */
	// 한국시간으로 변환하기 위해 KOREAN_HOUR_OFFSET:9을 다함.
	word_to_dec ( julian.hour + KOREAN_HOUR_OFFSET, buf_ptr+11, 2, '0' );
	*(buf_ptr + 13) = ':';								/* Format colon */

	word_to_dec ( julian.minute, buf_ptr+14, 2, '0' );	/* Format minutes(2자리) */
	*(buf_ptr + 16) = ':';								/* Format colon */	

	word_to_dec ( julian.second, buf_ptr+17, 2, '0' );	/* Format seconds(2자리) */

} 

/*===========================================================================

FUNCTION CLK_JULIAN_TO_SECS

DESCRIPTION
  This procedure converts a specified Julian date and time to an  
  equivalent number of elapsed seconds since the base date.    

DEPENDENCIES
  None

RETURN VALUE
  Number of elapsed seconds since base date.       

SIDE EFFECTS
  None

===========================================================================*/
dword CPacketProcess::clk_julian_to_secs
(
  clk_julian_type *julian_ptr   /* Pointer to Julian date record */
)
{
  dword  secs;  /* For computing and returning value. */

  /* First, compute number of days contained in the last whole leap
     year set. */

  secs = ( (julian_ptr->year - BASE_YEAR) / 4L ) * QUAD_YEAR;
  
  /* Now, add in days since last leap year to start of this month. */

  if ( (julian_ptr->year & 0x3) == 0 ) {

    /* If this is a leap year, add in only days since the beginning of the
       year to start of this month. */

    secs += leap_month_tab[ julian_ptr->month - 1 ];

  } else {

    /* If this is not a leap year, add in days since last leap year plus
       days since start of this year to start of this month. */

    secs += year_tab[ julian_ptr->year & 0x3 ];

    secs += norm_month_tab[ julian_ptr->month - 1 ];
  }

  secs += julian_ptr->day - 1;  /* Add in days in current month. */

  secs = clk_ulmul(secs,24UL) + julian_ptr->hour;   /* Elapsed hours.  */
  secs = clk_ulmul(secs,60UL) + julian_ptr->minute; /* + elapsed minutes */
  secs = clk_ulmul(secs,60UL) + julian_ptr->second; /* + elapsed seconds.*/

  /* Subtract number of seconds from base (GPS) date of 6 Jan 1980 to
  ** calculation base date of 1 Jan 1980
  */
  secs -= CLK_OFFSET_S;

  return( secs );       /* Return elapsed seconds. */

} /* end of clk_julian_to_secs */

/*===========================================================================

FUNCTION CLK_ULMUL

DESCRIPTION
  This procedure multiplies two 32 bit unsigned numbers.

DEPENDENCIES
  None

RETURN VALUE
  The least significant 32 bits of the result

SIDE EFFECTS
  None

===========================================================================*/
dword CPacketProcess::clk_ulmul
(
  dword x,
  dword y
)  
{
  return x*y;
} /* end of clk_ulmul */

void CPacketProcess::clk_secs_to_julian(DWORD secs, clk_julian_type *julian_ptr)
{
  word i;       /* For loops, etc. */
  word days;    /* For day computations. */
  word quad_years;

  /* Add number of seconds from Jan 1 to Jan 6 from input seconds
     in order to have number of seconds since Jan 1 1980 for calculation */
  secs += CLK_OFFSET_S;

  /* Divide elapsed seconds by 60: remainder is seconds of Julian date;
     quotient is number of elapsed minutes. */

  secs = div4x2 ( secs, 60, &julian_ptr->second );

  /* Divide elapsed minutes by 60: remainder is minutes of Julian date;
     quotient is elapsed hours. */

  secs = div4x2 ( secs, 60, &julian_ptr->minute );

  /* Divide elapsed hours by 24: remainder is hours of Julian date;
     quotient is elapsed days. */

  secs = div4x2 ( secs, 24, &julian_ptr->hour );

  /* Now things get messier. We have number of elapsed days. The 1st thing
     we do is compute how many leap year sets have gone by. We multiply
     this value by 4 (since there are 4 years in a leap year set) and add
     in the base year. This gives us a partial year value. */

  quad_years = (word) div4x2( secs, QUAD_YEAR, &days );

  julian_ptr->year = BASE_YEAR + (4 * quad_years);

  /* Now we use the year_tab to figure out which year of the leap year
     set we are in. */

  for ( i = 0; days >= year_tab[ i + 1 ]; i++ ) {  /* Table search. */
  }

  days -= year_tab[ i ];  /* Subtract out days prior to current year. */
  
  julian_ptr->year += i;  /* Use search index to arrive at current year. */

  /* Take the day-of-week offset for the number of quad-years, add in
  ** the day-of-week offset for the year in a quad-year, add in the number
  ** of days into this year.
  */
  julian_ptr->day_of_week =
        (day_offset[3] * quad_years + day_offset[i] + days) % 7;

  /* Now, we know year, hour, minute and second. We also know how many days
     we are into the current year. From this, we can compute day and month. */

  if ( i == 0 ) {  /* Is this a leap year? */

    /* Search month-table for leap years to find bracketing value
    */
    for ( i = 0; days >= leap_month_tab[ i + 1 ]; i++ ) { /* Table seach. */
    }

    julian_ptr->day = days - leap_month_tab[ i ] + 1;  /* Find day of month. */

    julian_ptr->month = i + 1;  /* Find month. */

  } else {

    /* Search month-table for non-leap years
    */
    for ( i = 0; days >= norm_month_tab[ i + 1 ]; i++ ) { /* Table search. */
    }

    julian_ptr->day = days - norm_month_tab[ i ] + 1; /* Find day of month. */

    julian_ptr->month = i + 1;  /* Compute month. */
  }

  /* And that's it. All values are in specified Julian date record. */

} /* end of clk_secs_to_julian */

//DESCRIPTION
//  This procedure divides a specified 32 bit unsigned dividend by a  
//  specified 16 bit unsigned divisor. Both the quotient and remainder 
//  are returned.                                                      

DWORD CPacketProcess::div4x2
( 
  DWORD dividend,  
  WORD divisor,
  WORD *rem_ptr
)  
{

	*rem_ptr = (WORD)(dividend % divisor);
	return dividend/divisor;
/*
  _asm
  {

		mov	cx,word ptr dividend+0	;Get dividend LSW.
		mov	ax,word ptr dividend+2	;Get dividend MSW.
		xor	dx,dx			;Zero DX.
		div	divisor			;Get quotient MSW.
		xchg	cx,ax			;Save partial quotient.
		div	divisor			;Get quotient LSW.
		xchg	dx,cx			;Get quotient in dx:ax.

		les	bx,rem_ptr		;Get ptr to remainder.
		mov	es:[bx],cx			;Store remainder.
  }*/  /* end of asm */

//	return 0;
}


DWORD CPacketProcess::qw_lo(__int64 qw)
{
	/*
	_asm
	{
		les	si,qw			;si points to qword.
		mov	ax,es:[si]+0	;Get LS 2 words in dx:ax.
		mov	dx,es:[si]+2
	}
	*/

	DWORD *qwe = (DWORD *)&qw; 
	return qwe[0];

}

void CPacketProcess::word_to_dec(WORD val,		/* Word value to format. */	
							char buf[],		/* Ptr to format buffer. */
							int len,		/* Length of buffer. */
							char pad)		/* Pad char for zero leading digits. */
{
/*
    if(julian >= 10)
        _itow(julian,imsi,10);
	else {
		buf_ptr[position] = '0';
	    _itow(julian,imsi+1,10);
	}
*/
	/* This first loop executes till either the format length is reached
		or the value is zero. Note that the check for zero is made after
		the first digit is formatted. */

	while( len-- > 0 ) 
	{
		buf[ len ] = (val % 10) + '0';
		val /= 10;

		if( val == 0 ) break;
	}
	/* This second loop fills out the format buffer with leading pad
		characters. */
	while( len--  > 0)
	{
		buf[ len ] = pad;
	}

}


//----------------------------------------------------------------------------------------
//2002.05.25 sandman WritePrlFile_MSM3000,WritePrlFile 함수를 SKT의 PRL Write방식으로 수정
//PRL DownLoad시에 MSM3000이후 모델에서 사용되는 PRL Write 함수 
BOOL CPacketProcess::WritePrlFile_MSM3000(int Nam, FILE *fptr, int PRLListSize)
{
	int	romOff = 0;
	WORD tx_length;
	int n = 1;
    int cnt = 0;

	Request.pr_list_wr3000_req.seq_num = 0;
	Request.pr_list_wr3000_req.nam = Nam;
	tx_length = sizeof(Request.pr_list_wr3000_req.pr_list_data)/sizeof(BYTE);
	Request.pr_list_wr3000_req.cmd_code = DIAG_PR_LIST_WR_F;
	
	while(n != 0){
		cnt++;
		n = fread(Request.pr_list_wr3000_req.pr_list_data, sizeof(BYTE), tx_length, fptr);
		if(n != 0){
			if(PRLListSize > romOff+tx_length) {
				Request.pr_list_wr3000_req.num_bits = (BYTE)DIAG_PR_LIST_BLOCK_SIZE_3000*8;
				Request.pr_list_wr3000_req.more = 1;
			}
			else {
				Request.pr_list_wr3000_req.num_bits = (BYTE)(PRLListSize - romOff)*8;
				Request.pr_list_wr3000_req.more = 0;
			}
			
			//rsp = (diag_rsp_type *)m_DLComm.m_DMComm.m_pDoc->m_Async.m_pRxData;//2000.12.22
			//rsp = (diag_rsp_type *)m_DLComm.m_DMComm.m_Async.m_pRxData;//2000.12.22
			UINT nResult = m_Port.AsyncTxRx(&Request, &Response, sizeof(diag_pr_list_wr3000_req_type), 40000,FALSE);	
			
			if (nResult != RX_ACK || m_Port.m_bRxOK == FALSE)			
				return FALSE;
			
			romOff += tx_length;
			Request.pr_list_wr3000_req.seq_num++;
			
		}//if(n != 0)
	}//while

	return TRUE;
}



//PRL DownLoad시에 MSM3000이전 모델에서 사용되는 PRL Write 함수 
BOOL CPacketProcess::WritePrlFile(int Nam, FILE *fptr, int PRLListSize)
{
	int	romOff = 0;
	WORD tx_length;
	int n = 1;
    int cnt = 0;
	
	Request.pr_list_wr_req.seq_num = 0;
	Request.pr_list_wr_req.nam = Nam;
	tx_length = sizeof(Request.pr_list_wr_req.pr_list_data)/sizeof(BYTE);
	Request.pr_list_wr_req.cmd_code = DIAG_PR_LIST_WR_F;
	
	while(n != 0){
		cnt++;
		n = fread(Request.pr_list_wr_req.pr_list_data, sizeof(BYTE), tx_length, fptr);
		if(n != 0){
			if(PRLListSize > romOff+tx_length) {
				Request.pr_list_wr_req.num_bits = (BYTE)DIAG_PR_LIST_BLOCK_SIZE*8;
				Request.pr_list_wr_req.more = 1;
			}
			else {
				Request.pr_list_wr_req.num_bits = (BYTE)(PRLListSize - romOff)*8;
				Request.pr_list_wr_req.more = 0;
			}
			
			//Response = (diag_rsp_type *)m_DLComm.m_DMComm.m_pDoc->m_Async.m_pRxData;//2000.12.22
			//Response = (diag_rsp_type *)m_DLComm.m_DMComm.m_Async.m_pRxData;//2000.12.22
			UINT nResult = m_Port.AsyncTxRx(&Request, &Response, sizeof(diag_pr_list_wr_req_type), 40000, FALSE);	
			
			if (nResult != RX_ACK || m_Port.m_bRxOK == FALSE)
				return FALSE;
			
			romOff += tx_length;
			Request.pr_list_wr_req.seq_num++;
			
		}//if(n != 0)
	}//while
	
	return TRUE;
}
//2002.05.25 sandman -- End
//----------------------------------------------------------------------------------------

BOOL CPacketProcess::ReadPrlFile(int PrlNam, FILE *fptr)
{
	int tx_length;

	Request.pr_list_rd_req.seq_num = 0;
	Request.pr_list_rd_req.nam = PrlNam;
	Request.pr_list_rd_req.cmd_code = DIAG_PR_LIST_RD_F;
	
	do
	{
		//rsp = (diag_rsp_type *)m_DLComm.m_DMComm.m_pDoc->m_Async.m_pRxData;//2000.12.22
		//Response = (diag_rsp_type *)m_DLComm.m_DMComm.m_Async.m_pRxData;//2000.12.22
		UINT nResult = m_Port.AsyncTxRx(&Request, &Response, sizeof(diag_pr_list_rd_req_type), 3000,FALSE);	

		if (nResult != RX_ACK || m_Port.m_bRxOK == FALSE)
			return FALSE;
		
		tx_length = (int) (Response.pr_list_rd_rsp.num_bits / (byte)8);

		fwrite(Response.pr_list_rd_rsp.pr_list_data, sizeof(BYTE), tx_length, fptr);
		Request.pr_list_rd_req.seq_num++;

	}  while(Response.pr_list_rd_rsp.more == (byte)1);

	return TRUE;
}

void Scremble_Passwd(unsigned char passwd_num, unsigned char *passwd)
{
    unsigned char j,d,c;
    for(j = 0; j < 6; j++) {
            c = *(passwd + j); //the value in address "passwd".
            d  = ((c >> 4) & 0x0f) | ((c << 4) & 0xf0);
            *(passwd + j) = d ^ (j+passwd_num);
    }

}
/////////////////////////////////////////////////////////////////
// Added by dune
BOOL CPacketProcess::NVPoke(word address, byte data, byte length)
{
	int i;
	Request.spc_req.cmd_code = DIAG_SPC_F;

	//sandman : 이곳만 마지막에 바꿔주면 되겠군...
	unsigned char passwd[6]={0x4c,0x47,0xc9,0x10,0x35,0x08};
	Scremble_Passwd(0xc9,passwd);

	for (i=0;i<6;i++)
		Request.spc_req.sec_code.digits[i] = passwd[i];//cSPC값은 이미 결정되어 있다.
	
	UINT nResult = m_Port.AsyncTxRx(&Request, &Response, sizeof(diag_spc_req_type), 2000, false);
	if(nResult != RX_ACK || !Response.spc_rsp.sec_code_ok)
	{
		return FALSE;
	}

	diag_req_type DuneReq;
	diag_rsp_type DuneRsp;

	DuneReq.nv_poke.cmd_code = DIAG_NV_POKE_F;
	DuneReq.nv_poke.nvpoke.address = address;
	DuneReq.nv_poke.nvpoke.length = length;

	for(i=0; i < length; i++)
		DuneReq.nv_poke.nvpoke.mem[i] = (byte)0;
	for(i=length; i < NV_MAX_POKE_SIZE; i++)
		DuneReq.nv_poke.nvpoke.mem[i] = (byte)205;
	
	// sizeof(diag_nv_poke_req_type)== 36이어야 하지만 37이 구해진다...==> bug
	nResult = m_Port.AsyncTxRx(&DuneReq, &DuneRsp, sizeof(diag_nv_poke_req_type), 3000,FALSE);

	if (DuneRsp.cmd_code != DIAG_NV_POKE_F)
			return FALSE;
		else
			return TRUE;
}

void CPacketProcess::ConvertDWORD2JulianTime(DWORD dwTime, WORD *pYear, BYTE *pMonth, BYTE *pDay, BYTE *pDayOfWeek, BYTE *pHour, BYTE *pMinute, BYTE *pSecond)
{
	clk_julian_type	julian;

    clk_secs_to_julian( dwTime, &julian );

/*	*pYear = julian.year;
	*pMonth = julian.month;
	*pDay = julian.day;
	*pDayOfWeek = julian.day_of_week;     
    *pHour = julian.hour;
    *pMinute = julian.minute;
    *pSecond = julian.second;*/
}

DWORD CPacketProcess::ConvertJulianTime2DWORD()
{
	CTime t = CTime::GetCurrentTime();

	clk_julian_type	julian;

	julian.year        = (WORD)t.GetYear();
	julian.month       = (WORD)t.GetMonth();
	julian.day         = (WORD)t.GetDay();
	julian.hour        = (WORD)t.GetHour();
	julian.minute      = (WORD)t.GetMinute();
	julian.second      = (WORD)t.GetSecond();
	julian.day_of_week = (WORD)t.GetDayOfWeek();
	
	return clk_julian_to_secs(&julian);
}

BOOL CPacketProcess::UnLockWrongBossCode()
{
	Request.spc_req.cmd_code = DIAG_SPC_F;

	unsigned char passwd[6]={0x4c,0x47,0xc9,0x10,0x35,0x07};
	Scremble_Passwd(0xc9,passwd);

	for (int i=0;i<6;i++)
		Request.spc_req.sec_code.digits[i] = passwd[i];//cSPC값은 이미 결정되어 있다.
	
	UINT nResult = m_Port.AsyncTxRx(&Request, &Response, sizeof(diag_spc_req_type), 2000, false);
	if( (nResult != RX_ACK) || (!Response.spc_rsp.sec_code_ok))
	{
		return FALSE;
	}

	return TRUE;
}

BOOL CPacketProcess::UnLockBossCode()
{
	Request.spc_req.cmd_code = DIAG_SPC_F;

	unsigned char passwd[6]={0x4c,0x47,0xc9,0x10,0x35,0x08};
	Scremble_Passwd(0xc9,passwd);

	for (int i=0;i<6;i++)
		Request.spc_req.sec_code.digits[i] = passwd[i];//cSPC값은 이미 결정되어 있다.
	
	UINT nResult = m_Port.AsyncTxRx(&Request, &Response, sizeof(diag_spc_req_type), 2000, false);
	if( (nResult != RX_ACK) || (!Response.spc_rsp.sec_code_ok))
	{
		return FALSE;
	}

	return TRUE;
}

BOOL CPacketProcess::EnableNVPoke()
{
	diag_req_type DuneReq;
	diag_rsp_type DuneRsp;
	BOOL nResult;

	ZeroMemory(&DuneReq, sizeof(diag_req_type));
	DuneReq.nv_poke.cmd_code = DIAG_NV_POKE_F;

	nResult= m_Port.AsyncTxRx(&DuneReq, &DuneRsp, sizeof(diag_nv_poke_req_type), 3000,FALSE);
	if(nResult != RX_ACK || DuneRsp.cmd_code != DIAG_NV_POKE_F)
		return FALSE;
	else
		return TRUE;
}

void CPacketProcess::DeScramble_Passwd(unsigned char passwd_num, unsigned char *passwd)
{
	unsigned char j,c;

	for(j = 0; j < 6; j++)
	{
		c = *(passwd + j);
		c = c ^ (j+passwd_num);
		*(passwd + j) = ((c >> 4) & 0x0f) | ((c << 4) & 0xf0);
	}
}
