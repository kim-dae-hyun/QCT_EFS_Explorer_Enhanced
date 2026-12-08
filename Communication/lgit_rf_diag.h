#ifndef DIAG_LGIT_RF_DIAG_H
#define DIAG_LGIT_RF_DIAG_H
#pragma pack(1)
typedef enum
{
  RFDIAG_DEBUG_SCRN_REQ_CMD = 0,
  RFDIAG_LOAD_NV_ITEM_CMD = 1,
  RFDIAG_DEBUG_SCRN_OFF_CMD = 2,
  RFDIAG_GET_NV_ITEM_INDEX_CMD = 3,
  RFDIAG_GET_MOBILE_INFO = 4,
  RFDIAG_GET_EXTERNAL_THERM = 5,
  RFDIAG_GET_INTERNAL_THERM = 6,
  RFDIAG_ADC_READ = 7,
  RFDIAG_GET_HDET = 8, /* GET HDET VALUE*/
  RFDIAG_GET_PROJECT_CODE = 9,
  RFDIAG_FLAG_SET_CMD = 10,
  RFDIAG_FLAG_GET_CMD = 11,  
  RFDIAG_NV_ITEM_WRITE_CMD = 12,
  RFDIAG_GET_RF_THERM_INFO = 13,

  RFDIAG_SET_RDM_DEV_SRV = 14,		// rdm_map_set_dev_services

  // shpark, add the new diag command for functional test in mass production (audio loop test, gpio test)
  #ifdef FEATURE_LGIT_FUNC_TEST_FOR_MP
  RFDIAG_SET_FUNC_TEST_MODE = 15,
  RFDIAG_SET_AUDIO_LOOP_BACK = 16,
  RFDIAG_SET_GPIO_BOOT_OK = 17,
  RFDIAG_SET_GPIO_EM_MSG = 18,
  RFDIAG_SET_GPIO_END_48H = 19,
  RFDIAG_SET_GPIO_AUDIO_ON = 20,
  RFDIAG_SET_GPIO_USB_VBUS = 21,
  RFDIAG_SET_GPIO_UART_CHIP_EN = 22,
  RFDIAG_SET_GPIO_UART_SW_SEL = 23,
  #endif

  // shpark, add for Factory Reset
  RFDIAG_SET_FACTORY_RESET = 24,

  // shpark, add for exception test
  RFDIAG_SET_MODEM_EXCEPTION = 25,

  //swjo, return device mapping service
  RFDIAG_GET_RDM_DEV_SRV = 26,		// rdm_map_get_dev_services

  // shpark, add the new diag command for functional test in mass production (pcm interface test)
  #ifdef FEATURE_LGIT_FUNC_TEST_FOR_MP
  RFDIAG_SET_GPIO_PCM_CLK = 27,
  RFDIAG_SET_GPIO_PCM_SYNC = 28,
  RFDIAG_SET_GPIO_PCM_RXD = 29,
  RFDIAG_SET_GPIO_PCM_TXD = 30,
  #endif

  #ifdef FEATURE_LGIT_FORCE_SLEEP_SIMULATION
  RFDIAG_SET_FORCE_SLEEP_MODE = 31,
  #endif

  #ifdef FEATURE_LGIT_UICC_DIAG_ONCHIP
  RFDIAG_SET_ONCHIP_MODE = 32,
  #endif

  RFDIAG_READ_MIN_NUMBER = 33,
  RFDIAG_WRITE_MIN_NUMBER = 34,

  RFDIAG_READ_MDN_NUMBER = 35,
  RFDIAG_WRITE_MDN_NUMBER = 36,

 //hslim, add the new diag command for functional test in mass production (uart interface test)
  #ifdef FEATURE_LGIT_FUNC_TEST_FOR_MP
  RFDIAG_SET_GPIO_UART_RXD = 37,
  RFDIAG_SET_GPIO_UART_TXD = 38,
  RFDIAG_SET_GPIO_UART_RFR = 39,
  RFDIAG_SET_GPIO_UART_CTS = 40,
  #endif

  #ifdef FEATURE_LGIT_UICC_DIAG_ONCHIP
  RFDIAG_SET_LTE_ONCHIP_MODE = 41,
  #endif
  
  // shpark, add to control the EFS all items (include NVM) could be displayed or not. 20131104
  RFDIAG_DISPLAY_ALL_EFS = 42,
  
  #ifdef FEATURE_LGIT_RF_CAL_VERIFY_NV
  //jjson - to verify cal. NV
  RFDIAG_CAL_VERIFY_NV = 43,
  #endif
  
  #ifdef FEATURE_LGIT_HARMAN  
  RFDIAG_SET_GPIO_ANT_MAIN = 44,
  RFDIAG_SET_GPIO_ANT_DIV = 45,
  RFDIAG_SET_GPIO_ANT_SWITCH = 46,  
  RFDIAG_GET_ANT_ADC = 47,
  #endif

  #ifdef FEATURE_LGIT_ANT_DETECT     
  RFDIAG_SET_GPIO_ANT_MAIN = 44,
  RFDIAG_SET_GPIO_ANT_DIV = 45,    
  RFDIAG_GET_ANT_ADC = 47,
  #endif

  #ifdef FEATURE_LGIT_SAVE_EXCEPTION_INFO_TO_EFS  
  RFDIAG_GET_RESET_COUNT = 48,
  #endif
   
    /* 49~50번은 타 모델과 sync 를 마추기 위해서 merge 함. 
    #ifdef FEATURE_LGIT_VZW_DIAG_CLEAR_MRU
    RFDIAG_SET_VZW_CLEAR_MRU = 49,
    #endif

    #ifdef FEATURE_LGIT_GPIO_AM_NOISE  
    RFDIAG_DCDCSW = 50,
    #endif 
    */
  #ifdef FEATURE_LGIT_SAVE_EXCEPTION_INFO_TO_EFS  
  RFDIAG_GET_RESET_COUNT_ERASE = 51,
  #endif
  
  //Test Cmd
  RFDIAG_LCD_DUMP_CMD = 0x1000,
  RFDIAG_WDOG_RESET_CMD,  
  RFDIAG_GET_DEBUG_SCRN_VALUE,  
  RFDIAG_SET_LED_CTRL,
  RFDIAG_SET_GCF_MODE,
  RFDIAG_GET_PRACH_INDEX,
  RFDIAG_GET_GSM_TEMP_INDEX,
  RFDIAG_LGIT_CMD_MAX
} rf_diag_dm_cmd_type;


#define RFDIAG_MODEL_LEN 30
#define RFDIAG_REL_VER_LEN 30
#define RFDIAG_HW_VER_LEN 30
#define RFDIAG_BB_VER_LEN 30
#define RFDIAG_NV_VER_LEN 30




typedef struct 
{
  char model_code[RFDIAG_MODEL_LEN+1];
  char release_ver[RFDIAG_REL_VER_LEN+1];
  char hw_version[RFDIAG_HW_VER_LEN+1];
  char bb_version[RFDIAG_BB_VER_LEN+1];
  char nv_version[RFDIAG_NV_VER_LEN+1];
} rf_diag_mobile_info_type;

typedef struct
{
  uint16 raw_therm;
  uint16 scaled_therm;
  int therm_index;

  uint16 hdet_value;
  int chan_index;
  int16 rftxplim_tx_agc_adj;
} rf_diag_rf_therm_info;

typedef union   
{
  byte gen_byte;
  word gen_word;
  dword gen_dword;
  byte flags[6];
  rf_diag_mobile_info_type mobile_info;
  rf_diag_rf_therm_info therm_info;	
} rf_diag_param_type;

#ifdef FEATURE_LGIT_UICC_FACTORY
typedef enum {
  RFDIAG_UICC_NO_SIM,
  RFDIAG_UICC_NOT_SUPPORTED,
  RFDIAG_UICC_SIM_INIT_COMPLETED
} rf_diag_uicc_status;

typedef enum {
  UIM_CARD_STATE_ABSENT         = 0,
  UIM_CARD_STATE_PRESENT        = 1,
  UIM_CARD_STATE_ERROR          = 2
} toolsdiag_uim_card_state_type;

typedef enum {
  UIM_AUTH_USIM,
  UIM_AUTH_ISIM,
  UIM_AUTH_CSIM
} uicc_auth_type;

typedef enum {
  UIM_APP_STATE_UNKNOWN         = 0,
  UIM_APP_STATE_DETECTED        = 1,
  UIM_APP_STATE_PIN_REQUIRED    = 2,
  UIM_APP_STATE_PUK1_REQUIRED   = 3,
  UIM_APP_STATE_PERSO           = 4,
  UIM_APP_STATE_BLOCKED         = 5,
  UIM_APP_STATE_ILLEGAL         = 6,
  UIM_APP_STATE_READY           = 7
} toolsdiag_uim_app_state_type;

#define TOOLSDIAG_ICCID_LEN (10)

typedef struct
{
  boolean cmd_status;                           //command status  
  char iccid[TOOLSDIAG_ICCID_LEN*2+1];             //iccid data
} rfdiag_usim_iccid_type;
#endif



#pragma pack()
#endif 

