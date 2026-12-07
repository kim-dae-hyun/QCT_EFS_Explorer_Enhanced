// Async.cpp : implementation file
//

#include "stdafx.h"
#include "Async.h"

char* debugptr = 0x00;
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/* CRC table for 16 bit CRC, with generator polynomial 0x8408,
** calculated 8 bits at a time, LSB first.
*/
WORD crc_table[256] = {
  0x0000, 0x1189, 0x2312, 0x329b, 0x4624, 0x57ad, 0x6536, 0x74bf,
  0x8c48, 0x9dc1, 0xaf5a, 0xbed3, 0xca6c, 0xdbe5, 0xe97e, 0xf8f7,
  0x1081, 0x0108, 0x3393, 0x221a, 0x56a5, 0x472c, 0x75b7, 0x643e,
  0x9cc9, 0x8d40, 0xbfdb, 0xae52, 0xdaed, 0xcb64, 0xf9ff, 0xe876,
  0x2102, 0x308b, 0x0210, 0x1399, 0x6726, 0x76af, 0x4434, 0x55bd,
  0xad4a, 0xbcc3, 0x8e58, 0x9fd1, 0xeb6e, 0xfae7, 0xc87c, 0xd9f5,
  0x3183, 0x200a, 0x1291, 0x0318, 0x77a7, 0x662e, 0x54b5, 0x453c,
  0xbdcb, 0xac42, 0x9ed9, 0x8f50, 0xfbef, 0xea66, 0xd8fd, 0xc974,
  0x4204, 0x538d, 0x6116, 0x709f, 0x0420, 0x15a9, 0x2732, 0x36bb,
  0xce4c, 0xdfc5, 0xed5e, 0xfcd7, 0x8868, 0x99e1, 0xab7a, 0xbaf3,
  0x5285, 0x430c, 0x7197, 0x601e, 0x14a1, 0x0528, 0x37b3, 0x263a,
  0xdecd, 0xcf44, 0xfddf, 0xec56, 0x98e9, 0x8960, 0xbbfb, 0xaa72,
  0x6306, 0x728f, 0x4014, 0x519d, 0x2522, 0x34ab, 0x0630, 0x17b9,
  0xef4e, 0xfec7, 0xcc5c, 0xddd5, 0xa96a, 0xb8e3, 0x8a78, 0x9bf1,
  0x7387, 0x620e, 0x5095, 0x411c, 0x35a3, 0x242a, 0x16b1, 0x0738,
  0xffcf, 0xee46, 0xdcdd, 0xcd54, 0xb9eb, 0xa862, 0x9af9, 0x8b70,
  0x8408, 0x9581, 0xa71a, 0xb693, 0xc22c, 0xd3a5, 0xe13e, 0xf0b7,
  0x0840, 0x19c9, 0x2b52, 0x3adb, 0x4e64, 0x5fed, 0x6d76, 0x7cff,
  0x9489, 0x8500, 0xb79b, 0xa612, 0xd2ad, 0xc324, 0xf1bf, 0xe036,
  0x18c1, 0x0948, 0x3bd3, 0x2a5a, 0x5ee5, 0x4f6c, 0x7df7, 0x6c7e,
  0xa50a, 0xb483, 0x8618, 0x9791, 0xe32e, 0xf2a7, 0xc03c, 0xd1b5,
  0x2942, 0x38cb, 0x0a50, 0x1bd9, 0x6f66, 0x7eef, 0x4c74, 0x5dfd,
  0xb58b, 0xa402, 0x9699, 0x8710, 0xf3af, 0xe226, 0xd0bd, 0xc134,
  0x39c3, 0x284a, 0x1ad1, 0x0b58, 0x7fe7, 0x6e6e, 0x5cf5, 0x4d7c,
  0xc60c, 0xd785, 0xe51e, 0xf497, 0x8028, 0x91a1, 0xa33a, 0xb2b3,
  0x4a44, 0x5bcd, 0x6956, 0x78df, 0x0c60, 0x1de9, 0x2f72, 0x3efb,
  0xd68d, 0xc704, 0xf59f, 0xe416, 0x90a9, 0x8120, 0xb3bb, 0xa232,
  0x5ac5, 0x4b4c, 0x79d7, 0x685e, 0x1ce1, 0x0d68, 0x3ff3, 0x2e7a,
  0xe70e, 0xf687, 0xc41c, 0xd595, 0xa12a, 0xb0a3, 0x8238, 0x93b1,
  0x6b46, 0x7acf, 0x4854, 0x59dd, 0x2d62, 0x3ceb, 0x0e70, 0x1ff9,
  0xf78f, 0xe606, 0xd49d, 0xc514, 0xb1ab, 0xa022, 0x92b9, 0x8330,
  0x7bc7, 0x6a4e, 0x58d5, 0x495c, 0x3de3, 0x2c6a, 0x1ef1, 0x0f78
};

/////////////////////////////////////////////////////////////////////////////
// CAsync

IMPLEMENT_DYNCREATE(CAsync, CCmdTarget)

CAsync::CAsync()
{
	m_nTxLen=0;
	m_nRxLen=0;
}

CAsync::~CAsync()
{
}


BEGIN_MESSAGE_MAP(CAsync, CCmdTarget)
	//{{AFX_MSG_MAP(CAsync)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CAsync message handlers

void CAsync::ComputeTxCRC(BYTE *tx_byte, int tx_len)
{
  WORD crc;                  /* The crc value */
  BYTE *tx_buffer;           /* The transmit buffer pointer */
  BYTE crc_l,debugbuf[10] , crc_h;         /* The crc bytes */
  int i;
  BYTE result;               /* The send byte */

  debugptr = (char*)(&crc_l + 5);
  m_nTxLen = 0;
  
  for (i = 0; i < 10; i++)
	  debugbuf[i] = 0xFF;

  TRACE1("ComputeTxCRC crc address = 0x%X", &crc);
//  TRACE1("ComputeTxCRC *tx_buffer address = 0x%X", tx_buffer);
  TRACE1("ComputeTxCRC crc_l address = 0x%X", &crc_l);
  TRACE1("ComputeTxCRC i address = 0x%X", &i);

  /**********************************************************************
   Send the tx buffer out....up, , up , , away......
   **********************************************************************/

  tx_buffer = tx_byte;
  if (*debugptr == 0x0f)
	  return;
   //******* Send the buffer out ********
   for( i=0;i<tx_len;i++ ){

    if( CheckByte( &result, *tx_buffer++)){
      // Send the flag byte out 
	  m_pTxBuf[m_nTxLen++] = (BYTE)ESC_ASYNC;

      // Send the actual byte xor with 0x20 
	  m_pTxBuf[m_nTxLen++] = result;
    }else{
      // Send the actual byte 
	  m_pTxBuf[m_nTxLen++] = result;
    }
  }// for 

  /* CRC seed */
  crc = CRC_SEED;           

  /***********************************************************************
   Calculate the tx crc.
   ***********************************************************************/
   tx_buffer = tx_byte;
   if (*debugptr == 0x0f)
	   return;
   for( i=0;i< tx_len; i++ ){
     crc = ComputeCRC( crc, *tx_buffer++);
   }/* for */

   //**********************************************************************
   //Split the crc value into two bytes ...
   //**********************************************************************
   if (*debugptr == 0x0f)
	   return;


   crc  ^= 0xffff;
   crc_l =  ( BYTE )crc;
   crc_h =  ( BYTE )( crc >> 8 );
	// windsor : comport
	// m_pTxBuf[m_nTxLen++]=crc_l;
	//  m_pTxBuf[m_nTxLen++]=crc_h;
	// windsor 
	//----------------------------------------
   if (*debugptr == 0x0f)
	   return;
  //******* Send the crc out **********
  if( CheckByte( &result, crc_l)){
    // Send the flag byte out 
	m_pTxBuf[m_nTxLen++] = (BYTE)ESC_ASYNC;

	if (*debugptr == 0x0f)
		return;
    // Send the actual byte xor with 0x20 
	m_pTxBuf[m_nTxLen++] = result;
  }else{
    // Send the actual byte 
	m_pTxBuf[m_nTxLen++] = result;
  }
  if (*debugptr == 0x0f)
	  return;
    if( CheckByte( &result, crc_h)){
      // Send the flag byte out 
	  m_pTxBuf[m_nTxLen++] = (BYTE)ESC_ASYNC;

      // Send the actual byte xor with 0x20 
	  m_pTxBuf[m_nTxLen++] = result;
    }else{
      // Send the actual byte 
	  m_pTxBuf[m_nTxLen++] = result;
    }
	if (*debugptr == 0x0f)
		return;
	m_pTxBuf[m_nTxLen++] = (BYTE)FLAG_ASYNC;

	for (i = 0; i < 10; i++)
		TRACE1("debugbuf = 0x%X", debugbuf[i]);
	if (*debugptr == 0x0f)
		TRACE("debugptr is 0x15");

}

BOOL CAsync::ComputeRxCRC(BYTE *buf, int len)
{
   WORD crc;             /* The crc values .              */
   int j=0, k;           /* The loop count                */
   BYTE *rx_buff_ptr;    /* The receive buffer pointer    */
   
   TRACE1("ComputeTxCRC crc address = 0x%X", &crc);
//   TRACE1("ComputeTxCRC rx_buff_ptr address = 0x%X", rx_buff_ptr);
  /*----------------------------------------------------------------------*/

  /* Get the rx buffer in */
   rx_buff_ptr =  ( BYTE * )m_pRxData;
      
   m_nRxLen = 0;
   do{
    /* Check the rx byte one by one */
    if(buf[j] == ESC_ASYNC ){//0x7d
      *rx_buff_ptr++ = buf[++j] ^ ( BYTE )ESC_COMPL;//0x20
      m_nRxLen++;
    }else{
      *rx_buff_ptr++ = buf[j];  /* Put it into the rx_buffer */
      m_nRxLen++;
    }                                 
    j++; 
   }while( j < len );         //      while( j != len );               
   
   /* Reset the rx_buff_ptr to the beginning of the buffer */
   rx_buff_ptr =  ( BYTE * )m_pRxData;

   /* The crc seed */
   crc = CRC_SEED;//0xffff            

   /* Compute the rx crc */
   for(k=0;k<m_nRxLen;k++ ){
     crc = ComputeCRC( crc, *rx_buff_ptr++);
   }

  /* Check the crc */
  if( crc == CRC_END ){//0xF0B8
	  return TRUE;		// good crc check
    //async_frame_status = TRUE;
  }else{
	  return FALSE;		// crc check error
    //async_frame_status = FALSE;
  }
}






BOOL CAsync::CheckByte(BYTE *result, BYTE chk_byte)
{
  BOOL flag_status;

  /*----------------------------------------------------------------------*/

  switch(chk_byte){
    case FLAG_ASYNC:
    case ESC_ASYNC:

      /* Exlusive_or the 7D or 7E with 0x20   */
      *result = chk_byte ^ ( BYTE )ESC_COMPL;//0x20    
      /* Set the flag */
      flag_status = TRUE;
      break;

    default:

      /* The normal byte */
      *result = chk_byte;
      /* Set the flag */
      flag_status = FALSE;
      break;

    }/* switch */

    return flag_status;

}
