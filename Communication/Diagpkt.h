#ifndef DIAGPKT_H
#define DIAGPKT_H
/*==========================================================================

  D I A G N O S T I C    T A S K    P A C K E T    D E F I N I T I O N S

DESCRIPTION
  Packet definitions to support the interface between the DMSS software
  and the diagnostic monitor.

NOTE
  This file is included by the DMSS and by the DM and TDM.

Copyright (c) 1992,1993,1994 by QUALCOMM, Incorporated.  All Rights Reserved.
===========================================================================*/

/* <EJECT> */
/*===========================================================================

                      EDIT HISTORY FOR FILE

This section contains comments describing changes made to this file.
Notice that changes are listed in reverse chronological order.

      $Header:   M:\ss\vcs\diagpkt.h_v   1.23   12 Dec 1994 14:37:40   RHUGHES  $

when       who     what, where, why
--------   ---     ----------------------------------------------------------
10/01/96   yhk     Removed include statement for rxc.h because it is not used
10/01/96   yhk     Made a trivial change for lint.
10/01/96   yhk     Added SO defn for old 13k markov
10/01/96   yhk     Slightly modified diag_pilot_sets_rsp_type.
10/01/96   yhk     Added packet defn for parm_get2 - includes MUX2 parms
10/01/96   yhk     Added SO defn's for new 8k markov, and 13k loopback
10/01/96   yhk     Added packet defns for Serv. Prog. Code. request/response
10/01/96   yhk     Remfoved dependency on header files: msg, parm, err, rxc
10/01/96   yhk     Added packets for Phone State and Pilot Sets
10/01/96   yhk     Added 13K Markov Service Option definition
10/01/96   yhk     Added packets for obtaining System Time from the mobile.
12/07/94   jmk     Added packet for turning portable sleep on/off.
11/07/94   jmk     Added packet to tell that seq_nums are desired
09/24/94   jmk     Put packet definitions for ORIG and END back in.
05/18/94   jjw     Added DM multi-drop definitions, huge cleanup for DM
04/20/94   jca     Deleted packets that supported DIAG Data Services.
09/14/93   jjw     Modified to use new SIO structs for run-time mode changes
07/20/93   twp     Added packet for all Test Mobile commands.
05/03/93   twp     Added Parameter retreival, FER data collection
11/03/92   twp     Vocoder PCM & PKT loopback,  analog IS-55 tests
09/14/92   twp     Added release directory info to verno packet.
09/14/92   twp     More status mods.
09/01/92   twp     Modified the status packet definition to bring it back
                   to life.
08/25/92   twp     Added nv_stat to nv read and write packets
07/28/92   twp     Changed DIAG_DIAGVER since DM uses old value (0) for
                   some special reason.
03/27/92   twp     First release
2002.3.30  LeeKH    이 파일에 정의된 command 및 structure는 사용하지 않는다.
					왜냐하면 Pc sync쪽 Structure및 Command가 많아 바뀌었으므로 
                    대신 현재 Pc sync에서 사용하고 있는 structure및 command를 사용한다

2002.7.27  LeeKH   Refurbish할 경우 packet command로 efs를 clear할때 사용

===========================================================================*/

/* <EJECT> */
/*===========================================================================

                     INCLUDE FILES FOR MODULE

===========================================================================*/

#include  "comdef.h"
#include  "diagcmd.h"
#include  "nv_items.h"
//#include  "sio.h"		/* now including this all the time */
#include  "ftm.h"
// 예전방식은사용하지 않음...
//#include  "uipim.h"
//#include "LGSyncPacket.h"

#include"fs_diag_i.h"
#include "lgit_rf_diag.h"


/* <EJECT> */
/*===========================================================================

                          PACKET DEFINITONS

===========================================================================*/



 /* Notice: diagnostic monitor packets are byte packed. */

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/
/*   Communication from the Diagnostic Monitor to the Mobile               */
/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* DIAG_DIAGVER                                                            
   diag version, used to ensure compatibility of the DM and the DMSS.      
   0001   Original
   0002   Changes to status packet and verno packet. Removed verstr packet
   0003   for release to factory. Sends RF mode in status packet
   0004   Adds release directory to verno packet and dipswitch packets
   0005   Many changes in DM.
   0006   Added Vocoder PCM and PKT loopback, and Analog IS-55 tests
   0007   New FER data in tagraph packet
*/

#define DIAG_DIAGVER 0007

/*---------------------------------------------------------------------------
 Maximum number of pad bytes that can be inserted into an MSM dataport packet.
 Pad bytes are used to aid in the synchronization of the link.
---------------------------------------------------------------------------*/

#define SIO_DP_MAX_PAD  10


#define	  MAX_OCTETS_L3_MESSAGE                 82  /* max size of L3 message     */
#define  GMM_INFORMATION_MSG_MIN_LENGTH   0x02      /* Defined in TS24.008 */
#define  IEI_NETWORK_FULL_NAME      0x43      /* Defined in TS24.008 */
#define  IEI_NETWORK_SHORT_NAME     0x45      /* Defined in TS24.008 */
#define  IEI_TIME_ZONE              0x46      /* Defined in TS24.008 */
#define  IEI_TIME_ZONE_AND_TIME     0x47      /* Defined in TS24.008 */
#define  IEI_LSA_ID                 0x48      /* Defined in TS24.008 */
#define  IEI_DAYLIGHT_SAVING_TIME   0x49      /* Defined in TS24.008 */
#define GMM_INFORMATION                            0x21
#define MM_INFORMATION                            0x32
#define  MS_MM_RRC         100 /* messages between MM and RRC         */
#define  MS_MM_RR          9   /* messages between MM and RR          */
#define MM_LSA_ID_SIZE                    3

#define	RR_DATA_IND 0x82

#define PD_CC                   0x03
#define PD_MM                   0x05
#define PD_RR                   0x06
#define PD_SMS                  0x09
#define PD_SS                   0x0b
#define PD_TEST                 0x0f
#define PD_GMM                  0x08
#define PD_GPRS_SM              0x0a
#define PD_GTTP                 0x04

#define TESTMODE_PKT_DATA_LENGTH    30

/*---------------------------------------------------------------------------

       Declare the packet types for DM to Mobile communication

---------------------------------------------------------------------------*/



#pragma pack(1) 
/*============================================================================

PACKET   diag_verno_req_type

ID       DIAG_VERNO_F

PURPOSE  Sent from the DM to the DMSS requesting the DMSS send its
         version number

RESPONSE The DMSS sends back a diag_verno_rsp_type packet containing the
         version number

============================================================================*/
typedef struct
{
  byte cmd_code;               /* Command code */
} diag_verno_req_type;

/*============================================================================

PACKET   diag_verstr_req_type

ID       DIAG_VERSTR_F

PURPOSE  Sent from the DM to the DMSS to request the version string

RESPONSE The DMSS sends back a diag_verstr_rsp_type packet containing the
         version string.

============================================================================*/
typedef struct
{
  byte cmd_code;               /* Command code */
} diag_verstr_req_type;

/*===========================================================================

PACKET   diag_esn_req_type

ID       DIAG_ESN_F

PURPOSE  Sent from the DM to the DMSS to request the Mobile's ESN

RESPONSE The DMSS sends back a diag_esn_rsp_type packet containing ESN

============================================================================*/
typedef struct
{
  byte  cmd_code;              /* Command code. */
} diag_esn_req_type;

/*==========================================================================

PACKET   diag_peek_req_type

IDs      DIAG_PEEKB_F
         DIAG_PEEKW_F
         DIAG_PEEKD_F

PURPOSE  Sent from the DM to the DMSS to request a read of a block of data.
         The cmd_code specifies byte, word or dword.

RESPONSE The DMSS reads the address and sends the data back in a
         diag_peekb_rsp_type or diag_peekw_rsp_type or diag_peekd_rsp_type

============================================================================*/
typedef struct
{
  byte cmd_code;               /* Command code */
  byte far *ptr;               /* starting address for peek operation */
  word length;                 /* number of bytes, words, or dwords  to be 
                                  returned */
} diag_peek_req_type;

/*===========================================================================

PACKET   diag_pokeb_req_type

ID       DIAG_POKEB_F

PURPOSE  Sent by the DM to the DMSS to request that a block of data be
         written starting at a specified address.

RESPONSE If the poke is successful, the DMSS sends exactly the same packet
         back to the DM, otherwise an error packet is sent.

============================================================================*/
#define DIAG_MAX_POKE_B 4
  /* Maximum number of bytes allowed for one pokeb request */

typedef struct
{
  byte cmd_code;               /* Command code */
  byte far *ptr;               /* starting address for poke operation */
  byte length;                 /* number of bytes to be poked */
  byte data[DIAG_MAX_POKE_B];  /* bytes to be placed at the addr address */
} diag_pokeb_req_type;

/*===========================================================================

PACKET   diag_pokew_req_type

ID       DIAG_POKEW_F

PURPOSE  Sent by the DM to the DMSS to request that a block of data be
         written starting at a specified address.

RESPONSE If the poke is successful, the DMSS sends exactly the same packet
         back to the DM, otherwise an error packet is sent.

============================================================================*/

#define DIAG_MAX_POKE_W 2
  /* Maximum number of words allowed for one pokew request */

typedef struct
{
  byte cmd_code;               /* Command code */
  word far *ptr;               /* starting address for poke operation */
  byte length;                 /* number of words to be poked */
  word data[DIAG_MAX_POKE_W];  /* words to be placed at the addr address */
} diag_pokew_req_type;

/*===========================================================================

PACKET   diag_poked_req_type

ID       DIAG_POKED_F

PURPOSE  Sent by the DM to the DMSS to request that a block of data be
         written starting at a specified address.

RESPONSE If the poke is successful, the DMSS sends exactly the same packet
         back to the DM, otherwise an error packet is sent.

============================================================================*/

#define DIAG_MAX_POKE_D 2
  /* Maximum number of dwords allowed for one poked request this is 2 to
     allow possible growth to handle qwords. */

typedef struct
{
  byte cmd_code;               /* Command code */
  dword far *ptr;              /* starting address for poke operation */
  byte length;                 /* number of dwords to be poked */
  dword data[DIAG_MAX_POKE_D]; /* dword to be placed at the addr address */
} diag_poked_req_type;

/*===========================================================================

PACKET   diag_vpoke_req_type

ID       DIAG_VPOKE_F

PURPOSE  Sent by the DM to the DMSS to request that a block of data be
         written starting at a specified address in the vocoder's memory.

RESPONSE If the poke is successful, the DMSS sends exactly the same packet
         back to the DM, otherwise an error packet is sent.

============================================================================*/

typedef struct
{
  byte cmd_code;               /* Command code */
  word addr;                   /* starting address for poke operation */
  word data;                   /* data to be placed at the addr address */
} diag_vpoke_req_type;

/*===========================================================================

PACKET   diag_vpeek_req_type

ID       DIAG_VPEEK_F

PURPOSE  Sent by the DM to the DMSS to request that a block of data be
         read from the vocoder memory at a specified address.

RESPONSE The DMSS reads the vocoder memory and sends what it read back
         in a diag_vpeek_rsp_type packet.

============================================================================*/

typedef struct
{
  byte cmd_code;               /* Command code */
  word addr;                   /* starting address for poke operation */
} diag_vpeek_req_type;


/*===========================================================================

PACKET   diag_outp_req_type

ID       DIAG_OUTP_F

PURPOSE  Sent by the DMSS to the DM to request a byte of data be output
         to a specified port.

RESPONSE The DMSS outputs the byte to the port and echos the
         diag_outp_req_type packet back to the DM.

============================================================================*/
typedef struct
{
  byte cmd_code;               /* Command code */
  word port;                   /* number of port to output to */
  byte data;                   /* data to write to port */
} diag_outp_req_type;


/*===========================================================================

PACKET   diag_outpw_req_type

ID       DIAG_OUTPW_F

PURPOSE  Sent by the DMSS to the DM to request a word of data be output
         to a specific port.

RESPONSE The DMSS outputs the word, then echos back the diag_outpw_req_type
         packet to the DMSS.

============================================================================*/
typedef struct
{
  byte cmd_code;               /* Command code */
  word port;                   /* number of port to output to */
  word data;                   /* data to write to port */
} diag_outpw_req_type;


/*===========================================================================

PACKET   diag_inp_req_type

ID       DIAG_INP_F

PURPOSE  Sent by the DM to request a byte to be input from a given port.

RESPONSE The DMSS inputs the byte, then returns it in a diag_inp_rsp_type
         packet.

============================================================================*/
typedef struct
{
  byte cmd_code;               /* Command code */
  word port;                   /* port to read from */
} diag_inp_req_type;


/*===========================================================================

PACKET   diag_inpw_req_type

ID       DIAG_INPW_F

PURPOSE  Sent by the DM to request a word to be input from a given port.

RESPONSE The DMSS inputs the word, then returns it in a diag_inpw_rsp_type
         packet.

============================================================================*/
typedef struct
{
  byte cmd_code;               /* Command code */
  word port;                   /* port to read from */
} diag_inpw_req_type;


/*===========================================================================

PACKET   diag_status_req_type

ID       DIAG_STATUS_F

PURPOSE  Sent by the DM to request a set of status data

RESPONSE The DMSS gathers the status data and sends it in a
         diag_status_rsp_type packet to the DM.

============================================================================*/
typedef struct
{
  byte cmd_code;               /* Command code */
} diag_status_req_type;


/*===========================================================================

PACKET   diag_logmask_req_type

ID       DIAG_LOGMASK_F

PURPOSE  Sent by the DM to set the logging mask in the DMSS

RESPONSE The DMSS establishes the logging mask and replies with a
         diag_logmask_rsp_type packet

===========================================================================*/
typedef struct
{
  byte cmd_code;               /* Command code */
  dword mask;                  /* mask to use */
} diag_logmask_req_type;


/*===========================================================================

PACKET   diag_log_req_type

ID       DIAG_LOG_F

PURPOSE  Sent by the DM to request accumulated logging information

RESPONSE The DMSS retreives a logging message and sends it in a
         diag_log_rsp_type packet

===========================================================================*/
typedef struct
{
  byte cmd_code;               /* Command code */
} diag_log_req_type;

/*===========================================================================

PACKET   diag_nv_peek_req_type

ID       DIAG_NV_PEEK_F

PURPOSE  Sent by DM to view an area of DMSS NV memory.  Operates strictly
         by address.

RESPONSE The DMSS reads the specified NV memory and returns its value in
         a diag_nv_peek_rsp_type packet.

===========================================================================*/
typedef struct
{
  byte  cmd_code;               /* Command code */
  word  address;                /* NV address */
  byte  length;                 /* length */
} diag_nv_peek_req_type;


/*===========================================================================

PACKET   diag_nv_poke_req_type

ID       DIAG_NV_POKE_F

PURPOSE  Sent by the DM to request that DMSS NV memory be set to specified
         values. DIAG_MAX_NV_POKE is the max size of the memory block that
         can be written.

RESPONSE DMSS writes specified block of NV data and echos the 
         diag_nv_poke_req_type packet back to the DM.

============================================================================*/
/* Maximum number of bytes that can be poked in NVM with one request */
#define DIAG_MAX_NV_POKE 4

typedef struct
{
  byte cmd_code;               /* Command code */
  nv_poke_type  nvpoke;        /* nv item type */
} diag_nv_poke_req_type;


/*===========================================================================

PACKET   diag_tagraph_req_type

ID       DIAG_TAGRAPH_F

PURPOSE  Sent by the DM to request info for lower-right corner of TA

RESPONSE The DMSS prepares and sends a diag_tagraph_rsp_type packet.

============================================================================*/
typedef struct
{
  byte cmd_code;                /* Command code */
} diag_tagraph_req_type;


/*===========================================================================

PACKET   diag_markov_req_type

ID       DIAG_MARKOV_F

PURPOSE  Sent by the DM to reqest Markov Statistics

RESPONSE The DMSS prepares and sends a diag_markov_rsp_type packet.

============================================================================*/
typedef struct
{
  byte cmd_code;                /* Command code */
} diag_markov_req_type;


/*===========================================================================

PACKET   diag_diag_ver_req_type

ID       DIAG_DIAG_VER_F

PURPOSE  Sent by DM to request the version of the diag

RESPONSE DMSS returns DIAG_DIAGVER in a diag_diag_ver_rsp_type packet

===========================================================================*/
typedef struct
{
  byte cmd_code;                /* Command code */
} diag_diag_ver_req_type;


/*==========================================================================

PACKET   diag_ts_req_type

ID       DIAG_TS_F

PURPOSE  Sent by the DM to request a timestamp from the DMSS

RESPONSE The DMSS returns a timestamp in a diag_ts_rsp_type packet.

============================================================================*/
typedef struct
{
  byte cmd_code;                /* Command code */
} diag_ts_req_type;


/*===========================================================================

PACKET   diag_ta_parm_req_type

ID       DIAG_TA_PARM_F

PURPOSE  Sent by the DM to set TA parameters in the DMSS

RESPONSE The DMSS sets the TA parameters and sends a diag_ta_parm_rsp_type
         packet.

===========================================================================*/
typedef struct
{
  byte cmd_code;                /* Command code */
  word set_mask;
    /* Bit 15 = enable reporting of active set members
       Bit 14 = enable reporting of candidate set members
       Bit 13 = enable reporting of neighbor set members
       Bit 12 = enable reporting of remaining set members 
       Bit 11 = enable reporting of pre-candidate set members */
  word win_siz;                 /* specifies maximum window size in half chip units */

} diag_ta_parm_req_type;


/*===========================================================================

PACKET   diag_markov_reset_req_type

ID       DIAG_MARKOV_RESET_F
PURPOSE  Sent by the DM to reset the DMSS's Markov Statistics

RESPONSE DMSS resets the accumulated Markov Statistics and replies with
         a diag_m_reset_rsp_type packet.

============================================================================*/
typedef struct
{
  byte cmd_code;                /* Command code */
} diag_markov_reset_req_type;



/*===========================================================================

PACKET   diag_msg_req_type

ID       DIAG_MSG_F

PURPOSE  Sent by the DM to request a buffered msg

RESPONSE The DMSS selects an appropriate message and sends it in a
         diag_msg_rsp_type packet.

============================================================================*/
typedef struct
{
 byte cmd_code;                    /* Command code */
 word msg_level;                   /* highest type desired */
} diag_msg_req_type;

/*===========================================================================

PACKET   diag_err_clr_type

ID       DIAG_ERR_CLEAR_F

PURPOSE  Sent by the DM to clear the requested buffered error records

RESPONSE The DMSS clears the specified error records.

===========================================================================*/
typedef struct {
  byte                  cmd_code;   /* Command code --  DIAG_ERR_CLEAR_F */
  byte                  rec;        /* record id, or -1 (0xFF) for all */
} diag_err_clr_req_type;

/*===========================================================================

PACKET   diag_err_req_type

ID       DIAG_ERR_READ_F

PURPOSE  Sent by the DM to request the buffered error records

RESPONSE The DMSS retreives error records

===========================================================================*/
typedef struct {
  byte                   cmd_code;   /* Command code --  DIAG_ERR_READ_F */
} diag_err_req_type;


/*===========================================================================

PACKET   diag_hs_key_req_type

ID       DIAG_HS_KEY_F

PURPOSE  Sent by DM to cause a keypress input to the handset interface.

RESPONSE Diag queues a keypress to hsi and echos the request packet.

===========================================================================*/
typedef struct
{
 byte    cmd_code;                 /* Command code */
 boolean hold;                     /* If true, diag witholds key release */
 byte    key;                      /* enumerated key, e.g. HS_DOWN_K */
} diag_hs_key_req_type;

/*===========================================================================

PACKET   diag_hs_lock_req_type

ID       DIAG_HS_LOCK_F

PURPOSE  Sent by DM to lock or unlock the real handset.

RESPONSE Diag queues a command to hsi with new hs lock state, then
         echos the packet to the DM.

===========================================================================*/
typedef enum {
  HS_LOCK_F,                       /* command to lock real handset */
  HS_REL_F                         /* command to release real handset */
} diag_hs_lock_type;

typedef struct
{
 byte    cmd_code;                 /* Command code */
// diag_hs_lock_type lock;           /* diag locks or unlocks real hs */
  WORD lock;           /* diag locks or unlocks real hs */
} diag_hs_lock_req_type;


/*===========================================================================

PACKET   diag_screen_req_type

ID       DIAG_HS_SCREEN_F 

PURPOSE  Sent by DM to request an image of the handset screen and annun-
         ciators.

RESPONSE DMSS returns diag_screen_rsp_type packet that contains handset
         screen and annunciators.

===========================================================================*/
typedef struct
{
 byte    cmd_code;                 /* Command code */
} diag_screen_req_type;


/*===========================================================================

PACKET   diag_parm_get_req_type

ID       DIAG_PARM_GET_F

PURPOSE  Sent by DM to request the set of retreivable parameters.
         Parameters referred to here are the CAI's settable and
         retreival parameters listed in section 6.4.5 and Appendix E.

RESPONSE DMSS places current value of all parameters in a diag_parm_
         get_rsp_type packet and sends it back.
         

============================================================================*/
typedef struct {
  byte                cmd_code;               /* Command code */
} diag_parm_get_req_type;

/*===========================================================================

PACKET   diag_parm_set_req_type

ID       DIAG_PARM_SET_F

PURPOSE  Sent by DM to set one of the retreivable parameters.
         Parameters referred to here are the CAI's settable and
         retreival parameters listed in section 6.4.5 and Appendix E.

RESPONSE DMSS replaces current value of the given parameter with the one
         supplied, and sends a diag_parm_set_rsp_type packet back.
         

============================================================================*/
typedef struct {
  byte                cmd_code;               /* Command code               */
  int                 parm_id;                /* Parameter value, from
                                                 cai.h.  A parm_id of 0 will
                                                 cause ALL parmameters to
                                                 be cleared.                */
  dword               parm_value;             /* New value for parameter    */
} diag_parm_set_req_type;


/*==========================================================================

PACKET   diag_nv_read_req_type

ID       DIAG_NV_READ_F

PURPOSE  Sent by DM to request the value of some NV item.

RESPONSE DMSS reads the NV item and returns it in a diag_nv_read_rsp
         (which uses the same packet id, DIAG_NV_READ)

============================================================================*/
typedef struct
{
 byte                cmd_code;                 /* Command code */
// nv_items_enum_type  item;                     /* Which item   */
  WORD               item;                     /* Which item   */
 nv_item_type        item_data;                /* Item itself  */
// nv_stat_enum_type   nv_stat;                  /* Status of operation */
  WORD               nv_stat;                  /* Status of operation */
} diag_nv_read_req_type;

/*==========================================================================

PACKET   diag_nv_write_req_type

ID       DIAG_NV_WRITE_F

PURPOSE  Sent by DM to cause DMSS to write the value of some NV item.

RESPONSE DMSS reads the NV item and returns it in a diag_nv_write_rsp
         (which uses the same packet id, DIAG_NV_WRITE_F)

============================================================================*/
typedef struct
{
 byte                cmd_code;                 /* Command code */
// nv_items_enum_type  item;                     /* Which item   */
 WORD                item;                     /* Which item   */
 nv_item_type        item_data;                /* Parameters   */
// nv_stat_enum_type   nv_stat;                  /* Status of operation */
 WORD                nv_stat;                  /* Status of operation */
} diag_nv_write_req_type;


/*==========================================================================

PACKET   diag_reg_req_type

ID       DIAG_REGIS_F

PURPOSE  Sent by external device to identify itself to the DMSS.  This packet
         is optional, and a default device is assumed if no registration
         is received.

RESPONSE DMSS sets the device, replies.

===========================================================================*/
typedef struct
{
  byte               cmd_code;
  word                    dev;
} diag_reg_req_type;

/*===========================================================================

PACKET   diag_config_req_type

ID       DIAG_CONFIG_F

PURPOSE  Sent by DM to configure Power Adjustment tables

RESPONSE DMSS configures table according to command

===========================================================================*/
#if 0
typedef struct
{
  byte               cmd_code;
  conf_hdr_type           hdr;            /* Configuration header block */
  conf_data_type         data;            /* Configuration data block */
} diag_conf_req_type;
#endif


/*===========================================================================

PACKET   diag_control_req_type

ID       DIAG_CONTROL_F

PURPOSE  Sent by DM to direct the DMSS to go offline or reset

RESPONSE DMSS changes mode or resets

===========================================================================*/
typedef enum {
  MODE_OFFLINE_A_F = 0  ,       /* Go to offline analog */
  MODE_OFFLINE_D_F = 1  ,       /* Go to offline digital */
  MODE_RESET_F     = 2  ,       /* Reset. Only exit from offline */ 
  MODE_FTM_F       = 3  ,       /* FTM mode - if supported */
  MODE_ONLINE_F    = 4  ,       /* Online mode - if supported */
  MODE_LPM_F       = 5  ,       /* LPM mode - if supported */
  MODE_MAX_F        		 /* Last (and invalid) mode enum value */
} mode_enum_type;


typedef struct {
  byte               cmd_code;
//  mode_enum_type     mode;
  WORD               mode;
} diag_control_req_type;


/*===========================================================================

PACKET   diag_ser_reset_req_type

ID       DIAG_SER_RESET_F

PURPOSE  Sent by DM to direct the DMSS reset the SER counts

RESPONSE DMSS resets counts and sends reply packet acknowledging the action

===========================================================================*/

typedef struct
{
  byte cmd_code;
    /* Command code */
} diag_ser_reset_req_type;


/*===========================================================================

PACKET   diag_ser_report_req_type

ID       DIAG_SER_REPORT_F

PURPOSE  Sent by DM to direct the DMSS to report the SER counts.  They
         are not reset.

RESPONSE DMSS send reply packet containing the counts.

===========================================================================*/
typedef struct
{
  byte cmd_code;
    /* Command code */
} diag_ser_report_req_type;

/*===========================================================================

PACKET   diag_test_req_type

ID       DIAG_TEST_F

PURPOSE  Sent by DM to direct the DMSS to perform a specified test.

RESPONSE DMSS performs the test, then responds.

===========================================================================*/
#if 0
typedef struct {
  byte                  cmd_code;
  diag_test_enum_type   test_code;
  diag_test_parm_type   parm;
} diag_test_req_type;
#endif

/*===========================================================================

PACKET   diag_dipsw_req_type

ID       DIAG_DIPSW_F

PURPOSE  Sent by DM to retreive the current dip switch settings

RESPONSE DMSS performs the test, then responds.

===========================================================================*/
typedef struct {
  byte                  cmd_code;
  word                  switches;
} diag_dipsw_req_type;


/*===========================================================================

PACKET   diag_voc_pcm_lb_type

ID       DIAG_VOC_PCM_LB_F

PURPOSE  Sent by DM to start/stop vocoder PCM loopback.

RESPONSE DMSS sends command to vocoder, then replies.

===========================================================================*/
typedef struct {
  byte                  cmd_code;
  boolean               pcm_lb;           /* TRUE => start, FALSE => stop */
} diag_voc_pcm_lb_type;

/*===========================================================================

PACKET   diag_voc_pkt_lb_type

ID       DIAG_VOC_PKT_LB_F

PURPOSE  Sent by DM to start/stop vocoder PKT loopback.

RESPONSE DMSS sends command to vocoder, then replies.

===========================================================================*/
typedef struct {
  byte                  cmd_code;
  boolean               pkt_lb;           /* TRUE => start, FALSE => stop */
} diag_voc_pkt_lb_type;

/*===========================================================================

PACKET   diag_orig_req_type

ID       DIAG_ORIG_F

PURPOSE  Sent by DM to originate a call.

RESPONSE DMSS originates a call using the specified number.

===========================================================================*/

typedef struct
{
  byte cmd_code;       /* Command code */
  byte cnt;            /* number of digits in dialed_digits array */
  char dialed_digits[ NV_MAX_DIAL_DIGITS ];
  word so;
    /* desired service option - 0 = Reserved,  1 = Voice (IS96A), 2 = Loopback, 
                  8001 = Voice (IS96), 8002 = Markov, 8003 = Data (see cai.h) */
} diag_orig_req_type;

/*===========================================================================

PACKET   diag_end_req_type

ID       DIAG_END_F

PURPOSE  Sent by DM to end a call.

RESPONSE DMSS ends the current call.

===========================================================================*/
typedef struct
{
  byte cmd_code;    /* Command code */
} diag_end_req_type;

/*===========================================================================

PACKET   diag_dload_req_type

ID       DIAG_DLOAD_F

PURPOSE  Sent by external device to initiate a code download.

RESPONSE DMSS prepares to receive download. Packet acknowledged,  but
         normal processing ceases.

===========================================================================*/
typedef struct
{
  byte cmd_code;            /* Command code */
} diag_dload_req_type;



/*===========================================================================

PACKET   diag_tmob_req_type

ID       DIAG_TMOB_F

PURPOSE  Sent by external device to give a command to a test mobile.

RESPONSE Test Mobile takes appropriate action, send results or ack.

NOTE     Only sent by Tester DM and only processed by Tester Mobile.         

===========================================================================*/
#if 0
typedef struct
{
  byte cmd_code;              /* Command code */
  tmob_cmd_type   tmob_cmd;   /* Test Mobile command */
} diag_tmob_req_type;
#endif


/*===========================================================================

PACKET   diag_seq_num_req_type

ID       DIAG_SEQ_NUM_F

PURPOSE  Sent by external device to request that sequence numbers be included
         in packets.

RESPONSE The identical packet will be sent in response.

===========================================================================*/
typedef struct
{
  byte cmd_code;              /* Command code */
} diag_seq_num_req_type;


/*===========================================================================

PACKET   diag_sleep_req_type

ID       DIAG_SLEEP_F

PURPOSE  Sent by external device to request that the portable stop sleeping,
         or resume sleeping

RESPONSE The diag_sleep_rsp_type will be sent in response

===========================================================================*/
typedef struct
{
  byte cmd_code;              /* Command code */
  boolean sleep_mode;         /* 0 = turn sleeping off, 1 = turn it on */
} diag_sleep_req_type;



//  Kim Yang-Ho ==>

/*===========================================================================

PACKET   diag_systime_req_type

ID       DIAG_SYSTIME_F

PURPOSE  Sent by external device to obtain System Time from the mobile.

RESPONSE The diag_systime_rsp_type will be sent in response.  If the
         ping_cts field of the request was nonzero, the CTS pin on the
         serial port will be momentarily asserted at the specified
         System Time.

===========================================================================*/
typedef struct
{
  byte cmd_code;              /* Command code */
  boolean ping_cts;           /* 1 = ping the CTS line, 0 = don't */
} diag_systime_req_type;

#if(LDP200_CAL)
/*===========================================================================

PACKET   diag_rxcal_req_type

ID       DIAG_RXCAL_F

PURPOSE  Sent by DM to obtain rx_agc characteristic data from the phone.

RESPONSE The diag_rxcal_rsp_type will be sent in response.

===========================================================================*/
typedef struct
{ byte cmd_code;              /* Command code */
  byte set_val;               /* Test Mobile command
                                 This can have 0 through 16.
                                  0  : -21dB
                                  .
                                  .
                                  16 : -106dB
                              */
  byte cal_start_val;
  byte cal_stop_val;
} diag_rxcal_req_type;
/*===========================================================================

PACKET   diag_txcal_req_type

ID       DIAG_TXCAL_F

PURPOSE  Sent by DM to obtain tx_agc characteristic data from the phone.

RESPONSE The diag_txcal_rsp_type will be sent in response.

===========================================================================*/
typedef struct
{
  byte cmd_code;              /* Command code */
  int set_val;                /* tx agc value to be set */
  byte txcal_or_hdet;         /* 0 : command to read the hdet value from ADC
                                 1 : command only to set tx agc to set_val
                              */
  byte cdma_or_fm;            /* 0 : cdma
                                 1 : fm
                                 2 : fsg (fm_freq_sense_gain)
                                 3 : cal_test_mode
                              */
} diag_txcal_req_type;
#endif // end of LDP200_CAL


/*===========================================================================

PACKET   diag_state_req_type

ID       DIAG_STATE_F

PURPOSE  Sent by external device to obtain the current state of operation
         the phone is in.

RESPONSE The diag_state_rsp_type will be sent in response.

===========================================================================*/
typedef struct
{
  byte cmd_code;              /* Command code */
} diag_state_req_type;


/*===========================================================================

PACKET   diag_pilot_sets_req_type

ID       DIAG_PILOT_SETS_F

PURPOSE  Sent by external device to obtain the current contents of the 
         various pilot sets.

RESPONSE The diag_pilot_sets_rsp_type will be sent in response.

===========================================================================*/
typedef struct
{
  byte cmd_code;              /* Command code */
} diag_pilot_sets_req_type;


/*===========================================================================

PACKET   diag_spc_req_type

ID       DIAG_SPC_F

PURPOSE  Sent by external device to enter the Service Programming Code,
         to then allow Service Programming.

RESPONSE The diag_spc_rsp_type will be sent in response.

===========================================================================*/
typedef struct
{
  byte cmd_code;              /* Command code */
  nv_sec_code_type sec_code;  /* The security code */
} diag_spc_req_type;

/*===========================================================================

PACKET   diag_parm_get2_req_type

ID       DIAG_PARM_GET2_F

PURPOSE  Sent by DM to request the set of retreivable parameters.
         Parameters referred to here are the CAI's settable and
         retreival parameters listed in section 6.4.5 and Appendix E.
         This packet includes the MUX2 parameters listed in 6.4.5.2

RESPONSE DMSS places current value of all parameters in a diag_parm_
         get2_rsp_type packet and sends it back.
         

============================================================================*/
typedef struct {
  byte                cmd_code;               /* Command code */
} diag_parm_get2_req_type;

// Kim Yang-Ho <==

/*===========================================================================

PACKET   diag_dload_write_req_type

ID       DLOAD_WRITE_F

REF.     dloadm2i.typ, dloadm2.asm

PURPOSE  Sent by Dload program to write codes

RESPONSE Dload program order to DMSS for its action.

===========================================================================*/

//KV7000-2003.2.7 by dune
#define         TX_BUF_LEN       256
//#define         TX_BUF_LEN       512
//02.09.17 by kok
//#define           TX_BUF_LEN       3072

typedef struct
{
  byte cmd_code;
  byte addr_1st;
  byte addr_2nd;
  byte addr_3rd;
  byte len_msb;
  byte len_lsb;
  byte tx_buf[TX_BUF_LEN];
} diag_dload_write_req_type;

/*===========================================================================

PACKET   diag_dload_read_req_type
=============================================================================*/
//#define         RX_BUF_LEN       256
typedef struct
{
  byte cmd_code;
  byte addr_1st;
  byte addr_2nd;
  byte addr_3rd;
  byte len_msb;
  byte len_lsb;
  //byte rx_buf[RX_BUF_LEN];
} diag_dload_read_req_type;

/*===========================================================================

PACKET   diag_dload_erase_req_type

ID       DLOAD_ERASE_F

REF.     dloadm2i.typ, dloadm2.asm

PURPOSE  Sent by Dload program to erase datas

RESPONSE Dload program order to DMSS for action.

===========================================================================*/
typedef struct
{
  byte cmd_code;
  byte addr_1st;
  byte addr_2nd;
  byte addr_3th;
  byte len_msb;
  byte len_lsb;
} diag_dload_erase_req_type;

/*===========================================================================

PACKET   diag_dload_go_req_type

ID       DLOAD_GO_F

REF.     dloadm2i.typ, dloadm2.asm

PURPOSE  Sent by Dload program to going to code address

RESPONSE Dload program order to DMSS for its action.

===========================================================================*/
typedef struct
{
  byte cmd_code;
  byte seg_msb;
  byte seg_lsb;
  byte off_msb;
  byte off_lsb;
} diag_dload_go_req_type;

/*===========================================================================

PACKET   diag_dload_noop_req_type

ID       DLOAD_NOOP_F

REF.     dloadm2i.typ, dloadm2.asm

PURPOSE  Sent by Dload program to test for com line.

RESPONSE Dload program order to DMSS for its action.

===========================================================================*/
typedef struct
{
  byte cmd_code;
} diag_dload_noop_req_type;

/*===========================================================================

PACKET   diag_dload_ferase_req_type

ID       DLOAD_FLASH_ERASE_F

REF.     dloadm2i.typ, dloadm2.asm

PURPOSE  Sent by Dload program to test for com line.

RESPONSE Dload program order to DMSS for its action.

===========================================================================*/
typedef struct
{
  byte cmd_code;
  byte addr_1st;
  byte addr_2nd;
  byte addr_3th;
} diag_dload_ferase_req_type;

//KV7000-2003.2.7 by dune
typedef struct
{
  byte cmd_code;
  byte addr_1st;
  byte addr_2nd;
  byte addr_3rd;
  byte addr_4th;
} diag_dload_ferase32_req_type;
//End by dune
/*===========================================================================

PACKET   diag_dload_param_req_type

ID       DLOAD_PARAM_F

REF.     dloadm2i.typ, dloadm2.asm

PURPOSE  Sent by Dload program to check parameter of DMSS

RESPONSE Dload program order to DMSS for its action.

===========================================================================*/
typedef struct
{
  byte cmd_code;
} diag_dload_param_req_type;
/*===========================================================================
PACKET   diag_dload_flash_id_req_type

ID       DLOAD_FLASH_ID_F

REF.     dloadm2i.typ, dloadm2.asm

PURPOSE  Sent by Dload program to check manufacturer & device code of the Flash

RESPONSE Dload program order to DMSS for its action.

===========================================================================*/
typedef struct
{
  byte cmd_code;
} diag_dload_flash_id_req_type;
/*===========================================================================
PACKET   diag_dload_flash_id_req_type

ID       DLOAD_FLASH_ID_SET_F

REF.     dloadm2i.typ, dloadm2.asm

PURPOSE  Sent by Dload program to inform 2main1.bin flash ID

RESPONSE 3main1.bin echoes. 

===========================================================================*/
typedef struct
{
  byte cmd_code;
  byte manufac_msb;
  byte manufac_lsb;
  byte device_msb;
  byte device_lsb;
  byte erase_bootblck;
} diag_dload_flash_id_set_req_type;

/*===========================================================================
PACKET   diag_dload_misc_cmd_req_type
            
ID       DLOAD_MISC_CMD_F

REF.     dloadm2i.typ, dloadm2.asm

PURPOSE  Sent by Dload program to change bank,unprotect FLASH MEMORY for writing

RESPONSE 3main1.bin echoes. 

===========================================================================*/
typedef struct
{
  byte cmd_code;
  byte what_to_do; /* 0 : change bank , 1 : unprotect, 3 : Clear status Register*/ 
  byte which_bank; /* meaningless when what_to_do is not 0*/ 
} diag_dload_misc_cmd_req_type;


/*===========================================================================

PACKET   diag_pr_list_wr_req_type

ID       DIAG_PR_LIST_WR_F

PURPOSE  Sent by external device to write a Preferred Roaming List to
         the phone.

RESPONSE The diag_pr_list_wr_rsp_type will be sent in response.

===========================================================================*/
#define DIAG_PR_LIST_BLOCK_SIZE 40   /* Size in bytes of the PR_LIST block */

typedef struct
{
  byte cmd_code;                      /* Command code */
  byte seq_num;                       /* Sequence number */
  byte more;                          /* More to come? */
  byte nam;                           /* which NAM this is associated with */
  word num_bits;                      /* length in bits of valid data */
  byte pr_list_data[DIAG_PR_LIST_BLOCK_SIZE];  /* The block of PR_LIST */
} diag_pr_list_wr_req_type;


//120->40으로 변경 by LeeKH 2001.3.29
//40-)120 by kok 02.12.16
#define DIAG_PR_LIST_BLOCK_SIZE_3000 120   /* Size in bytes of the PR_LIST block */

typedef struct
{
  byte cmd_code;                      /* Command code */
  byte seq_num;                       /* Sequence number */
  byte more;                          /* More to come? */
  byte nam;                           /* which NAM this is associated with */
  word num_bits;                      /* length in bits of valid data */
  byte pr_list_data[DIAG_PR_LIST_BLOCK_SIZE_3000];  /* The block of PR_LIST */
} diag_pr_list_wr3000_req_type;


/*===========================================================================

PACKET   diag_pr_list_rd_req_type

ID       DIAG_PR_LIST_RD_F

PURPOSE  Sent by external device to read a Preferred Roaming List from
         the phone.

RESPONSE The diag_pr_list_rd_rsp_type will be sent in response.

===========================================================================*/
typedef struct
{
  byte cmd_code;                      /* Command code */
  byte seq_num;                       /* Sequence number */
  byte nam;                           /* PR_LIST for this NAM */
} diag_pr_list_rd_req_type;

/////////////////////////////////////////////////////////////////////////////
//               사용하지 않아 막음 by LeeKH 2002.3.30
//   왜냐하면 Pc sync쪽 Structure및 Command가 많아 바뀌었으므로 
//   대신 현재 Pc sync에서 사용하고 있는 structure및 command를 사용한다
/*==========================================================================

PACKET   diag_pim_req_type

ID       DIAG_NV_READ_F

PURPOSE  Sent by DM to request the value of some NV item.

RESPONSE DMSS reads the NV item and returns it in a diag_nv_read_rsp
         (which uses the same packet id, DIAG_NV_READ)

============================================================================*/
//#ifdef INCLUDE_PIM_COM_FUNC /* Ryu 1999/1/26 start */
/*
#define				PC_SYNC_START				2
#define				PC_SYNC_END					3
#define				PIM_ITEM_WRITE				0
#define				PIM_ITEM_READ				1

typedef union
{
	// 1999/3/2 phone에 저장되어 있는 PIM ITEM의 ID값들
	boolean used_pim_id[200+80];

	pb_field_type pb_item;
	sc_field_type sc_item;
}pim_field_type;

typedef  struct
{
  byte                cmd_code;
  byte				  pim_code;
  // 1999/3/2 PC Application에 저장된 전화부/스케쥴 갯수가 저장된 값 
  int2 pb_num;
  int2 sc_num;
  // 1999/3/2 PC에서 요구하는 PIM item ID
  word item_id;
  pim_field_type      item_data;
} diag_pim_req_type;

typedef  struct
{
  byte cmd_code;                               // Command code 
  byte pim_code;
  byte return_code;  
  byte dummy;
  // 1999/3/2 PC Application에 저장된 전화부/스케쥴 갯수가 저장된 값 
  int2 pb_num;
  int2 sc_num;
  // 1999/3/2 PC에서 요구하는 PIM item ID
  word item_id;
  pim_field_type item_data;
} diag_pim_rsp_type; */
////////////////////////////////////////////////////사용하지 않아 막음 by LeeKH 2002.3.30



/*--------------------------------------------------------------------------
   Device types that may talk to the diag task.  These masks are used to
   define permissions for packet processing in the dispatch table.

   Until a registration packet is received, DEV_UNKNOWN is assumed.
   
--------------------------------------------------------------------------*/
#define DEV_UNKNOWN   0x0001  /* Unknown device type. */
#define DEV_DM        0x0002  /* Only a Diagnostic Monitor may request
                                 this packet. */
#define DEV_ANY       0xFFFF  /* Any device may request this packet */
#define DEV_NONE      0x0000  /* No device may request this packet --
                                 this disables processing of the packet 
                                 type */
         
/*---------------------------------------------------------------------------
   Operating modes for packet processing.  These masks are used to define
   permissions for packet processing in the dispatch table.
---------------------------------------------------------------------------*/
#define MODE_OFF_DIG  0x0001  /* Packet accepted in offline-digital        */
#define MODE_OFF_ANA  0x0002  /* Packet accepted in offline-analog         */
#define MODE_ONLINE   0x0004  /* Packet accepted in online                 */
#define MODE_ANY      0xFFFF  /* Packet may be processed in any mode.      */

#define MODE_OFFLINE  ( MODE_OFF_DIG | MODE_OFF_ANA ) 
                              /* Packet accepted in either offline mode    */

/*===========================================================================

PACKET   diag_fs_op_req_type

ID       DIAG_FS_OP_F

PURPOSE  This message requests a filesystem operation.  This message contains
         sub-commands to specify which file system operation to perform.
         It is a variable length request message - depending on the file
         system operation.

RESPONSE The diag_fs_op_rsp_type will be sent in response.

===========================================================================*/
/*--------------------------------------------------------------
   Generic structure definitions used in multiple operations.
--------------------------------------------------------------*/
		  
//Refurbish할 경우 packet command로 efs를 clear할때 사용 by LeeKH 2002.7.27
typedef struct {
   byte cmd_code;        /* Command code */
    byte what_to_do;
   word what_1;
   int2  what_2;
   byte what_3;
   byte what_4;
   int1 what_5;  /*cal_log, cal_3000*/
} diag_misc_cal_req_type;	


#ifndef LGE_POPUP_TEST // bbkcap TEST
/*============================================================================
// Added by BBK 2008.4.25			  

PACKET   diag_test_popup_req_type
ID       DIAG_TEST_POPUP_F

============================================================================*/
typedef  struct
{
  byte cmd_code;               /* Command code */
  byte sub_cmd_code;
  byte reject_cause;          
} diag_test_popup_req_type;
#endif

//////////////KYH	


typedef struct{
  BYTE cmd_code;
  BYTE subsys_id;
  WORD subsys_cmd;
}  diag_ftm_rsp_pkt_type;

typedef struct
{
	diagpkt_subsys_header_type			hdr; 
} mclog_diag_state_query_req_type;			


typedef byte sys_network_name_coding_scheme_type_e_type;
typedef int sys_time_zone_type;

#define SYS_MAX_SHORT_NAME_CHARS      255
#define SYS_MAX_FULL_NAME_CHARS       255


typedef byte sys_lsa_identity_type_e_type;

typedef byte sys_daylight_saving_adj_e_type;


typedef struct
{
  byte                                identity[3];
} diag_sys_plmn_id_s_type;
typedef struct 
{
  uint8                                        length;
  sys_network_name_coding_scheme_type_e_type   coding_scheme;
  boolean                                      add_country_initials;
  uint8                                        name[SYS_MAX_FULL_NAME_CHARS];
} diag_sys_network_full_name_s_type;
typedef struct 
{
  uint8                                       length;
  sys_network_name_coding_scheme_type_e_type  coding_scheme;
  boolean                                     add_country_initials;
  uint8                                       name[SYS_MAX_SHORT_NAME_CHARS];
} diag_sys_network_short_name_s_type;
typedef struct
{
  uint8                                     year;
  uint8                                     month;
  uint8                                     day;
  uint8                                     hour;
  uint8                                     minute;
  uint8                                     second;
  sys_time_zone_type                        time_zone;
} diag_sys_time_and_time_zone_s_type;
typedef struct 
{
  sys_lsa_identity_type_e_type              type;
  uint8                                     identity[3];
} diag_sys_lsa_identity_s_type;


typedef struct
{
  /**
  ** Flags that indicate whether the particular mm information is
  ** available.
  **/
  boolean                                   plmn_avail;
  boolean                                   full_name_avail;
  boolean                                   short_name_avail;
  boolean                                   univ_time_and_time_zone_avail;
  boolean                                   time_zone_avail;
  boolean                                   lsa_identity_avail;
  boolean                                   daylight_saving_adj_avail;

  diag_sys_plmn_id_s_type                        plmn;
  diag_sys_network_full_name_s_type              full_name;
  diag_sys_network_short_name_s_type             short_name;
  diag_sys_time_and_time_zone_s_type             univ_time_and_time_zone;
  sys_time_zone_type                        time_zone;
  diag_sys_lsa_identity_s_type                   lsa_identity;
  sys_daylight_saving_adj_e_type            daylight_saving_adj;
}diag_sys_mm_information_s_type;



typedef struct IMH_S
{
   byte message_set;
   byte message_id;
   byte message_len_lsb;
   byte message_len_msb;
} IMH_T;
typedef struct
{
   IMH_T                   message_header;
// byte                    l3_message_length;
   byte                    layer3_message[MAX_OCTETS_L3_MESSAGE];
} rr_data_ind_T;


typedef union mm_int_cmd_type_tag {
   IMH_T hdr;
   rr_data_ind_T                    rr_data_ind;
} mm_int_cmd_type_T;

typedef struct {

   q_link_type      link;

   q_link_type		dummy;	// 8byte align 되어 있는 모델이 있으므로 adjust 용으로 추가한다. 

   mm_int_cmd_type_T cmd;

}  mm_cmd_type;

typedef  struct
{
  byte			cmd_code;               /* Command code */
  bool			plmn_avail;
  byte			plmn_identity[3];
  mm_cmd_type 		 mm_cmd_message;	//byte mm_cmd_message[82];
} diag_time_test_req_type;

#define  RRC_MAX_MCC_DIGITS                3
#define  RRC_MAX_MNC_DIGITS                3
#define  RRC_MAX_GSMMAP_LAC_LENGTH         2   /* Length of LAC in bytes */

typedef struct
{
  byte mcc[RRC_MAX_MCC_DIGITS];
  byte num_mnc_digits;
  byte mnc[RRC_MAX_MNC_DIGITS];
}rrc_plmn_identity_type;

typedef struct
{
  uint32 cell_id;
  rrc_plmn_identity_type plmn_id;
  uint8                     lac[RRC_MAX_GSMMAP_LAC_LENGTH];
  uint8                     dummy[2];	// arm code에서는 4byte align으로 맞춰줘서 size 16으로 맞춰주기 위해 추가.
} cell_info_type;

typedef  struct
{
  byte cmd_code;               /* Command code */
  cell_info_type 		 cell_info;
} diag_cell_info_req_type;	  

typedef enum{
	LGE_TESTMODE_VERSION = 0,
	LGE_TESTMODE_LCD = 1,
	LGE_TESTMODE_LCD_CAL = 2,
	LGE_TESTMODE_MOTOR = 3,
	LGE_TESTMODE_ACOUSTIC = 4,
	LGE_TESTMODE_XO_LOGGING = 6,
	LGE_TESTMODE_CAMERA = 7,
	LGE_TESTMODE_IRDA_FMRT_FINGER_UIM = 13,
	LGE_TESTMODE_KEYTEST = 22,
	LGE_TESTMODE_EXT_SOCKET_MEM = 23,
	LGE_TESTMODE_BLUETOOTH_TESTMODE = 24,
	LGE_TESTMODE_BATT_LEVEL = 25,
	LGE_TESTMODE_MP3 = 27,
	LGE_TESTMODE_FM_TRANCEIVER = 28,
	LGE_TESTMODE_HALL_IC_TEST = 30,
	LGE_TESTMODE_ACCEL_SENSOR = 31,
	LGE_TESTMODE_NFC = 32,
	LGE_TESTMODE_WIFI = 33,
	LGE_TESTMODE_TSENS_COUNT = 34,
	LGE_TESTMODE_TSENS = 35,
	LGE_TESTMODE_MANUAL_MODE = 36,
	LGE_TESTMODE_FORMAT_MEMORY_TEST = 38,
	LGE_TESTMODE_3D_ACCEL = 39,
	LGE_TESTMODE_KEYCODE = 40,
	LGE_TESTMODE_MEMORY_VOLUME_CKECK = 41,
	LGE_TESTMODE_SLEEP_MODE = 42,
	LGE_TESTMODE_SPEAKER_PHONE = 43,
	LGE_TESTMODE_VIRTUAL_SIM = 44,
	LGE_TESTMODE_PHOTO_SENSOR = 45,
	LGE_TESTMODE_VCO_SELF_TUNNING_TEST = 46,
	LGE_TESTMODE_MRD_USB = 47,
	LGE_TESTMODE_TEST_SCRIPT = 48,
	LGE_TESTMODE_PROXIMITY_SENSOR = 49,
	LGE_TESTMODE_FRST_TEST = 50,
	LGE_TESTMODE_VOLUME_LEVEL = 51,
	LGE_TESTMODE_USB_PATH_CHANGE = 56,
	LGE_TESTMODE_FBOOT = 58,
	LGE_TESTMODE_MAX_CURRENT_CHECK = 59,
	LGE_TESTMODE_LED = 60,
	//LGE_TESTMODE_LTE_LED = 60,                    
	LGE_TESTMODE_CHANGE_RFCALMODE = 61,
	LGE_TESTMODE_MIMOANTCHECK = 62,
	LGE_TESTMODE_SELECT_MIMO_ANT = 62,
	LGE_TESTMODE_EMERGENCY_CALL = 63,
	LGE_TESTMODE_LTE_CALL = 64,
	LGE_TESTMODE_USB_MODE_CHANGE = 65,
	LGE_TESTMODE_PID_READWRITE = 70,
	LGE_TESTMODE_SW_VERSION = 71,
	LGE_TESTMODE_IMEI = 72,
	LGE_TESTMODE_IMPL = 73,
	LGE_TESTMODE_SIM_LOCK_TYPE = 74,
	LGE_TESTMODE_UNLOCK_CODE = 75,
	LGE_TESTMODE_IDDE = 76,
	LGE_TESTMODE_FULL_SIGNATURE = 77,
	LGE_TESTMODE_NT_CODE = 79,
	LGE_TESTMODE_SIMID = 81,
	LGE_TESTMODE_CAL_CHECK = 82,
	LGE_TESTMODE_BLUETOOTH_RW = 83,
	LGE_TESTMODE_THEME = 86,
	LGE_TESTMODE_MAC_READWRITE = 88,
	LGE_TESTMODE_BOOT_CODE_PROTECTION_LOCK = 89,
	LGE_TESTMODE_CRC = 91,
	LGE_TESTMODE_GYRO_ACCEL_CAL = 93,
	LGE_TESTMODE_CURRENT_LIMIT = 94,
	LGE_TESTMODE_RESET_PRODUCTION = 96,
	LGE_TESTMODE_VIRTUAL_SIM_LOCK_TEST = 97,
	LGE_TESTMODE_FOTA_ID = 98,
	LGE_TESTMODE_KEY_LOCK = 99,
	LGE_TESTMODE_GYRO_SENSOR = 101,
	LGE_TESTMODE_COMPASS_SENSOR = 102,
	LGE_TESTMODE_GNSS = 103,
	LGE_TESTMODE_SERIAL_NUMBER = 104,
	LGE_TESTMODE_POWER_RESET = 105,
	LGE_TESTMODE_MLT = 106,
	LGE_TESTMODE_ONESEG = 108,
	LGE_TESTMODE_QFUSE = 109,
	LGE_TESTMODE_APSLEEP = 110,
	LGE_TESTMODE_FELICA = 111,
	LGE_TESTMODE_SKD = 113,
	LGE_TESTMODE_DRM = 114,
	LGE_TESTMODE_MSN = 115,
	LGE_TESTMODE_LCD_MFT = 116,
	LGE_TESTMODE_LED_MFT = 117,
	LGE_TESTMODE_CAMERA_MFT = 118,
	LGE_TESTMODE_CAMCORDER_MFT = 119,
	LGE_TESTMODE_KEYTEST_MFT = 120,
	LGE_TESTMODE_ALC_SENSOR = 122,
	LGE_TESTMODE_TOUCH_DRAW = 124,
	LGE_TESTMODE_MEID = 125,
	LGE_TESTMODE_WIFIHT40 = 127,
	LGE_TESTMODE_BLUETOOTH_LE = 128,
	LGE_TESTMODE_AATSET = 130,
	LGE_TESTMODE_LB_CALL = 131,
	LGE_TESTMODE_MODEL_NAME = 132,
	LGE_TESTMODE_HEADSET = 133,
	LGE_TESTMODE_SIMIMSI = 134,
	LGE_TESTMODE_BAROMETER_SENSOR = 135,
	LGE_TESTMODE_BTWIFI_MFT = 136,
	LGE_TESTMODE_LOGSAVE = 137,
	LGE_TESTMODE_MMB = 138,
	LGE_TESTMODE_WRFT = 140,
	LGE_TESTMODE_MINIOS_BOOTCHECK = 142,
	LGE_TESTMODE_MTS = 143,
	LGE_TESTMODE_IRRC_TEST = 144,
	LGE_TESTMODE_WIFI_11AC_2_4 = 145,
	LGE_TESTMODE_WIFI_11AC_5 = 146,
	LGE_TESTMODE_TDMB = 147,
	LGE_TESTMODE_BOOTLOADER_UNLOCK = 148,
	LGE_TESTMODE_DEVICE_ID = 153,
	LGE_TESTMODE_ETS = 154,
	LGE_TESTMODE_SPT = 155,
	LGE_TESTMODE_CP_USB = 156,
	LGE_TESTMODE_KPH = 160,
	LGE_TESTMODE_SKU = 167,
	LGE_TESTMODE_WIFI_MIMO = 168,
	LGE_TESTMODE_MEDIASCANNING_COMPLETE_CHECK = 169,
	LGE_TESTMODE_BUYER_READWRITE = 172,
	LGE_TESTMODE_CAP_SENSOR = 173,
	LGE_TESTMODE_MODEM_CHECK = 174,
	LGE_TESTMODE_SET_REVISION = 175,
	LGE_TESTMODE_ATMOSPHERE_SENSOR = 176,
	LGE_TESTMODE_PATTERN_DISPLAY = 177,
	LGE_TESTMODE_NV = 178,
	LGE_TESTMODE_CAT_TEST = 179,
	LGE_TESTMODE_GENESIS_CMD = 181,
	LGE_TESTMODE_CHANGE_WTR = 180,
	LGE_TESTMODE_PRE_WIFI_TEST = 182,
	LGE_TESTMODE_PPG_SENSOR = 183,

	// [lg-atd_S] Vision Test Command 184~193      
	LGE_TESTMODE_VISIONTEST_184 = 184,
	LGE_TESTMODE_VISIONTEST_185 = 185,
	LGE_TESTMODE_VISIONTEST_186 = 186,
	LGE_TESTMODE_VISIONTEST_187 = 187,
	LGE_TESTMODE_VISIONTEST_188 = 188,
	LGE_TESTMODE_VISIONTEST_189 = 189,
	LGE_TESTMODE_VISIONTEST_190 = 190,
	LGE_TESTMODE_VISIONTEST_191 = 191,
	LGE_TESTMODE_VISIONTEST_192 = 192,
	LGE_TESTMODE_VISIONTEST_193 = 193,
	// [lg-atd_E] Vision Test Command 184~193      

	LGE_TESTMODE_BACKCOVER_TEST = 194,
	LGE_TESTMODE_DIAGPORT_ENABLE = 195,
	LGE_TESTMODE_ENCRYPTION = 196,
	LGE_TESTMODE_UTM_WIRELESS_CMD = 197,
	LGE_TESTMODE_FSM = 198,
	LGE_TESTMODE_DUALISTIC_CHECK = 199,
	LGE_TESTMODE_AOV = 201,
	LGE_TESTMODE_FINGERPRINT = 202,
	LGE_TESTMODE_PWM_MODE = 203,
	LGE_TESTMODE_SAAT = 204,
	LGE_TESTMODE_FSG_WRITE_PROTECTION = 205,
	LGE_TESTMODE_MINIOS_LIVE_UPDATE = 206,
	LGE_TESTMODE_OPRESIZE = 207,
	LGE_TESTMODE_DEVICETESTP = 223,
	VZW_ATCMD_LOCK_CMD_CODE = 248,
	LGE_TESTMODE_BLUE_FACTORYMODE_CHECK = 333,
	LGE_TESTMODE_KSWITCH_INFO = 334,
	LGE_TESTMODE_EUT_STATUS_PROP = 501,
	LGE_TESTMODE_WRITE_FOTA_PACKAGE = 777,
	LGE_TESTMODE_ID_MAX, 
	LGE_ALIGN_DATA_TYPE_WORD = 0x7FFF   //Modem sorce defined data type to word, but MFC source is defined testmode_cmd_id enum type, so we added last item(0x7FFFF)
}testmode_cmd_id;

typedef struct {
	byte cmd_code;
	testmode_cmd_id subcmd;  //Modem sorce defined data type to word, We changed data type to testmode_cmd_id enum type for coding convinience.
}testmode_request_header_type;


///////////////////////////////////////////////////////////////////////////////
typedef enum {
	FACTORY_RESET_CHECK,
	FACTORY_RESET_COMPLETE_CHECK,
	FACTORY_RESET_STATUS_CHECK,
	FACTORY_RESET_COLD_BOOT,
	FACTORY_RESET_PIF_USER,
	FACTORY_RESET_ERASE_USERDATA = 0x0F, // for NPST dll	
} frst_test_request_id;

/////////////////////////////////////////////////////////////////////////

typedef enum {
	VIRTUAL_SIM_LOCK_TEST_COMMAND = 0,
	VIRTUAL_SIM_LOCK_TEST_COMMAND_2 = 1,
} vsim_lock_test_command_id;

typedef struct
{
	vsim_lock_test_command_id cmd_id;
	byte data[2000];
}vsim_lock_test_request_type;

///////////////////////////////////////////////////////////////////////

typedef union
{
	frst_test_request_id frst_test;
	vsim_lock_test_request_type vsim_lock_test;

}testmode_request_id;


typedef struct
{
	testmode_request_header_type header;
	testmode_request_id id;
} diag_test_mode_req_type;


/////////////////////////////////////////////////////////////////////////////////

typedef struct {
	uint16 item;
	uint16 context;
	nv_item_type        item_data;                /* Item itself  the size of it should be 128*/
	uint16 nv_stat;
}DIAG_NV_WRITE_EXT_F_req_type;;
typedef struct {
	uint16 item;
	uint16 context;
	nv_item_type        item_data;                /* Item itself  the size of it should be 128*/
	uint16 nv_stat;
}DIAG_NV_READ_EXT_F_req_type;;
//add data type if you need..


typedef union {
	DIAG_NV_WRITE_EXT_F_req_type nv_write;
	DIAG_NV_READ_EXT_F_req_type nv_read;
	//add data type if you need..

}subsys_cmd_type;

typedef struct {
	diagpkt_subsys_header_type hdr;
	subsys_cmd_type cmd;
} DIAG_SUBSYS_CMD_F_REQ_TYPE;

typedef struct {
	diagpkt_subsys_header_type hdr;
	subsys_cmd_type cmd;
} DIAG_SUBSYS_CMD_F_RSP_TYPE;

typedef struct {
	byte cmd_code;               /* Command code */
	word cmd_id;
	boolean return_flag;
	rf_diag_param_type param;
}diag_lgit_rf_diag_req_type;

/*===========================================================================

Union of packet types which convey requests from the Diagnostic Monitor to 
   the Mobile

===========================================================================*/

typedef union
{
	byte                       cmd_code;
	ftm_pkt_type					ftm;
	diag_verno_req_type           verno;
	diag_verstr_req_type         verstr;
	diag_esn_req_type               esn;
	diag_peek_req_type             peek;
	diag_pokeb_req_type           pokeb;
	diag_pokew_req_type           pokew;
	diag_poked_req_type           poked;
	diag_vpoke_req_type           vpoke;
	diag_vpeek_req_type           vpeek;
	diag_outp_req_type             outp;
	diag_outpw_req_type           outpw;
	diag_inp_req_type               inp;
	diag_inpw_req_type             inpw;
	diag_status_req_type           stat;
	diag_logmask_req_type       logmask;
	diag_log_req_type               log;
	diag_nv_peek_req_type       nv_peek;
	diag_nv_poke_req_type       nv_poke;
	diag_tagraph_req_type       tagraph;
	diag_markov_req_type         markov;
	diag_markov_reset_req_type  m_reset;
	diag_diag_ver_req_type     diag_ver;
	diag_ts_req_type                 ts;
	diag_ta_parm_req_type       ta_parm;
	diag_msg_req_type           msg_req;
	diag_hs_key_req_type         hs_key;
	diag_hs_lock_req_type       hs_lock;
	diag_screen_req_type     screen_req;
	diag_parm_get_req_type     parm_get;
	diag_parm_set_req_type     parm_set;
	diag_nv_read_req_type       nv_read;
	diag_nv_write_req_type     nv_write;
	diag_reg_req_type               reg;
	//diag_conf_req_type             conf;
	diag_control_req_type          cont;
	diag_err_req_type           err_req;
	diag_err_clr_req_type       err_clr;
	diag_ser_reset_req_type   ser_reset;
	diag_ser_report_req_type ser_report;
	//diag_test_req_type             test;
	diag_dipsw_req_type       dipsw_req;
	diag_voc_pcm_lb_type     vocpcm_req;
	diag_voc_pkt_lb_type     vocpkt_req;
	diag_orig_req_type             orig;
	diag_end_req_type               end;
	diag_dload_req_type           dload;
	//diag_tmob_req_type             tmob;
	diag_seq_num_req_type   seq_num_req;
	diag_sleep_req_type       sleep_req;

	//Kim Yang-Ho ==>
	diag_systime_req_type   systime_req;
	diag_state_req_type       state_req;
	diag_pilot_sets_req_type pilot_sets;
	diag_spc_req_type           spc_req;
	diag_parm_get2_req_type   parm_get2;
	#if(LDP200_CAL)
	diag_rxcal_req_type      rx_cal_req;  /* CDH- insert */
	diag_txcal_req_type      tx_cal_req;  /* CDH- insert */
	#endif
	// Kim Yang-Ho <==

	diag_dload_write_req_type     write;   
	diag_dload_read_req_type       f_read; /* CBK - Insert for dloading code */

	diag_dload_erase_req_type     erase;      /* CBK - Insert for dloading code */
	diag_dload_go_req_type           go;      /* CBK - Insert for dloading code */
	diag_dload_noop_req_type       noop;      /* CBK - Insert for dloading code */

	//KV7000-2003.2.7 by dune  
	//  diag_dload_ferase_req_type   ferase;      /* CBK - Insert for dloading code */
	diag_dload_ferase32_req_type   ferase32;      /* CBK - Insert for dloading code */

	diag_dload_param_req_type     param;      /* CBK - Insert for dloading code */
	diag_dload_flash_id_req_type fid_req;     /* qunam - Insert for dloading code */
	diag_dload_flash_id_set_req_type fid_set_req;
	diag_dload_misc_cmd_req_type dload_misc_req;
	diag_pr_list_wr_req_type  pr_list_wr_req;  // kang add - prlist
	diag_pr_list_rd_req_type  pr_list_rd_req;  // kang add - prlist
	diag_pr_list_wr3000_req_type  pr_list_wr3000_req; 
	// 현재 diagpkt.h 가 오래되어 현재 정의된 형태로 변경 by LeeKH 2002.3.30
	//diag_pim_req_type				   pim_req;
	//pcsync_req_type                      pim_req;

	diag_fs_op_req_type              fs_op;
	//refurbish때 packet을 이용하여 flash clear한다 by LeekH 2002.7.27
	diag_misc_cal_req_type           misc_cal;
	diag_test_mode_req_type  test_mode;  //2003.4.17 KYH TstIrda 해제
#ifndef LGE_POPUP_TEST // bbkcap TEST
	diag_test_popup_req_type	test_popup;
#endif
	mclog_diag_state_query_req_type	mc_diag_req;

	diag_time_test_req_type time_test_req;

	diag_cell_info_req_type cell_info_req;
	diag_test_mode_req_type   testmode_req;
	

	diag_efs2_req_type       efs2_req;

	diag_lgit_rf_diag_req_type   lgit_rf_diag;
	
	DIAG_SUBSYS_CMD_F_REQ_TYPE			subsys_cmd_req;
} diag_req_type;

/*--------------------------------------------------------------------------
  Define the structure for the incoming packet.  The sio services place the
  crc byte into the packet for us, so a buffer will have a packet plus the
  crc.
--------------------------------------------------------------------------*/

typedef struct
{
	diag_req_type		req;
} diag_req_pkt_type;


/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/
/*     Communication from the Mobile to the Diagnostic Monitor             */
/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/*============================================================================

PACKET   diag_verno_rsp_type

ID       DIAG_VERNO_F

PURPOSE  Sent by the DMSS, contains version and date information

============================================================================*/
#define VERNO_DATE_STRLEN 11
#define VERNO_TIME_STRLEN  8
#define VERNO_DIR_STRLEN   8

typedef struct
{
  byte cmd_code;                              /* Command code               */
  char comp_date[ VERNO_DATE_STRLEN ];        /* Compile date Jun 11 1991   */
  char comp_time[ VERNO_TIME_STRLEN ];        /* Compile time hh:mm:ss      */
  char rel_date [ VERNO_DATE_STRLEN ];        /* Release date               */
  char rel_time [ VERNO_TIME_STRLEN ];        /* Release time               */
  char ver_dir  [ VERNO_DIR_STRLEN ];         /* Version directory          */
  byte scm;                                   /* Station Class Mark         */
  byte mob_cai_rev;                           /* CAI rev                    */
  byte mob_model;                             /* Mobile Model               */
  word mob_firm_rev;                          /* Firmware Rev               */
  byte slot_cycle_index;                      /* Slot Cycle Index           */
  byte voc_maj;					 /* Vocoder major version                */
  byte voc_min;                /* Vocoder minor version                */
} diag_verno_rsp_type;


/*===========================================================================

PACKET   diag_verstr_rsp_type

ID       DIAG_VERSTR_F

PURPOSE  Sent by the DMSS, contains string version number

===========================================================================*/
#define VERSTR_STRLEN 33
typedef struct
{
  byte cmd_code;
  char version[ VERSTR_STRLEN ];
} diag_verstr_rsp_type;


/*===========================================================================

PACKET   diag_esn_rsp_type

ID       DIAG_ESN_F

PURPOSE  Sent by DMSS, contains ESN in dword format

===========================================================================*/
typedef struct
{
  byte cmd_code;               /* Command code */
  dword  esn;                  /* Electronic Serial Number */
} diag_esn_rsp_type;


/*===========================================================================

PACKET   diag_peekb_rsp_type

ID       DIAG_PEEKB_F

PURPOSE  Sent by DMSS, contains values requested in diag_peekb_req_type

============================================================================*/

/* No special response type is required for Poke, OUTP or OUTPW.  In
   these cases the received request types are returned to the Diagnostic 
   Monitor because the Diagnostic Monitor does not require further 
   information */

#define DIAG_MAX_PEEK_B 16
  /* Maximum number of bytes that can be requested in one Peekb request */

/* Peekb Response type */
typedef struct
{
  byte cmd_code;               /* Command code */
  byte far *ptr;               /* starting address for peek operation */
  word length;                 /* number of bytes to be returned */
  byte data[DIAG_MAX_PEEK_B];  /* bytes from memory */
} diag_peekb_rsp_type;


/*===========================================================================

PACKET   diag_peekw_rsp_type

ID       DIAG_PEEKW_F

PURPOSE  Sent by DMSS, contains values requested in diag_peekw_req_type

============================================================================*/
#define DIAG_MAX_PEEK_W  8 
  /* Maximum number of words that can be requested in one Peekw request */

/* Peekw Response type */
typedef struct
{
  byte cmd_code;               /* Command code */
  word far *ptr;               /* starting address for peek operation */
  word length;                 /* number of words to be returned */
  word data[DIAG_MAX_PEEK_W];  /* words from memory */
} diag_peekw_rsp_type;


/*==========================================================================

PACKET   diag_peekd_rsp_type

ID       DIAG_PEEKD_F

PURPOSE  Sent by DMSS, contains dwords requested in diag_peekd_req_type

===========================================================================*/
#define DIAG_MAX_PEEK_D  4
  /* Maximum number of dwords that can be requested in one Peekd request */

/* Peekd Response type */
typedef struct
{
  byte cmd_code;               /* Command code */
  dword far *ptr;              /* starting address for peek operation */
  word length;                 /* number of dwords to be returned */
  dword data[DIAG_MAX_PEEK_D]; /* dwords from memory */
} diag_peekd_rsp_type;

/*===========================================================================

PACKET   diag_vpeek_rsp_type

ID       DIAG_VPEEK_F

PURPOSE  Sent by DMSS, contains the vocoder peek data requested

============================================================================*/
#define DIAG_VPEEK_SIZE 8 
  /* Number of words returned from one Vocoder Peek request */

typedef struct
{
  byte cmd_code;               /* Command code */
  word addr;                   /* starting address for peek operation */
  word data[DIAG_VPEEK_SIZE];  /* words from memory */
} diag_vpeek_rsp_type;


/*===========================================================================

PACKET   diag_inp_rsp_type

ID       DIAG_INP_F

PURPOSE  Sent by DMSS, contains the byte input from io port

============================================================================*/
typedef struct
{
  byte cmd_code;               /* Command code */
  word port;                   /* port read from */
  byte data;                   /* value read from port */
} diag_inp_rsp_type;


/*==========================================================================

PACKET   diag_inpw_rsp_type

ID       DIAG_INPW_F

PURPOSE  Sent by DMSS, contains the word input from io port

==========================================================================*/
typedef struct
{
  byte cmd_code;               /* Command code */
  word port;                   /* port that was read from */
  word data;                   /* value read from port */
} diag_inpw_rsp_type;


/*==========================================================================

PACKET   diag_status_rsp_type

ID       DIAG_STATUS_F

PURPOSE  Sent by DMSS, contains status information

===========================================================================*/
typedef struct {
  byte    cmd_code;               /* Command code                         */
  byte    demod;                  /* Demod id byte                        */
  byte    decode;                 /* Decoder id byte                      */
  byte    inter;                  /* Interleaver id byte                  */
  dword   esn;                    /* Mobile Electronic Serial Number      */

  word    rf_mode;                /* 0->analog,  1->cdma,  2->pcn         */
  dword   min1[NV_MAX_MINS];      /* all MIN1s                            */
  word    min2[NV_MAX_MINS];      /* all MIN2s                            */
  byte    orig_min;               /* index (0-3) of the orig MIN          */
  
  word    cdma_rx_state;          /* current state for cdma only          */
  int1    cdma_good_frames;       /* whether or not frames we are
                                     receiving are good -- cdma only      */
  word    analog_corrected_frames;/* good frame count - analog only       */
  word    analog_bad_frames;      /* bad frame count - analog only        */
  word    analog_word_syncs;      /*  -- analog only                      */

  word    entry_reason;           /* entry reason                         */
  word    curr_chan;              /* center frequency channel             */
  byte    cdma_code_chan;         /* code for current channel - cdma only */
  word    pilot_base;             /* pilot pn of current cell - cdma only */

  word    sid;                    /* Current System ID                    */
  word    nid;                    /* Current Network ID                   */
  word    locaid;                 /* Current Location ID                  */
  word    rssi;                   /* Current RSSI level                   */
  byte    power;                  /* Current mobile output power level    */
} diag_status_rsp_type;


/*===========================================================================

PACKET   diag_logmask_rsp_type

ID       DIAG_LOGMASK_F

PURPOSE  Sent by DMSS, acknowledges that logmask was set.

===========================================================================*/
typedef struct
{
  byte cmd_code;               /* Command code */
} diag_logmask_rsp_type;


/*===========================================================================

PACKET   diag_log_rsp_type

ID       DIAG_LOG_F

PURPOSE  Sent by DMSS, contains log data saved according to the log mask
         Note that this is a variable size packet.

===========================================================================*/
#if 0
typedef struct
{
  byte cmd_code;               /* Command code */
  byte more;                   /* Indicates how many log entries, not
                                   including the one returned with this
                                   packet, are queued up in the Mobile
                                   Station */
  word len;                    /* Indicates the length, in bytes, of the
                                   following log entry */
  log_type log;                /* Contains the log entry data. */
} diag_log_rsp_type;
#endif

/*===========================================================================

PACKET   diag_err_type

IDs      DIAG_BAD_CMD_F
         DIAG_BAD_PARM_F
         DIAG_BAD_LEN_F
         DIAG_BAD_VOC_F
         DIAG_BAD_MODE_F

PURPOSE  Sent by DMSS when it detects an erroneous packet from DM. Errors
         include command code out of bounds, bad length...  Includes the
         first DIAG_MAX_ERR bytes of the offending input packet.

============================================================================*/
#define DIAG_MAX_ERR 16 
  /* maximum number of bytes (starting with the first byte of the packet )
     from the received packet which will be echoed back to the 
     Diagnostic Monitor if an error is detected in the packet */

/* Type to communicate an error in a received packet */
typedef struct
{
  byte cmd_code;               /* Command code */
  byte pkt[DIAG_MAX_ERR];      /* first 16 bytes of received packet */
} diag_err_type;


/*===========================================================================

PACKET   diag_nv_peek_rsp_type

ID       DIAG_NV_PEEK_F

PURPOSE  Sent by DMSS, contains NV memory data requested in a
         diag_nv_peek_rsp_type packet.

===========================================================================*/
typedef struct
{
  byte cmd_code;               /* Command code */
  nv_peek_type  peeknv;        /* The nv definition of a peek item */
} diag_nv_peek_rsp_type;
                       

/*===========================================================================

PACKET   diag_tagraph_rsp_type

ID       DIAG_TAGRAPH_F

PURPOSE  Sent by DMSS, contains Temporal Analyzer data for the small
         window.

============================================================================*/
typedef struct
{
  byte cmd_code;               /* Command code */
  byte  rx_rssi;               /* Current value of rx agc register */
  byte  adj_rssi;              /* Current value of tx gain adjust register */
  byte  tx_voc;                /* Current tx vocoder data rate */
  byte  rx_voc;                /* Current rx vocoder data rate */
  dword bad_frames;            /* Number of bad frames */
  dword total_frames;          /* Number of all the frames */
} diag_tagraph_rsp_type;


/*===========================================================================

PACKET   diag_markov_rsp_type

ID       DIAG_MARKOV_F

PURPOSE  Sent by DMSS, contains Markov processing statistics.  Sent when
         requested with a diag_markov_req_type packet.

============================================================================*/
/* Definitions of values for the mode field - service option */
#define DIAG_SO_NONE         0x00
#define DIAG_SO_VOICE        0x01 
#define DIAG_SO_LOOPBACK     0x02
#define DIAG_SO_MARKOV       0x03
#define DIAG_SO_DATA         0x04
#define DIAG_SO_VOICE_96A    0x05
#define DIAG_SO_VOICE13      0x06    /* 13K (MSM2 only) Voice call */
#define DIAG_SO_RS2_MARKOV   0x07    /* 13K (MSM2 only) Markov call (new) */
#define DIAG_SO_RS1_MARKOV   0x08
#define DIAG_SO_LOOPBACK_13K 0x09
#define DIAG_SO_MARKOV_13K   0x0A    /* 13K (MSM2 only) Markov call (old) */


typedef struct
{
  byte cmd_code;               /* Command code                        */
  byte mode;                   /* rxc mode                            */
  word markov_rate;            /* rate for markov processing          */
  word rx_state;               /* receive task state                  */
  dword total_frames;          /* total number of Markov frames       */
  dword bad_frames;            /* total number of bad frames          */
  word data[ 4 ][ 10 ];        /* mar_test array items for expected
                                     full, half,  quarter and eighth
                                     rate packets                     */
  dword bit_errs;              /* Markov bit errors                   */
  word good_errs[4];           /* Rate decision good,  but bits bad   */
} diag_markov_rsp_type;


/*==========================================================================

PACKET   diag_markov_reset_rsp_type

ID       DIAG_MARKOV_RESET_F

PURPOSE  Sent by DMSS, contains acknowledgement of the reset of the
         Markov statistics in the mobile.

===========================================================================*/
typedef struct
{
  byte cmd_code;               /* Command code */
} diag_markov_reset_rsp_type;


/*===========================================================================

PACKET   diag_diag_ver_rsp_type

ID       DIAG_DIAG_VER_F

PURPOSE  Sent by DMSS, contains the requested version in word format

===========================================================================*/
typedef struct
{
  byte cmd_code;               /* Command code */
  word ver;                    /* diag version */
} diag_diag_ver_rsp_type;


/*===========================================================================

PACKET   diag_ts_rsp_type

ID       DIAG_TS_F

PURPOSE  Sent by DMSS, contains a mobile time-stamp in qword format

============================================================================*/
typedef struct
{
  byte cmd_code;               /* Command code */
  qword ts;                    /* Time stamp */
} diag_ts_rsp_type;


/*===========================================================================

PACKET   diag_ta_parm_rsp_type

ID       DIAG_TA_PARM_F

PURPOSE  Sent by DMSS, contains acknowledgement that ta parameters were
         set in the mobile.

===========================================================================*/
typedef struct
{
  byte cmd_code;               /* Command code */
} diag_ta_parm_rsp_type;

/*===========================================================================

PACKET   diag_msg_rsp_type

ID       DIAG_MSG_F

PURPOSE  Sent by DMSS, contains 0 or 1 of the buffered messages the mobile
         is holding.

===========================================================================*/
#if 0
typedef struct
{
  byte cmd_code;               /* command code */
  word qty;                    /* number of msg packets in the msg buffer
                                  including the msg packet returned in this
                                  response  -- if this field is 0, no msg
                                  packet is included in this response */
  dword drop_cnt;              /* number of msgs dropped by error services */
  dword total_msgs;            /* total number of msgs that have occured */
  msg_buf_type buf;            /* msg buffer */
} diag_msg_rsp_type;
#endif

/*============================================================================

PACKET   diag_screen_rsp_type

ID       DIAG_HS_SCREEN_F

PURPOSE  Sent by DMSS, contains the screen and annunciator image from the
         handset

============================================================================*/
#if 0
typedef struct
{
 byte       cmd_code;             /* Command code */
 hs_diag_type screen;             /* Screen image buffer */
} diag_screen_rsp_type;
#endif

/*===========================================================================

PACKET    diag_parm_get_rsp_type

ID        DIAG_PARM_GET_F

PURPOSE   Sent by DMSS, contains the complete set of retreivable parameters.

==========================================================================*/
#if 0
typedef struct {
  byte      cmd_code;                  /* Command code */
  qword     time;                      /* Time stamp */
  dword     mux_rev[PARM_NUM_REV_TC];  /* Reverse Traffic Channel params */
  dword     mux_for[PARM_NUM_FOR_TC];  /* Forward Traffic Channel params */
  dword     pag[PARM_NUM_PAG];         /* Paging Channel params */
  dword     acc[PARM_NUM_ACC];         /* Access Channel params */
  dword     layer2[PARM_NUM_LAYER2];   /* Layer2 params */
  qword     sys_time;                  /* OTH_SYS_TIME parameter */
} diag_parm_get_rsp_type;
#endif

/*==========================================================================

PACKET    diag_parm_set_rsp_type

ID        DIAG_PARM_SET_F

PURPOSE   Sent by DMSS in response to a request to reset one (or all) of
          the settable parameters to a new value.

============================================================================*/
typedef struct {
  byte      cmd_code;           /* Command code */
  qword     time;               /* Time stamp for operation */
} diag_parm_set_rsp_type;



/*==========================================================================

PACKET   diag_reg_rsp_type

ID       DIAG_REGIS_F

PURPOSE  Sent by DMSS to acknowledge receipt of diag_reg_req_type

===========================================================================*/
typedef struct
{
  byte               cmd_code;
} diag_reg_rsp_type;

/*==========================================================================

PACKET   diag_err_rsp_type

ID       DIAG_ERR_F

PURPOSE  Sent by DMSS to return the error records. All NV_ERR_LOG_SIZE 
         of them.

===========================================================================*/
#if 0
typedef struct {
  byte              cmd_code;           /* DIAG_ERR_READ_F */
  err_logged_type   log_cnt;            /* how many logged */
  err_ignored_type  ignore_cnt;         /* how many ignored */
  nv_err_log_type   err_logs[ NV_MAX_ERR_LOG ];  /* error records */
} diag_err_rsp_type;
#endif

/*-   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -*/
/* Reset SER statistics response                                           */

typedef struct
{
  byte  cmd_code;
    /* Command code */
} diag_ser_reset_rsp_type;

/*-   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -*/
/* Report SER statistics response                                          */
#if 0
typedef struct
{
  byte cmd_code;               /* Command code */
  rxc_ser_type    ser_data;    /* SER data */
} diag_ser_report_rsp_type;
#endif

/*===========================================================================

PACKET   diag_test_rsp_type

ID       DIAG_TEST_F
 
PURPOSE  Sent by DMSS to relay test results

===========================================================================*/
#if 0
typedef struct {
  byte                      cmd_code;
  diag_test_enum_type       test_code;
  diag_test_results_type    results;
} diag_test_rsp_type;
#endif
/*===========================================================================

PACKET   diag_orig_rsp_type

ID       DIAG_ORIG_F
 
PURPOSE  Sent by DMSS to acknowledge a command from the Data Services DM
         to originate a call.

===========================================================================*/
typedef struct
{
  byte cmd_code;    /* Command code */
} diag_orig_rsp_type;

/*===========================================================================

PACKET   diag_end_rsp_type

ID       DIAG_END_F
 
PURPOSE  Sent by DMSS to acknowledge a command from the Data Services DM
         to end a call.

===========================================================================*/
typedef struct
{
  byte cmd_code;    /* Command code */
} diag_end_rsp_type;

/*===========================================================================

PACKET   diag_tmob_rsp_type

ID       DIAG_TMOB_F
 
PURPOSE  Sent by Tester DMSS to acknowledge arrival of TMOB command.

NOTE     Only sent by Tester DMSS, only received by Tester DM.

===========================================================================*/
typedef struct
{
  byte cmd_code;       /* Command code */
} diag_tmob_rsp_type;


/*===========================================================================

PACKET   diag_sleep_rsp_type

ID       DIAG_SLEEP_F

PURPOSE  Sent by external device to acknowledge the request for portable 
         sleep being turned on or off. 

===========================================================================*/
typedef struct
{
  byte cmd_code;              /* Command code */
} diag_sleep_rsp_type;



// Kim Yang-Ho ==>

/*===========================================================================

PACKET   diag_systime_rsp_type

ID       DIAG_SYSTIME_F

PURPOSE  Sent by external device to obtain System Time from the mobile.

===========================================================================*/
typedef struct
{
  byte      cmd_code;              /* Command code */
  qword     sys_time;              /* System Time as requested.  80ms units */
} diag_systime_rsp_type;

#if(LDP200_CAL)
/*===========================================================================

PACKET   diag_rxcal_rsp_type

ID       DIAG_RXCAL_F

PURPOSE  Sent by DM to obtain rx_agc characteristic from the phone.

===========================================================================*/
typedef struct
{
  byte cmd_code;              /* Command code */
  byte ok_nok;               /* Test Mobile command */
  byte rslt_val;               /* Test Mobile command */
  byte srched_val;               /* Test Mobile command */
} diag_rxcal_rsp_type;

/*===========================================================================

PACKET   diag_txcal_rsp_type

ID       DIAG_TXCAL_F

PURPOSE  Sent by DM to obtain tx_agc characteristic from the phone.

===========================================================================*/
typedef struct
{
  byte cmd_code;              /* Command code */
  int  link;                  /* to show link is ok */
  byte hdet_ok;               /* 0 : hdet_val has meaning.
                                 1 : hdet_val has not meaning.
                              */
  int hdet_val;               /* hdet value read from ADC */
} diag_txcal_rsp_type;
#endif //end of LDP200_CAL


/*===========================================================================

PACKET   diag_state_rsp_type

ID       DIAG_STATE_F

PURPOSE  Sent by external device to obtain the current state of operation
         the phone is in.

===========================================================================*/
typedef struct
{
  byte cmd_code;              /* Command code */
  byte phone_state;           /* Current phone state */
  word event_count;           /* Count of possible state-changing events */
} diag_state_rsp_type;


/*===========================================================================

PACKET   diag_pilot_sets_rsp_type

ID       DIAG_PILOT_SETS_F

PURPOSE  Sent by external device to obtain the current contents of the 
         various pilot sets.

===========================================================================*/
typedef struct {
    word pilot_pn;              /* Pilot offset */
    word pilot_strength;        /* Pilot strength */
} diag_pilot_data_type; 

typedef struct
{
  byte cmd_code;              /* Command code */
  word pilot_inc;             /* Pilot increment for remaining sets */
  byte active_cnt;            /* Count of pilots in active set (up to 6) */
  byte cand_cnt;              /* Count of pilots in candidate set (up to 6) */
  byte neigh_cnt;             /* Count of pilots in neighbor set (up to 20) */
  diag_pilot_data_type pilot_sets[32];
                              /* Sets of pilots (in the above order) (6+6+20) */
} diag_pilot_sets_rsp_type;


/*===========================================================================

PACKET   diag_spc_rsp_type

ID       DIAG_SPC_F

PURPOSE  Sent by external device to enter the Service Programming Code,
         to then allow Service Programming.  This response indicates
         whether the correct SPC was given or not.

NOTE     If the incorrect SPC is entered, DIAG will time out for 10 seconds.

===========================================================================*/
typedef struct
{
  byte cmd_code;              /* Command code */
  boolean sec_code_ok;        /* The SPC was entered correctly or not */
} diag_spc_rsp_type;

/*===========================================================================

PACKET    diag_parm_get2_rsp_type

ID        DIAG_PARM_GET2_F

PURPOSE   Sent by DMSS, contains the complete set of retreivable parameters.

==========================================================================*/
typedef struct {
  byte      cmd_code;                  /* Command code */
  qword     time;                      /* Time stamp */
  dword     mux_rev[ 14 ];             /* Reverse Traffic Channel params */
  dword     mux_for[ 14 ];             /* Forward Traffic Channel params */
  dword     pag[ 7 ];                  /* Paging Channel params */
  dword     acc[ 8 ];                  /* Access Channel params */
  dword     layer2[ 5 ];               /* Layer2 params */
  qword     sys_time;                  /* OTH_SYS_TIME parameter */
  dword     mux2_rev[ 26 ];            /* MUX2 Reverse Traffic Channel params */
  dword     mux2_for[ 26 ];            /* MUX2 Forward Traffic Channel params */
} diag_parm_get2_rsp_type;



/*===========================================================================

PACKET   diag_dload_param_rsp_type

ID

REF.     dloadm2i.typ, dloadm2.asm

PURPOSE  Received by Dload program to check parameter of DMSS

RESPONSE Parameter

===========================================================================*/
typedef struct
{
  byte cmd_code;              /* Command code */
  byte version;
  byte min_version;
  byte max_write_msb;
  byte max_write_lsb;
} diag_dload_param_rsp_type;

/*===========================================================================

PACKET   diag_dload_ack_rsp_type

ID

REF.     dloadm2i.typ, dloadm2.asm

PURPOSE  Received by Dload program to check ack of DMSS

RESPONSE Ack.

===========================================================================*/
typedef struct
{
  byte cmd_code;              /* Command code */
} diag_dload_ack_rsp_type;

/*===========================================================================

PACKET   diag_dload_nak_rsp_type

ID

REF.     dloadm2i.typ, dloadm2.asm

PURPOSE  Received by Dload program to check ack of DMSS

RESPONSE Nak.

===========================================================================*/
typedef struct
{
  byte cmd_code;              /* Command code */
  byte reason_msb;
  byte reason_lsb;
} diag_dload_nak_rsp_type;

// Kim Yang-Ho <==

/*-   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -*/
/* Union of Responses from Mobile to Diagnostic Monitor */
/*===========================================================================

PACKET   diag_dload_flash_id_rsp_type

ID       DLOAD_FLASH_ID_F

REF.     dloadm2i.typ, dloadm2.asm

PURPOSE  Received by Dload program to check parameter of FLASH used

RESPONSE Parameter

===========================================================================*/
typedef struct
{
  byte cmd_code;              /* Command code */
  byte manufac_msb;
  byte manufac_lsb;
  byte device_msb;
  byte device_lsb;
} diag_dload_flash_id_rsp_type;
/*===========================================================================
PACKET   diag_dload_flash_id_send_rsp_type

ID       DLOAD_FLASH_ID_SET_F

REF.     dloadm2i.typ, dloadm2.asm

PURPOSE  Sent by Dload program to inform 2main1.bin flash ID

RESPONSE 3main1.bin echoes. 

===========================================================================*/
typedef struct
{
  byte cmd_code;
  byte manufac_msb;
  byte manufac_lsb;
  byte device_msb;
  byte current_id;
} diag_dload_flash_id_set_rsp_type;

#define DIAG_RL_WR_OK          0    /* No errors */
#define DIAG_RL_WR_OK_DONE     1    /* No errors, PR_LIST is complete */
#define DIAG_RL_WR_OUT_OF_SEQ  2    /* Sequence number out of order */
#define DIAG_RL_WR_OVERFLOW    3    /* PR_LIST overflow */

typedef struct
{
  byte cmd_code;                    /* Command code */
  byte rl_status;                   /* Status of block, as above */
  nv_stat_enum_type nv_stat;        /* NV write status if OK_DONE */
} diag_pr_list_wr_rsp_type;

#define DIAG_RL_RD_OK         0     /* No error */
#define DIAG_RL_RD_NV_ERR     1     /* NV error */

typedef struct
{
  byte cmd_code;                               /* Command code */
  byte rl_status;                              /* Status of block, as above */
  nv_stat_enum_type nv_stat;                   /* Status returned by NV */
  byte seq_num;                                /* Sequence number */
  byte more;                                   /* More to come? */
  word num_bits;                               /* Number of valid data bits */
  byte pr_list_data[DIAG_PR_LIST_BLOCK_SIZE];  /* The block of PR_LIST */
} diag_pr_list_rd_rsp_type;
/*===========================================================================

PACKET   diag_dload_read_rsp_type
===========================================================================-*/
#define         RX_MEMBUF_LEN       256
typedef struct
{
  byte cmd_code;
  byte rx_buf[RX_MEMBUF_LEN];
} diag_dload_read_rsp_type;




/*===========================================================================

PACKET   diag_fs_op_rsp_type

ID       DIAG_FS_OP_F

PURPOSE  This response contains status and results data from an EFS 
         operation.  The contents of the response depends on the file
         system operation (sub-command) requested.

===========================================================================*/
/* Operation status values */
typedef enum {
  DIAG_FS_OKAY_S,                /* 0 Good status                            */
  DIAG_FS_FAIL_S,                /* 1 Low-level operation failed             */
  DIAG_FS_BUSY_S,                /* 2 Operation is queued or in progress     */
  DIAG_FS_FILE_NOT_OPEN_S,       /* 3 File needs to be opened for operation  */
  DIAG_FS_FILE_OPEN_S,           /* 4 File needs to be closed for operation  */
  DIAG_FS_FILE_ALREADY_EXISTS_S, /* 5 File already exists                    */
  DIAG_FS_NONEXISTENT_FILE_S,    /* 6 File doesn't exist                     */
  DIAG_FS_DIR_ALREADY_EXISTS_S,  /* 7 User directory already exists          */
  DIAG_FS_NONEXISTENT_DIR_S,     /* 8 User directory doesn't exist           */
  DIAG_FS_DIR_NOT_EMPTY_S,       /* 9 User directory not empty for remove    */
  DIAG_FS_UNKNOWN_OPERATION_S,   /* 10 Unknown operation                      */
  DIAG_FS_ILLEGAL_OPERATION_S,   /* 11 Invalid operation                      */
  DIAG_FS_PARAMETER_ERROR_S,     /* 12 Bad parameter value                    */
  DIAG_FS_BAD_FILE_NAME_S,       /* 13 Invalid file/directory name            */
  DIAG_FS_BAD_FILE_HANDLE_S,     /* 14 Invalid file handle                    */
  DIAG_FS_BAD_SEEK_POS_S,        /* 15 Invalid SEEK position                  */
  DIAG_FS_BAD_TRUNCATE_POS_S,    /* 16 Invalid truncate position              */
  DIAG_FS_FILE_IS_REMOTE_S,      /* 17 Operation invalid for remote files     */
  DIAG_FS_INVALID_CONF_CODE_S,   /* 18 Invalid confirmation code specified    */
  DIAG_FS_EOF_S,                 /* 19 End of file reached                    */
  DIAG_FS_MORE_S,                /* 20 More records exist to be processed     */
  DIAG_FS_GC_IN_PROGRESS_S,      /* 21 Garbage Collection in progress         */
  DIAG_FS_SPACE_EXHAUSTED_S,     /* 22 Out of file system space               */
  DIAG_FS_BLK_FULL_S,            /* 23 File block is full                     */
  DIAG_FS_DIR_SPACE_EXHAUSTED_S, /* 24 Out of Master Directory space          */
  DIAG_FS_FBL_POOL_EXHAUSTED_S   /* 25 Out of File Block List free pool space */
} diag_fs_status_enum_type;


//##############################################
  //diag_fs_iter_dirs_rsp_type   iter_dirs;
  //diag_fs_iter_files_rsp_type iter_files;

// 2002.7.7. HWJ 위에꺼 diag_fs_iter_rsp_type iter;로 바꿈.
//##############################################

typedef enum {
	TEST_OK_S,
	TEST_FAIL_S,
	TEST_NOT_SUPPORTED_S
} testmode_status;

typedef struct {
	byte cmd_code;
	testmode_cmd_id cmd_id;  /* Use test_mode_sub_cmd_type. */
	testmode_status status;
}testmode_response_header_type;


typedef union
{
  byte frst_result[3];
  byte imei[20];

} testmode_rsp_type;

typedef struct
{
  testmode_response_header_type header;
  testmode_rsp_type test_mode_rsp;
} diag_test_mode_rsp_type;

#ifndef LGE_POPUP_TEST // bbkcap TEST

/*============================================================================
// Added by BBK 2008.4.25			  

PACKET   diag_test_popup_req_type
ID       DIAG_TEST_POPUP_F

============================================================================*/
typedef  struct
{
  byte cmd_code;               /* Command code */  
} diag_test_popup_res_type;
#endif

typedef struct {
	byte cmd_code;
	byte subsys_id;
	word subsys_cmd_code;
	byte imei[9];
	byte imsi[9];
	byte l1_state;
} diag_wcdma_additional_status_rsp_type;

typedef struct {
	byte cmd_code;
}diag_time_test_rsp_type;

typedef struct {
	byte cmd_code;
}diag_cell_info_rsp_type;

typedef struct {
	byte cmd_code;
	word cmd_id;
	boolean return_flag;
	rf_diag_param_type param;
}diag_lgit_rf_diag_rsp_type;

/*===========================================================================
///KYH

/*===========================================================================*/
typedef union
{
  byte                      cmd_code;
  diag_ftm_rsp_pkt_type				ftm_rsp;
  diag_verno_rsp_type       verno;
  diag_verstr_rsp_type      verstr;
  diag_esn_rsp_type         esn;
  diag_peekb_rsp_type       peekb;
  diag_peekw_rsp_type       peekw;
  diag_peekd_rsp_type       peekd;
  diag_vpeek_rsp_type       vpeek;
  diag_pokeb_req_type       pokeb;     /* note: type is a request pkt */
  diag_pokew_req_type       pokew;     /* note: type is a request pkt */
  diag_poked_req_type       poked;     /* note: type is a request pkt */
  diag_vpoke_req_type       vpoke;     /* note: type is a request pkt */
  diag_outp_req_type        outp;      /* note: type is a request pkt */
  diag_outpw_req_type       outpw;     /* note: type is a request pkt */
  diag_inp_rsp_type         inp;
  diag_inpw_rsp_type        inpw;
  diag_status_rsp_type      stat;
  diag_logmask_rsp_type     logmask;
//  diag_log_rsp_type         log;
  diag_err_type             err;
  diag_nv_peek_rsp_type     nv_peek;
  diag_nv_poke_req_type     nv_poke;     /* note: type is a req packet */
  diag_tagraph_rsp_type     tagraph;
  diag_markov_rsp_type      markov;
  diag_markov_reset_rsp_type    m_reset;
  diag_diag_ver_rsp_type    diag_ver;
  diag_ts_rsp_type          ts;
  diag_ta_parm_rsp_type     ta_parm;
//  diag_msg_rsp_type         msg_rsp;
  diag_hs_lock_req_type     hs_lock;     /* note: type is a req packet */
  diag_hs_key_req_type      hs_key;      /* note: type is a req packet */
//  diag_screen_rsp_type      hs_screen;
//  diag_parm_get_rsp_type    parm_get;
  diag_parm_set_rsp_type    parm_set;
  diag_nv_read_req_type     nv_read;     /* note: type is a req packet */
  diag_nv_write_req_type    nv_write;    /* note: type is a req packet */
  diag_reg_rsp_type         reg;
//  diag_err_rsp_type         err_rsp;
  diag_err_clr_req_type     err_clr;     /* note: type is a req packet */
  diag_control_req_type     cont;        /* note: type is a req packet */
//  diag_conf_req_type        conf;        /* note: type is a req packet */
  diag_ser_reset_rsp_type   ser_res;
//  diag_ser_report_rsp_type  ser_rep;
//  diag_test_rsp_type        test_rsp;
  diag_dipsw_req_type       dipsw_rsp;   /* note: type is a req packet */
  diag_voc_pcm_lb_type      vocpcm_rsp;  /* note: type is same as req packet */
  diag_voc_pkt_lb_type      vocpkt_rsp;  /* note: type is same as req packet */
  diag_orig_rsp_type        orig;
  diag_end_rsp_type         end;
  diag_dload_req_type       dload;      /* note: type is same as req packet */
  diag_tmob_rsp_type        tmob;
  diag_seq_num_req_type     seq_num_rsp; /* note: type is same as req packet */
  diag_sleep_rsp_type       sleep_rsp;
// Kim Yang-Ho ==>
  diag_systime_rsp_type     systime_rsp;
  diag_state_rsp_type       state_rsp;
  diag_pilot_sets_rsp_type  pilot_sets;
  diag_spc_rsp_type         spc_rsp;
  diag_parm_get2_rsp_type   parm_get2;
#if(LDP200_CAL)
  diag_rxcal_rsp_type       rx_cal_rsp; /* CDH- insert */
  diag_txcal_rsp_type       tx_cal_rsp; /* CDH- insert */
#endif
// Kim Yang-Ho <==
  diag_dload_param_rsp_type param;       /* CBK - Insert for dloading code   */
  diag_dload_ack_rsp_type   ack;         /* CBK - Insert for dloading code   */
  diag_dload_nak_rsp_type   nak;         /* CBK - Insert for dloading code   */
  diag_dload_flash_id_rsp_type  fid_rsp;      /* qunam - Insert for dloading code */
  diag_dload_flash_id_set_rsp_type fid_set_rsp;  
  diag_pr_list_wr_rsp_type  pr_list_wr_rsp;  // kang add - prlist
  diag_pr_list_rd_rsp_type  pr_list_rd_rsp;  // kang add - prlist
  diag_dload_read_rsp_type  f_read;

  // 현재 diagpkt.h 가 오래되어 현재 정의된 형태로 변경 by LeeKH 2002.3.30
  //diag_pim_rsp_type			pim_rsp;
  //pcsync_rsp_type          pim_rsp;
  diag_fs_op_rsp_type       fs_op; // EFS  
  diag_test_mode_rsp_type  test_mode; // Added by KYH 2003.4.18 TST IRDA해제 
  diag_wcdma_additional_status_rsp_type	wcdma_additional_status_rsp;

  diag_time_test_rsp_type	time_test_rsp;

  diag_cell_info_rsp_type  cell_info_rsp;

  diag_efs2_rsp_type       efs2_rsp;

  diag_lgit_rf_diag_rsp_type  lgit_rf_diag;

	DIAG_SUBSYS_CMD_F_RSP_TYPE			subsys_cmd_rsp;
} diag_rsp_type;

typedef struct
{
	diag_rsp_type            rsp;
	//byte                     tsync_pad[ SIO_DP_MAX_PAD ];
	//sio_hdlc_trl_type        trl;
} diag_rsp_pkt_type;

typedef struct
{
  diag_rsp_type            rsp;
//  byte                     tsync_pad[ SIO_DP_MAX_PAD ];
//  sio_hdlc_trl_type        trl;
} dload_rsp_pkt_type;
  

#pragma pack()  /* Restore default packing. */

#endif /* DIAGPTK_H  */


//-----------------
//참고하시라... Joe
/*
typedef enum {
	NV_DONE_S,            // Request completed okay
	NV_BUSY_S,            // Request is queued
	NV_BADCMD_S,          // Unrecognizable command field
	NV_FULL_S,            // The NVM is full
	NV_FAIL_S,            // Command failed, reason other than NVM was full
	NV_NOTACTIVE_S,       // Variable was not active
	NV_BADPARM_S,         // Bad parameter in command block
	NV_READONLY_S,        // Parameter is write-protected and thus read only
	NV_BADTG_S,           // Item not valid for Target
	NV_NOMEM_S,           // free memory exhausted
	NV_NOTALLOC_S         // address is not a valid allocation
} nv_stat_enum_type;
*/ //---------------
