// SysUtil.h: interface for the SysUtil class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_SYSUTIL_H__1BB7584A_2C0B_47AD_A537_B6D238E04C7F__INCLUDED_)
#define AFX_SYSUTIL_H__1BB7584A_2C0B_47AD_A537_B6D238E04C7F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


typedef enum
{
	DATA_TYPE_BIN8,
	DATA_TYPE_UINT8,
	DATA_TYPE_INT8,
	DATA_TYPE_BYTE_HEX,
	DATA_TYPE_BIN16,
	DATA_TYPE_UINT16,
	DATA_TYPE_INT16,
	DATA_TYPE_WORD_HEX,
	DATA_TYPE_BIN32,
	DATA_TYPE_UINT32,
	DATA_TYPE_INT32,
	DATA_TYPE_DWORD_HEX,
	DATA_TYPE_BIN64,
	DATA_TYPE_UINT64,
	DATA_TYPE_INT64,
	DATA_TYPE_QWORD_HEX,
	DATA_TYPE_STRING
}data_type_list;

#define TIME_JUL_OFFSET_S         432000UL
#define TIME_JUL_QUAD_YEAR        (366+(3*365))
#define TIME_JUL_BASE_YEAR        1980

typedef struct sys_plmn_id_s
{
  unsigned char                                identity[3];
} sys_plmn_id_s_type;

typedef struct
{
  unsigned short                          year;
  unsigned short                          month;
  unsigned short                          day;
  unsigned short                          hour;
  unsigned short                          minute;
  unsigned short                          second;
  unsigned short                          day_of_week;
}time_julian_type;
#define MAX_DISPLAY_TEXT_LEN       255

#define LCD_COLUMNS       12

class SysUtil  
{
public:
void  cm_util_pack(unsigned char *coded_data,  unsigned char num_chars, const unsigned char *string_to_convert);
void cm_util_unpack(const unsigned char *user_data, unsigned char num_chars, unsigned char *message_string);
void cm_util_def_alphabet_to_ascii(const unsigned char    *default_alphabet_string,unsigned char num_chars, unsigned char *ascii_string);
void cm_util_ascii_to_def_alphabet(unsigned char  *default_alphabet_string, unsigned char num_chars, const unsigned char *ascii_string);
void sys_plmn_set_mcc_mnc(boolean mnc_includes_pcs_digit, unsigned int mcc, unsigned int mnc, sys_plmn_id_s_type*   plmn_ptr);
void sys_plmn_undefine_plmn_id(sys_plmn_id_s_type*  plmn_ptr);
unsigned int div4x2(unsigned int dividend, unsigned short  divisor, unsigned short  *rem_ptr);
void time_jul_from_secs(unsigned int secs, time_julian_type *julian);
unsigned int time_jul_to_secs(const time_julian_type *julian);
unsigned int StrToHex(char* buf);
unsigned int ttt(int n);














	SysUtil();
	virtual ~SysUtil();

};



#endif // !defined(AFX_SYSUTIL_H__1BB7584A_2C0B_47AD_A537_B6D238E04C7F__INCLUDED_)
