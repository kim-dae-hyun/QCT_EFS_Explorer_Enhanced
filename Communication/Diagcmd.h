#ifndef DIAGCMD_H
#define DIAGCMD_H
/*==========================================================================

  D I A G N O S T I C    T A S K    P A C K E T    I D   D E F I N E S

DESCRIPTION
  This file contains packet id definitions for the serial interface to
  the dmss.  

Copyright (c) 1993,1994 by QUALCOMM, Incorporated.  All Rights Reserved.
===========================================================================*/

/* <EJECT> */
/*===========================================================================

                      EDIT HISTORY FOR FILE

This section contains comments describing changes made to this file.
Notice that changes are listed in reverse chronological order.

$Header:   M:\ss\vcs\diagcmd.h_v   1.6   12 Dec 1994 14:32:36   RHUGHES  $

when       who     what, where, why
--------   ---     ----------------------------------------------------------
10/01/96   yhk     Added command id from 62 to 69
12/07/94   jmk     Added command id for portable sleep on/off request.
11/07/94   jmk     Added command to request that seq_nums be used in pkts.
09/26/94   jmk     Put DIAG_ORIG_F and DIAG_END_F back in.
07/23/93   twp     Added DIAG_TMOB_F
01/14/93   twp     First release

===========================================================================*/


/*--------------------------------------------------------------------------

  Command Codes between the Diagnostic Monitor and the mobile. Packets
  travelling in each direction are defined here, while the packet templates
  for requests and responses are distinct.  Note that the same packet id
  value can be used for both a request and a response.  These values
  are used to index a dispatch table in diag.c, so 

  DON'T CHANGE THE NUMBERS ( REPLACE UNUSED IDS WITH FILLERS ). NEW IDs
  MUST BE ASSIGNED AT THE END.
  
----------------------------------------------------------------------------*/

#define DIAG_VERNO_F     0    /* Version Number Request/Response            */
#define DIAG_ESN_F       1    /* Mobile Station ESN Request/Response        */
#define DIAG_PEEKB_F     2    /* Peek byte Request/Response                 */
#define DIAG_PEEKW_F     3    /* Peek word Request/Response                 */
#define DIAG_PEEKD_F     4    /* Peek dword Request/Response                */
#define DIAG_POKEB_F     5    /* Poke byte Request/Response                 */
#define DIAG_POKEW_F     6    /* Poke word Request/Response                 */
#define DIAG_POKED_F     7    /* Poke dword Request/Response                */
#define DIAG_OUTP_F      8    /* Byte output Request/Response               */
#define DIAG_OUTPW_F     9    /* Word output Request/Response               */
#define DIAG_INP_F      10    /* Byte input Request/Response                */
#define DIAG_INPW_F     11    /* Word input Request/Response                */
#define DIAG_STATUS_F   12    /* DMSS status Request/Response               */
#define DIAG_VPEEK_F    13    /* Peek Vocoder Data Memory Request/Response  */
#define DIAG_VPOKE_F    14    /* Poke Vocoder Data Memory Request/Response  */
#define DIAG_LOGMASK_F  15    /* Set logging mask Request/Response          */
#define DIAG_LOG_F      16    /* Log packet Request/Response                */
#define DIAG_NV_PEEK_F  17    /* Peek at NV memory Request/Response         */
#define DIAG_NV_POKE_F  18    /* Poke at NV memory Request/Response         */
#define DIAG_BAD_CMD_F  19    /* Invalid Command Response                   */
#define DIAG_BAD_PARM_F 20    /* Invalid parmaeter Response                 */
#define DIAG_BAD_LEN_F  21    /* Invalid packet length Response             */
#define DIAG_BAD_DEV_F  22    /* Packet not accepted from device Response   */
#define DIAG_VOC_ERR_F  23    /* Error occured during processing of vocoder */
                              /*    request                                 */
#define DIAG_BAD_MODE_F 24    /* Packet not allowed in this mode            */
                              /*    ( online vs offline )                   */
#define DIAG_TAGRAPH_F  25    /* info for TA power and voice graphs         */
#define DIAG_MARKOV_F   26    /* Markov statistics                          */
#define DIAG_MARKOV_RESET_F 27  /* Reset of Markov statistics               */
#define DIAG_DIAG_VER_F 28    /* Return diag version for comparison to      */
                              /*    detect incompatabilities                */
#define DIAG_TS_F       29    /* Return a timestamp                         */
#define DIAG_TA_PARM_F  30    /* Set TA parameters                          */
#define DIAG_MSG_F      31    /* Request for msg report                     */
#define DIAG_HS_KEY_F   32    /* Handset Emulation -- keypress              */
#define DIAG_HS_LOCK_F  33    /* Handset Emulation -- lock or unlock        */
#define DIAG_HS_SCREEN_F  34  /* Handset Emulation -- display request       */
#define DIAG_PARM_GET_F 35    /* Parameter Retreival                        */
#define DIAG_PARM_SET_F 36    /* Parameter Download                         */
#define DIAG_REGIS_F    37    /* External device identification             */
#define DIAG_NV_READ_F  38    /* Read NV item                               */
#define DIAG_NV_WRITE_F 39    /* Write NV item                              */
#define DIAG_CONFIG_F   40    /* Configure table                            */
#define DIAG_CONTROL_F  41    /* Mode change request                        */
#define DIAG_ERR_READ_F 42    /* Error record retreival                     */
#define DIAG_ERR_CLEAR_F  43  /* Error record clear                         */
#define DIAG_SER_RESET_F  44  /* Symbol error rate counter reset            */
#define DIAG_SER_REPORT_F 45  /* Symbol error rate counter report           */
#define DIAG_TEST_F     46    /* Run a specified test                       */
#define DIAG_GET_DIPSW_F  47  /* Retreive the current dip switch setting    */
#define DIAG_SET_DIPSW_F  48  /* Write new dip switch setting               */
#define DIAG_VOC_PCM_LB_F 49  /* Start/Stop Vocoder PCM loopback            */
#define DIAG_VOC_PKT_LB_F 50  /* Start/Stop Vocoder PKT loopback            */
#define DIAG_ORIG_F     53    /* Originate a call                           */
#define DIAG_END_F      54    /* End a call                                 */
#define DIAG_DLOAD_F      58  /* Switch to downloader                       */
#define DIAG_TMOB_F       59  /* Test Mode Commands                         */
#define DIAG_SEQ_NUM_F    60  /* Request to begin sending seq_nums in pkts  */
#define DIAG_SLEEP_F      61  /* Control whether portable may sleep         */
#define DIAG_SYSTIME_F    62  /* Obtain System Time from the mobile         */
#define DIAG_STATE_F      63  /* Return the current state of the phone      */
#define DIAG_PILOT_SETS_F 64  /* Return all current sets of pilot           */
#define DIAG_SPC_F        65  /* Send the Service Prog. Code to allow SP    */
#define DIAG_BAD_SPC_MODE_F 66  /* Invalid nv_read/write because SP is locked */
#define DIAG_PARM_GET2_F  67  /* Get parms including MUX2: obsoletes PARM_GET */
#define DIAG_SERIAL_CHG_F 68  /* Serial mode change Request/Response        */
#define DIAG_PR_LIST_WR_F 72  /* Write Preferred Roaming list to the phone. */
#define DIAG_PR_LIST_RD_F 73  /* Read Preferred Roaming list from the phone. */
#define DIAG_BAD_SECURITY_MODE_F 74  /* An operation was attempted which
                                        required the phone to be in a
                                        security state that is wasn't -
                                        like unlocked */
#define   DIAG_SUBSYS_CMD_F		75
#define	DIAG_PIM_F		  84
#define DIAG_FS_OP_F      89  /* Performs an Embedded File 
                                 System (EFS) operation.                    */
#define DIAG_CONFIG_COMM_F	92	//115200 CX-300KM 2002.2.7 By Joe
#define DIAG_SUBSYS_CMD_VER_2_F    128 /* Subssytem dispatcher Version 2 (delayed response capable) */
#ifndef LGE_POPUP_TEST // bbkcap TEST
//#define DIAG_LGF_TOOLSDIAG_F	200
#define DIAG_TEST_POPUP_F		201
#endif
#define DIAG_TIME_TEST_F		202
#define DIAG_CELL_INFO_TEST_F		203
#define DIAG_LGF_TOOLSDIAG_F        205
#define DIAG_LGIT_RF_DIAG_F			208
#define DIAG_LGIT_FUNC_TEST_F       211

#define DIAG_EFS_MODE_SELECT_F    212
#define DIAG_LGE_SERIAL_NUM				213	//  hyjnho.choi@lge.com 2010/08/22 LAB1_FW : NV_Backup_Serial_No 
// 214번 DIAG COMMAND : Wi-Fi MAC Address READ & WRITE 를 위해서 예약함.
#define DIAG_LGE_WIFI_MAC_ADDRESS_F     	214
#define DIAG_GPS_TEST_CTRL_F        230
#define DIAG_GPS_TEST_RES_F         231
#define  DIAG_GPS_DATA_REQ_F	   232
#define DIAG_TDMB_F                233
#define DIAG_WEBDLOAD_COMMON_F      239
#define DIAG_TEST_MODE_F            250
#define DIAG_MAX_F              256

typedef enum {
  DIAG_SUBSYS_OEM                = 0,       /* Reserved for OEM use */
  DIAG_SUBSYS_ZREX               = 1,       /* ZREX */
  DIAG_SUBSYS_SD                 = 2,       /* System Determination */
  DIAG_SUBSYS_BT                 = 3,       /* Bluetooth */
  DIAG_SUBSYS_WCDMA              = 4,       /* WCDMA */
  DIAG_SUBSYS_HDR                = 5,       /* 1xEvDO */
  DIAG_SUBSYS_DIABLO             = 6,       /* DIABLO */
  DIAG_SUBSYS_TREX               = 7,       /* TREX - Off-target testing environments */
  DIAG_SUBSYS_GSM                = 8,       /* GSM */
  DIAG_SUBSYS_UMTS               = 9,       /* UMTS */
  DIAG_SUBSYS_HWTC               = 10,      /* HWTC */
  DIAG_SUBSYS_FTM                = 11,      /* Factory Test Mode */
  DIAG_SUBSYS_REX                = 12,      /* Rex */
  DIAG_SUBSYS_OS                 = DIAG_SUBSYS_REX,
  DIAG_SUBSYS_GPS                = 13,      /* Global Positioning System */
  DIAG_SUBSYS_WMS                = 14,      /* Wireless Messaging Service (WMS, SMS) */
  DIAG_SUBSYS_CM                 = 15,      /* Call Manager */
  DIAG_SUBSYS_HS                 = 16,      /* Handset */
  DIAG_SUBSYS_AUDIO_SETTINGS     = 17,      /* Audio Settings */
  DIAG_SUBSYS_DIAG_SERV          = 18,      /* DIAG Services */
  DIAG_SUBSYS_FS_MODEM           = 19,      /* File System - EFS2   FS_SUBSYS  */
  DIAG_SUBSYS_PORT_MAP_SETTINGS  = 20,      /* Port Map Settings */
  DIAG_SUBSYS_MEDIAPLAYER        = 21,      /* QCT Mediaplayer */
  DIAG_SUBSYS_QCAMERA            = 22,      /* QCT QCamera */
  DIAG_SUBSYS_MOBIMON            = 23,      /* QCT MobiMon */
  DIAG_SUBSYS_GUNIMON            = 24,      /* QCT GuniMon */
  DIAG_SUBSYS_LSM                = 25,      /* Location Services Manager */
  DIAG_SUBSYS_QCAMCORDER         = 26,      /* QCT QCamcorder */
  DIAG_SUBSYS_MUX1X              = 27,      /* Multiplexer */
  DIAG_SUBSYS_DATA1X             = 28,      /* Data */
  DIAG_SUBSYS_SRCH1X             = 29,      /* Searcher */
  DIAG_SUBSYS_CALLP1X            = 30,      /* Call Processor */
  DIAG_SUBSYS_APPS               = 31,      /* Applications */
  DIAG_SUBSYS_SETTINGS           = 32,      /* Settings */
  DIAG_SUBSYS_GSDI               = 33,      /* Generic SIM Driver Interface */
  DIAG_SUBSYS_TMC                = 34,      /* Task Main Controller */
  DIAG_SUBSYS_USB                = 35,      /* Universal Serial Bus */
  DIAG_SUBSYS_PM                 = 36,      /* Power Management */
  DIAG_SUBSYS_DEBUG              = 37,
  DIAG_SUBSYS_QTV                = 38,
  DIAG_SUBSYS_CLKRGM             = 39,      /* Clock Regime */
  DIAG_SUBSYS_DEVICES            = 40,
  DIAG_SUBSYS_WLAN               = 41,      /* 802.11 Technology */
  DIAG_SUBSYS_PS_DATA_LOGGING    = 42,      /* Data Path Logging */
  DIAG_SUBSYS_PS                 = DIAG_SUBSYS_PS_DATA_LOGGING,
  DIAG_SUBSYS_MFLO               = 43,      /* MediaFLO */
  DIAG_SUBSYS_DTV                = 44,      /* Digital TV */
  DIAG_SUBSYS_RRC                = 45,      /* WCDMA Radio Resource Control state */
  DIAG_SUBSYS_PROF               = 46,      /* Miscellaneous Profiling Related */
  DIAG_SUBSYS_TCXOMGR            = 47,
  DIAG_SUBSYS_NV                 = 48,      /* Non Volatile Memory */
  DIAG_SUBSYS_AUTOCONFIG         = 49,
  DIAG_SUBSYS_PARAMS             = 50,      /* Parameters required for debugging subsystems */
  DIAG_SUBSYS_MDDI               = 51,      /* Mobile Display Digital Interface */
  DIAG_SUBSYS_DS_ATCOP           = 52,
  DIAG_SUBSYS_L4LINUX            = 53,      /* L4/Linux */
  DIAG_SUBSYS_MVS                = 54,      /* Multimode Voice Services */
  DIAG_SUBSYS_CNV                = 55,      /* Compact NV */
  DIAG_SUBSYS_APIONE_PROGRAM     = 56,      /* apiOne */
  DIAG_SUBSYS_HIT                = 57,      /* Hardware Integration Test */
  DIAG_SUBSYS_DRM                = 58,      /* Digital Rights Management */
  DIAG_SUBSYS_DM                 = 59,      /* Device Management */
  DIAG_SUBSYS_FC                 = 60,      /* Flow Controller */
  DIAG_SUBSYS_MEMORY             = 61,      /* Malloc Manager */
  DIAG_SUBSYS_FS_ALTERNATE       = 62,      /* Alternate File System */
/* 20061016 jjong : Camera openeye */
  #ifdef LGE_OPENEYE_DIAG
  DIAG_SUBSYS_OPENEYE        = 200,
  #endif /* LGE_OPENEYE_DIAG */
  
  DIAG_SUBSYS_LAST,

  /* Subsystem IDs reserved for OEM use */
  DIAG_SUBSYS_RESERVED_OEM_0     = 250,
  DIAG_SUBSYS_RESERVED_OEM_1     = 251,
  DIAG_SUBSYS_RESERVED_OEM_2     = 252,
  DIAG_SUBSYS_RESERVED_OEM_3     = 253,
  DIAG_SUBSYS_RESERVED_OEM_4     = 254,
  DIAG_SUBSYS_LEGACY             = 255
} diagpkt_subsys_id_enum_type;

#define DIAG_WCDMA_ADDITIONAL_STATUS	15


#define   CMD_VERREQ  0x0C   /* Request software version info   (received)    */
#define   CMD_VERRSP  0x0D   /* Provide software version info   (transmitted) */



#define DIAG_SUBSYS_NV_WRITE2_F            0    /*DIAG_SUBSYS_NV subsys command for multiple NV-item write */
#define	DIAG_SUBSYS_NV_READ_EXT_F          1    /*DIAG_SUBSYS_NV ext subsys command for NV-item read */
#define DIAG_SUBSYS_NV_WRITE_EXT_F         2    /*DIAG_SUBSYS_NV ext subsys command for NV-item write */




#define EFS2_DIAG_HELLO     0 /* Parameter negotiation packet               */
#define EFS2_DIAG_QUERY     1 /* Send information about EFS2 params         */
#define EFS2_DIAG_OPEN      2 /* Open a file                                */
#define EFS2_DIAG_CLOSE     3 /* Close a file                               */
#define EFS2_DIAG_READ      4 /* Read a file                                */
#define EFS2_DIAG_WRITE     5 /* Write a file                               */
#define EFS2_DIAG_SYMLINK   6 /* Create a symbolic link                     */
#define EFS2_DIAG_READLINK  7 /* Read a symbolic link                       */
#define EFS2_DIAG_UNLINK    8 /* Remove a symbolic link or file             */
#define EFS2_DIAG_MKDIR     9 /* Create a directory                         */
#define EFS2_DIAG_RMDIR    10 /* Remove a directory                         */
#define EFS2_DIAG_OPENDIR  11 /* Open a directory for reading               */
#define EFS2_DIAG_READDIR  12 /* Read a directory                           */
#define EFS2_DIAG_CLOSEDIR 13 /* Close an open directory                    */
#define EFS2_DIAG_RENAME   14 /* Rename a file or directory                 */
#define EFS2_DIAG_STAT     15 /* Obtain information about a named file      */
#define EFS2_DIAG_LSTAT    16 /* Obtain information about a symbolic link   */
#define EFS2_DIAG_FSTAT    17 /* Obtain information about a file descriptor */
#define EFS2_DIAG_CHMOD    18 /* Change file permissions                    */
#define EFS2_DIAG_STATFS   19 /* Obtain file system information             */
#define EFS2_DIAG_ACCESS   20 /* Check a named file for accessibility       */
#define EFS2_DIAG_DEV_INFO    21 /* Get flash device info             */
#define EFS2_DIAG_FACT_IMAGE_START 22 /* Start data output for Factory Image*/
#define EFS2_DIAG_FACT_IMAGE_READ  23 /* Get data for Factory Image         */
#define EFS2_DIAG_FACT_IMAGE_END   24 /* End data output for Factory Image  */
#define EFS2_DIAG_PREP_FACT_IMAGE  25 /* Prepare file system for image dump */
#define EFS2_DIAG_PUT_DEPRECATED   26 /* Write an EFS item file             */
#define EFS2_DIAG_GET_DEPRECATED   27 /* Read an EFS item file              */
#define EFS2_DIAG_ERROR    28 /* Semd an EFS Error Packet back through DIAG */
#define EFS2_DIAG_EXTENDED_INFO 29 /* Get Extra information.                */
#define EFS2_DIAG_CHOWN         30 /* Change ownership                      */
#define EFS2_DIAG_BENCHMARK_START_TEST  31 /* Start Benchmark               */
#define EFS2_DIAG_BENCHMARK_GET_RESULTS 32 /* Get Benchmark Report          */
#define EFS2_DIAG_BENCHMARK_INIT        33 /* Init/Reset Benchmark          */
#define EFS2_DIAG_SET_RESERVATION       34 /* Set group reservation         */
#define EFS2_DIAG_SET_QUOTA             35 /* Set group quota               */
#define EFS2_DIAG_GET_GROUP_INFO        36 /* Retrieve Q&R values           */
#define EFS2_DIAG_DELTREE               37 /* Delete a Directory Tree       */
#define EFS2_DIAG_PUT                   38 /* Write a EFS item file in order*/
#define EFS2_DIAG_GET                   39 /* Read a EFS item file in order */
#define EFS2_DIAG_TRUNCATE              40 /* Truncate a file by the name   */
#define EFS2_DIAG_FTRUNCATE           41 /* Truncate a file by a descriptor */
#define EFS2_DIAG_STATVFS_V2       42 /* Obtains extensive file system info */
#define EFS2_DIAG_MD5SUM              43 /* Calculate md5 hash of a file  */
#define EFS2_DIAG_HOTPLUG_FORMAT        44 /* Format a Connected device */
#define EFS2_DIAG_SHRED                 45 /* Shred obsolete file content. */
#define EFS2_DIAG_SET_IDLE_DEV_EVT_DUR  46 /* Idle_dev_evt_dur value in mins */
#define EFS2_DIAG_HOTPLUG_DEVICE_INFO   47 /* get the hotplug device info.  */
#define EFS2_DIAG_SYNC_NO_WAIT    48 /* non-blocking sync of remotefs device */
#define EFS2_DIAG_SYNC_GET_STATUS  49 /* query previously issued sync status */
#define EFS2_DIAG_TRUNCATE64       50 /* Truncate a file by the name.        */
#define EFS2_DIAG_FTRUNCATE64      51 /* Truncate a file by a descriptor.    */
#define EFS2_DIAG_LSEEK64          52 /* Seek to requested file offset.      */
#define EFS2_DIAG_MAKE_GOLDEN_COPY  53 /* Make golden copy for Remote Storage*/
#define EFS2_DIAG_FILESYSTEM_IMAGE_OPEN 54 /*Open FileSystem Image extraction*/
#define EFS2_DIAG_FILESYSTEM_IMAGE_READ 55 /* Read File System Image.        */
#define EFS2_DIAG_FILESYSTEM_IMAGE_CLOSE 56 /* Close File System Image.      */


#endif  /* DIAGCMD_H */
