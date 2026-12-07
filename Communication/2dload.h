#ifndef DLOAD_H
#define DLOAD_H

/* --------------------------------------------------------------------------
                        DOWNLOAD COMMANDS

  These are the download commands understood by this implementation
-----------------------------------------------------------------------------*/

#define         DLOAD_WRITE_F           1        /* Write a block of memory  */
#define         DLOAD_ERASE_F           4        /* Erase a block of memory  */
#define         DLOAD_GO_F              5        /* Jump to a memory address */
#define         DLOAD_NOOP_F            6        /* No-operation             */
#define         DLOAD_PARAM_F           7        /* Parameter request        */
#define         DLOAD_FLASH_WRITE_F     9        /* Parameter request        */
#define         DLOAD_FLASH_ERASE_F     10   /* Parameter request        */
#define         DLOAD_CHK_SUM_F         11   /* Parameter request        */
#define         DLOAD_CHK_SUM_F1         12   /* Parameter request  */
#define         DLOAD_FLASH_ID_F        13     /*qunam adds*/
#define         DLOAD_FLASH_ID_SET_F   14     /*qunam adds*/
#define         DLOAD_MISC_CMD_F       15 
#define         DLOAD_READ_CMD_F       16
#define         DLOAD_RESET_F          19
#define         DLOAD_MEM_READ_F       68 ////
#define         DLOAD_PIM_ERASE_F       64 
#define         DLOAD_PIM_WRITE_F       65 
#define         DLOAD_MISC_3000_F       66
#define         DLOAD_FLASH_ERASE_2_F       79   // EFS 영역(4 ~ 7 ) 지우기  by kok 03.01.13
#define         DLOAD_FLASH_ERASE_BOOT_F     80
#define         DLOAD_FLASH_ERASE_CODE_F     81   //기존의 code 지우기
#define         DLOAD_FLASH_ERASE_IMAGE_F    82   // 음성 영역 지우기 
#define         DLOAD_FLASH_ERASE_NV_F       83   // EFS 영역(5 ~ 8) 지우기 
#define         DLOAD_FLASH_ERASE_DATA_F     84   // 테마 영역 지우기 
#define         DLOAD_DM110_DATA_ERASE_F  85
#define         DLOAD_WEVER_NET_ERASE_F   90
#define         DLOAD_D900_CODE_ERASE_F   96
#define         DLOAD_D900_USER_ERASE_F   97
#define         DLOAD_D900_BOOT_ERASE_F   DLOAD_FLASH_ERASE_BOOT_F
#define         DLOAD_DATA_FLASH_ERASE_F  98

/* --------------------------------------------------------------------------
                            NAK RESPONSE

 These are the download ack commands
-----------------------------------------------------------------------------*/

#define         DLOAD_NAK_F     3        /* Nak command */


/* --------------------------------------------------------------------------
                        PARAMETER RESPONSE

 These are the download ack commands
-----------------------------------------------------------------------------*/

#define         DLOAD_PARAM_RSP_F            /* Rsponse for parameter req cmd */

/* --------------------------------------------------------------------------
                           NAK REASON

 These are the download nak commands
-----------------------------------------------------------------------------*/

#define         BAD_CHECKSUM    1        /* Bad checksum  */
#define         INVALID_DEST    2        /* Invalid destination address */
#define         INVALID_LEN     3        /* Invalid length */
#define         EARLY_END       4        /* Unexpected end of packet */
#define         DATA_TOO_BIG    5        /* Data length too large for buffer */
#define         INVALID_CMD     6        /* Unknow/invalid command */

/* --------------------------------------------------------------------------
                          ACK RESPONSE

 These are the download nak commands
-----------------------------------------------------------------------------*/

#define         DLOAD_ACK_F     2        /* Ack command */





#define         RX_BUF_LEN      1024
//KYT
//#define         TARGET_RAM_START_ADDR      (dword)0x10000000
#define         TARGET_RAM_START_ADDR      (dword)0x08000000
//#define         TARGET_FLASH_START_ADDR    (dword)0x40000000
#endif /* DLOAD_H */

