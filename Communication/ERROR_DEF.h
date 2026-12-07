/*===========================================================================

                           EDIT HISTORY FOR FILE
when       who     what, where, why
--------   ---     ----------------------------------------------------------

2002.05.03	sandman	최초작성

2002.05.05	Joe		Refurbish, Emergency Error define 추가. 어린이날 이짓 했슴
2002.05.13	Joe		SCR Down Error define 추가.

===============================================================================*/

//Process가 Error없이 잘 진행되었을때 return PASS
#define		PASS		1
//SCR Error가 발생했을때는 일반 Error Dialog를 띄우지 않으므로 따로 처리
#define		ERROR_SCR_ERROR		0



////////////////////////////////////////////////////////////////////////////////
//   Error Define을 가진 공통 말단 함수의 Error Define(1 ~ 999) 
////////////////////////////////////////////////////////////////////////////////

// ChangeToDM //
#define		ERROR_CHANGETODM_CHANGEDM										2

// Read_NV //
#define		ERROR_READNV_SPCWRITE											3
#define		ERROR_READNV_READVER											4

// DownLoadThreadProc //
#define		ERROR_DOWNLOADTHREADPROC_DOWNLOADSETTING						5
#define		ERROR_DOWNLOADTHREADPROC_DOWNLOADRAMWRITE						6
#define		ERROR_DOWNLOADTHREADPROC_DOWNLOADGO								7
#define		ERROR_DOWNLOADTHREADPROC_DOWNLOADERASE							8
#define		ERROR_DOWNLOADTHREADPROC_DOWNLOADBURNING						9
#define		ERROR_DOWNLOADTHREADPROC_DOWNLOADVERIFY							10
#define		ERROR_DOWNLOADTHREADPROC_DOWNLOADGOSTART						11

// SetBinFile //
#define     ERROR_SETBINFILE_OPEN											12

// Write_NV //
#define     ERROR_WRITENV_SPCWRITE											13

// EfsRead //
#define     ERROR_EFSREAD_NOTREADLGCFG										14
#define     ERROR_EFSREAD_LGCFGOVERRANGE									15
#define     ERROR_EFSREAD_NOPIMNOSCH										16
#define     ERROR_EFSREAD_FSDISPFILES										17
#define     ERROR_EFSREAD_FSREADFILE										18
#define     ERROR_EFSREAD_FSREADSTATUS										19

// EfsWrite //
#define     ERROR_EFSWRITE_SAVETOPHONE										20

//DataPartEraseProc //
#define		ERROR_DATAERASEPROC_DOWNLOADSETTING								21
#define		ERROR_DATAERASEPROC_DOWNLOADRAMWRITE							22
#define		ERROR_DATAERASEPROC_DOWNLOADGO									23
#define		ERROR_DATAERASEPROC_DOWNLOADERASE								24
#define		ERROR_DATAERASEPROC_DOWNLOADGOSTART								25

//PRLReadProc //
#define		ERROR_PRLREADPROC_OPEN											26
#define		ERROR_PRLREADPROC_READPRLFILE									27

//ModeOffline_D //
#define		ERROR_MODEOFFLINED_RSPCMDCODE									28
#define		ERROR_MODEOFFLINED_NOTRXACK										29
#define		ERROR_MODEOFFLINED_OVERTIME										30

//SPCWrite //
#define		ERROR_SPCWRITE_SPCWRITEPROC										31
#define		ERROR_SPCWRITE_ENABLEREADAKEY									32

//PRLDownloadProc //
#define		ERROR_PRLDOWNLOADPROC_OPEN										33
#define		ERROR_PRLDOWNLOADPROC_WRITEPRLFILEMSM3000						34
#define		ERROR_PRLDOWNLOADPROC_WRITEPRLFILE								35

//ModeReset //
#define		ERROR_MODERESET_RSPCMDCODE										36
#define		ERROR_MODERESET_NOTRXACK										37

//ScriptDownProcess //
#define		ERROR_SCRIPTDOWNPROC_LOADSCRFILE								38
#define		ERROR_SCRIPTDOWNPROC_DOSCRDOWN									39

//Script CalCheckProcess //
#define		ERROR_CALCHECKPROC_NVREAD										40
#define		ERROR_CALCHECKPROC_CALNOTFOUND									41

//NV read/write & Script Common Error (Item by Item) //
#define		ERROR_NV_COMMON													42

//NV read/write ENDCOMM Error
#define		ERROR_READNV_ENDCOMM											43
#define		ERROR_WRITENV_ENDCOMM											44
#define		ERROR_SCRIPTDOWNPROC_DOSCRDOWN_ENDCOMM							45

//Brew Preload
#define		ERROR_BREWPRELOAD_ERASE_ERROR									46
#define		ERROR_BREWPRELOAD_WRITE_ERROR									47

//MMS Preload
#define		ERROR_MMSPRELOAD_FILESET_ERROR									48

//Version
#define		ERROR_SCRDOWNLOAD_VERSION										49

//TST IRDA 
#define		ERROR_SCR_TSTIRDA												50

////////////////////////////////////////////////////////////////////////////////
//   Upgrade Download 에 관련된 ERROR Define (101000 ~  )
////////////////////////////////////////////////////////////////////////////////

#define		ERROR_UPGRADE_CHANGETODM1										101000
#define		ERROR_UPGRADE_READNV1											102000
#define		ERROR_UPGRADE_DOWNLOADTHREADPROC1								103000
#define		ERROR_UPGRADE_CHANGETODM2										104000
#define		ERROR_UPGRADE_WRITENV1											105000
#define		ERROR_UPGRADE_PRLWRITE1											106000
#define		ERROR_UPGRADE_BREWPRELOAD										107000
#define		ERROR_UPGRADE_SCRIPTDOWNPROCESS1								108000
#define		ERROR_UPGRADE_CHANGETODM3										109000
#define		ERROR_UPGRADE_READNV2											110000
#define		ERROR_UPGRADE_EFSREAD											111000
#define		ERROR_UPGRADE_DOWNLOADTHREADPROC2								112000
#define		ERROR_UPGRADE_CHANGETODM4										113000
#define		ERROR_UPGRADE_EFSWRITE											114000
#define		ERROR_UPGRADE_SCRIPTDOWNPROCESS2								115000
#define		ERROR_UPGRADE_CHANGETODM5										116000
#define		ERROR_UPGRADE_WRITENV2											117000
#define		ERROR_UPGRADE_PRLWRITE2											118000
#define		ERROR_UPGRADE_SETBINFILE										119000
#define		ERROR_UPGRADE_MODERESET											120000
#define		ERROR_UPGRADE_BREWPATH											121000
#define		ERROR_UPGRADE_CHANGETODM6										122000

////////////////////////////////////////////////////////////////////////////////
//   Binary Download 에 관련된 ERROR Define (201000 ~  )
////////////////////////////////////////////////////////////////////////////////

#define     ERROR_BINDOWNLOAD_SETBINFILE									201000
#define		ERROR_BINDOWNLOAD_CHANGETODM_1									202000
#define		ERROR_BINDOWNLOAD_READNV										203000
#define		ERROR_BINDOWNLOAD_DOWNLOADTHREADPROC							204000
#define		ERROR_BINDOWNLOAD_CHANGETODM_2									205000
#define		ERROR_BINDOWNLOAD_WRITENV										206000
#define		ERROR_BINDOWNLOAD_MODERESET										207000


////////////////////////////////////////////////////////////////////////////////
//   SCR Download 에 관련된 ERROR Define (301000 ~  )
////////////////////////////////////////////////////////////////////////////////

#define     ERROR_SCRDOWNLOAD_CHANGETODM									301000
#define     ERROR_SCRDOWNLOAD_PRLWRITE										302000
#define     ERROR_SCRDOWNLOAD_CALCHECKPROC1									303000
#define     ERROR_SCRDOWNLOAD_CALCHECKPROC2									304000
#define     ERROR_SCRDOWNLOAD_SCRIPTDOWNPROCESS								305000
#define     ERROR_SCRDOWNLOAD_READNV										306000
#define     ERROR_SCRDOWNLOAD_WRITENV										307000
#define     ERROR_SCRDOWNLOAD_DATAERASEPROC									308000

////////////////////////////////////////////////////////////////////////////////
//   PRL Download 에 관련된 ERROR Define (401000 ~  )
////////////////////////////////////////////////////////////////////////////////

#define     ERROR_PRLREAD_PRLREADPROC										401000

#define		ERROR_PRLWRITE_CHANGETODM										402000
#define		ERROR_PRLWRITE_MODEOFFLINED										403000
#define		ERROR_PRLWRITE_SPCWRITE											404000
#define		ERROR_PRLWRITE_PRLDOWNLOADPROC									405000
#define     ERROR_PRLWRITE_MODERESET										406000
#define		ERROR_PRLREAD_CHANGETODM										407000



////////////////////////////////////////////////////////////////////////////////
//   Refurbish 에 관련된 ERROR Define (501000 ~  )
////////////////////////////////////////////////////////////////////////////////

#define     ERROR_REFURBISH_CHANGETODM1										501000
#define		ERROR_REFURBISH_READNV											502000
#define		ERROR_REFURBISH_DATAERASEPROC									503000
#define		ERROR_REFURBISH_CHANGETODM2										504000
#define		ERROR_REFURBISH_WRITENV											505000
#define		ERROR_REFURBISH_SCRIPTDOWNPROCESS								506000


////////////////////////////////////////////////////////////////////////////////
//   Emergency 에 관련된 ERROR Define (601000 ~  )
////////////////////////////////////////////////////////////////////////////////

#define     ERROR_EMERGENCY_PORTOPEN										601000
#define		ERROR_EMERGENCY_DOWNLOADTHREADPROC								602000


////////////////////////////////////////////////////////////////////////////////
//   NV Edit 에 관련된 ERROR Define (701000 ~  )
////////////////////////////////////////////////////////////////////////////////

#define		ERROR_NVEDIT_CHANGETODM1										701000
#define		ERROR_NVEDIT_READNV1											702000
#define		ERROR_NVEDIT_CHANGETODM2										703000
#define		ERROR_NVEDIT_WRITENV											704000
#define		ERROR_NVEDIT_CHANGETODM3										705000
#define		ERROR_NVEDIT_READNV2											706000
#define		ERROR_NVEDIT_END												707000
