// api.h

#ifndef _API_
#define	_API_


/*===========================================================================

                DEFINITIONS AND DECLARATIONS FOR MODULE

This section contains definitions for constants, macros, types, variables
and other items needed by this module.

===========================================================================*/

/*---------------------------------------------------------------------
**                     Time Translation Tables
**
** The following tables are used for making conversions between
** Julian dates and number of seconds.
**---------------------------------------------------------------------
*/

/* This is the number of days in a leap year set. A leap year set 
** includes 1 leap year, and 3 normal years.
*/
#define QUAD_YEAR       (366+(3*365))

/* The year_tab table is used for determining the number of days which
** have elapsed since the start of each year of a leap year set. It has
** 1 extra entry which is used when trying to find a 'bracketing' year.
** The search is for a day >= year_tab[i] and day < year_tab[i+1].
*/
const WORD year_tab[] = {
  0,                            /* Year 0 (leap year) */
  366,                          /* Year 1             */
  366+365,                      /* Year 2             */
  366+365+365,                  /* Year 3             */
  366+365+365+365               /* Bracket year       */
};

/* The norm_month_tab table holds the number of cumulative days that have
** elapsed as of the end of each month during a non-leap year.
*/
const WORD norm_month_tab[] = {
  0,                                    /* --- */
  31,                                   /* Jan */
  31+28,                                /* Feb */
  31+28+31,                             /* Mar */
  31+28+31+30,                          /* Apr */
  31+28+31+30+31,                       /* May */
  31+28+31+30+31+30,                    /* Jun */
  31+28+31+30+31+30+31,                 /* Jul */
  31+28+31+30+31+30+31+31,              /* Aug */
  31+28+31+30+31+30+31+31+30,           /* Sep */
  31+28+31+30+31+30+31+31+30+31,        /* Oct */
  31+28+31+30+31+30+31+31+30+31+30,     /* Nov */
  31+28+31+30+31+30+31+31+30+31+30+31   /* Dec */
};

/* The leap_month_tab table holds the number of cumulative days that have
** elapsed as of the end of each month during a leap year.
*/
const WORD leap_month_tab[] = {
  0,                                    /* --- */
  31,                                   /* Jan */
  31+29,                                /* Feb */
  31+29+31,                             /* Mar */
  31+29+31+30,                          /* Apr */
  31+29+31+30+31,                       /* May */
  31+29+31+30+31+30,                    /* Jun */
  31+29+31+30+31+30+31,                 /* Jul */
  31+29+31+30+31+30+31+31,              /* Aug */
  31+29+31+30+31+30+31+31+30,           /* Sep */
  31+29+31+30+31+30+31+31+30+31,        /* Oct */
  31+29+31+30+31+30+31+31+30+31+30,     /* Nov */
  31+29+31+30+31+30+31+31+30+31+30+31   /* Dec */
};

/* The day_offset table holds the number of days to offset
** as of the end of each year.
*/
const WORD day_offset[] = {
  1,                                    /* Year 0 (leap year) */
  1+2,                                  /* Year 1             */
  1+2+1,                                /* Year 2             */
  1+2+1+1                               /* Year 3             */
};

#define BASE_YEAR       1980

/*
** Some calculations are made easier by basing a date on January 1 instead
** of January 6. These constants make that conversion easy.
*/

#define CLK_OFFSET_MS   432000000L
   /* 5 days (duration between Jan 1 and Jan 6), expressed as milliseconds. */

#define CLK_OFFSET_S    432000L
   /* 5 days (duration between Jan 1 and Jan 6), expressed as seconds. */

typedef struct 
{
	WORD year;            /* Year [1980..2100]                            */
	WORD month;           /* Month of year [1..12]                        */
	WORD day;             /* Day of month [1..31] or day of year [1..366] */
	WORD hour;            /* Hour of day [0..23]                          */
	WORD minute;          /* Minute of hour [0..59]                       */
	WORD second;          /* Second of minute [0..59]                     */
	WORD day_of_week;     /* Day of the week [0..6] Monday..Sunday        */
} clk_julian_type;


/* Residual CRC value to compare against return value of crc_30_calc().
** Use crc_30_calc() to calculate a 30 bit CRC, and append it to the buffer.
** When crc_30_calc() is applied to the unchanged result, it returns CRC_30_OK.
*/
#define  CRC_30_OK  0x0B105AA5

/* Mask for CRC-30 polynomial:
**
**      x^30+x^29+x^21+x^20+x^15+x^13+x^12+x^11+x^8+x^7+x^6+x^2+x^1+1
**
** Note:  the x^30 tap is left off, it's implicit.
*/
#define CRC_30_POLYNOMIAL       0x6030B9C7

/* Seed value for CRC register.  The all ones seed allows detection of
** an entire data stream of zeroes.
*/
#define CRC_30_SEED             0x3FFFFFFF




//bool			IsValidImportFile(CString sFileName);
int			_IsValidImportFile(CString sFileName, char delimiter);
int			CountField(CString line, char delimiter);
CString		CSVReadString(CStdioFile & file, int * pLineNumber);
bool		IsEndOfCSVString(CString line, int & isIn);
CString		GetLineFromFile(int count, CString sFileName);
bool		PrintOutText(CDC *pdc,CString text,CRect region);
CString		GetPathName(CString path);
bool		CompareID(int id1, int id2);
int			CompareFuncID(int id1, int id2);
int			GetCount(CString& line, char delimiter);

void		MakeHyphenNumber(CString & sNaked);
bool		IsAllDigit(CString number);
DWORD		GetCRC32(BYTE *data, int len);
void		DeleteCObArray(CObArray& a);
//DWORD		MemoGetHash(CMemoItem* pItem);
DWORD		clk_julian_to_secs(clk_julian_type *julian_ptr);
void		clk_secs_to_julian(DWORD secs,	clk_julian_type *julian_ptr);
DWORD		crc_30_calc(BYTE *buf_ptr, WORD len);

//For TM910
int			PackBuffer(BYTE *DestinationBuffer, const char *format, ...);
int			UnpackBuffer(BYTE *SourceBuffer, const char *format, ...);

//For TM520 
byte		GetIndex(byte *Number);

#define GetWord(b) 		((WORD)(b)[0] << 8 | (WORD)(b)[1])
#define GetDword(b)		((DWORD)(b)[0] << 24 | (DWORD)(b)[1] << 16 | (DWORD)(b)[2] << 8 | (DWORD)(b)[3])

#endif //_API_