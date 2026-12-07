// SysUtil.cpp: implementation of the SysUtil class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "SysUtil.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

SysUtil::SysUtil()
{

}

SysUtil::~SysUtil()
{

}
static const unsigned char ascii_to_def_alpha_table[] =
{
0x2E,0x2E,0x2E,0x2E,0x2E,0x2E,0x2E,0x2E,0x2E,0x2E,0x0A,0x2E,0x2E,0x0D,0x2E,0x2E,
0x2E,0x2E,0x2E,0x2E,0x2E,0x2E,0x2E,0x2E,0x2E,0x2E,0x2E,0x2E,0x2E,0x2E,0x2E,0x2E,
0x20,0x21,0x22,0x23,0x02,0x25,0x26,0x27,0x28,0x29,0x2A,0x2B,0x2C,0x2D,0x2E,0x2F,
0x30,0x31,0x32,0x33,0x34,0x35,0x36,0x37,0x38,0x39,0x3A,0x3B,0x3C,0x3D,0x3E,0x3F,
0x00,0x41,0x42,0x43,0x44,0x45,0x46,0x47,0x48,0x49,0x4A,0x4B,0x4C,0x4D,0x4E,0x4F,
0x50,0x51,0x52,0x53,0x54,0x55,0x56,0x57,0x58,0x59,0x5A,0x28,0x2F,0x29,0x2E,0x2D,
0x2F,0x61,0x62,0x63,0x64,0x65,0x66,0x67,0x68,0x69,0x6A,0x6B,0x6C,0x6D,0x6E,0x6F,
0x70,0x71,0x72,0x73,0x74,0x75,0x76,0x77,0x78,0x79,0x7A,0x21,0x2F,0x29,0x2D,0x2E
};

static const char def_alpha_to_ascii_table[] =
{
 '@', '#', '$', 'Y', 'e', 'e', 'u', 'i', 'o', 'C',0x0A, 'O', 'o',0x0D, 'A', 'a',
 'D', ' ', '?', '?', 'L', 'O', 'P', '?', 'S', 'T', '?', ' ', 'A', 'a', 's', 'E',
 ' ', '!',0x22, '#', '?', '%', '&',0x27, '(', ')', '*', '+', ',', '-', '.', '/',
 '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', ':', ';', '<', '=', '>', '?',
 '!', 'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M', 'N', 'O',
 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z', 'A', 'O', 'N', 'U', 'S',
 '?', 'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j', 'k', 'l', 'm', 'n', 'o',
 'p', 'q', 'r', 's', 't', 'u', 'v', 'w', 'x', 'y', 'z', 'a', 'o', 'n', 'u', 'a'
};

const unsigned short year_tab[] = {
  0,                            /* Year 0 (leap year) */
  366,                          /* Year 1             */
  366+365,                      /* Year 2             */
  366+365+365,                  /* Year 3             */
  366+365+365+365               /* Bracket year       */
};

const unsigned short day_offset[] = {
  1,                                    /* Year 0 (leap year) */
  1+2,                                  /* Year 1             */
  1+2+1,                                /* Year 2             */
  1+2+1+1                               /* Year 3             */
};

const unsigned short  norm_month_tab[] = {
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
const unsigned short  leap_month_tab[] = {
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

void  SysUtil::cm_util_pack(
  unsigned char         *coded_data,

  unsigned char         num_chars,

  const unsigned char         *string_to_convert
)
{

   unsigned char up;
   unsigned char down;
   unsigned char coded_length;
   unsigned char index;
   unsigned char coded_index = 0;
   boolean added = FALSE;

   if ((num_chars % 8) == 0)
   {
      coded_length = (unsigned char) (( num_chars * 7) / 8);
   }
   else
   {
      coded_length = (unsigned char) (((num_chars * 7) / 8) + 1);
   }

   for (coded_index = 0; coded_index < coded_length; coded_index++)
   {
      coded_data[coded_index] = 0;
   }

   coded_index = 0;

   for (index = 0; index < num_chars; index++)
   {

      if ((coded_index % 7) == 0)
      {
         if (added == FALSE)
         {
            coded_data[coded_index] = string_to_convert[index];
            added = TRUE;
         }
         else
         {
            up = (string_to_convert[index] << (8 - ((coded_index + 1) % 7))); /*lint !e734 */
            down = (string_to_convert[index] >> ((coded_index + 1) % 7));

            coded_data[coded_index] |= up;
            coded_data[coded_index + 1] |= down;

            coded_index++;
            added = FALSE;
         }
      }

      else if ((coded_index % 7) == 6)
      {
         coded_data[coded_index] |= (unsigned char) (string_to_convert[index] << 1);
         coded_index++;
      }

      else
      {

         up = (string_to_convert[index] << (8 - ((coded_index + 1) % 7))); /*lint !e734 */
         down = (string_to_convert[index] >> ((coded_index + 1) % 7));

         coded_data[coded_index] |= up;
         coded_data[coded_index + 1] |= down;

         coded_index++;
      }
   }
}


void SysUtil::cm_util_unpack(const unsigned char *user_data, unsigned char num_chars, unsigned char *message_string)
{

  unsigned char index = 0;
  int  loop_index;
  unsigned char  no_bit_mask;
  unsigned char  actual;
  unsigned char  next = 0;
  char character;
  bool overwriting = FALSE;
  unsigned char  byte_number;
  unsigned char  char_counter = 0;

  /* - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */
  /* - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

  no_bit_mask = 0x7F;

  if (((num_chars * 7) % 8) != 0)
  {
     byte_number = (byte) (((num_chars * 7) / 8) + 1);
  }
  else
  {
     byte_number = (byte) ((num_chars * 7) / 8);
  }

  /*
  ** in this loop, index =        byte counter,
  **               char_counter = char counter.
  */

  char_counter = 0;
  for (loop_index = 0; loop_index < byte_number; loop_index++)
  {
     if ((loop_index % 7) == 0)
     {
        no_bit_mask = 0x7F;
     }

     actual = user_data[loop_index] & no_bit_mask;

     character = actual;
     character <<= (loop_index % 7); /*lint !e734 */
     next >>= (8 - (loop_index % 7));
     character |= next;

     /*
     ** add char to buffer
     */

     message_string[char_counter] = character;
     if( char_counter < MAX_DISPLAY_TEXT_LEN - 2 )
     {
        char_counter++;
     }

     next = user_data[loop_index] & ~(no_bit_mask);

     if ((loop_index % 7) == 6)
     {
        next >>= 1;
        character = next;

        if (next == 0x0A)
        {

           /*********************************/
           /* This is a Line Feed character */
           /*********************************/

           index = LCD_COLUMNS - char_counter % LCD_COLUMNS;

           while (index != 0)
           {
              message_string[char_counter] = ' ';
              if( char_counter < MAX_DISPLAY_TEXT_LEN - 2 )
              {
                 char_counter++;
              }
              index --;
           }

           overwriting = FALSE;
        }
        else if (next == 0x0D)
        {

           /***************************************/
           /* This is a carriage return character */
           /***************************************/

           loop_index =  LCD_COLUMNS - char_counter % LCD_COLUMNS;

           overwriting = TRUE;

           loop_index = (char_counter - 1) - loop_index;

        }
        else
        {
           if (overwriting == TRUE)
           {
              message_string[index] = character;
              loop_index++;

              if ((loop_index % LCD_COLUMNS) == 0)
              {
                 overwriting = FALSE;
              }
           }
           else
           {
              message_string[char_counter] = character;
              if( char_counter < MAX_DISPLAY_TEXT_LEN - 2 )
              {
                 char_counter++;
              }
           }
        }
     }

     no_bit_mask >>= 1;
  }
}

void SysUtil::cm_util_def_alphabet_to_ascii(

    const unsigned char    *default_alphabet_string,

    unsigned char    num_chars,

    unsigned char    *ascii_string
)
{

  unsigned char temp_buffer[255];
  unsigned char n = 0;

  cm_util_unpack(default_alphabet_string, num_chars, temp_buffer);

  for( n = 0; n < num_chars; n++ )
  {
     ascii_string[n] = def_alpha_to_ascii_table[temp_buffer[n]];
  }
  ascii_string[num_chars] = '\0';
}


void SysUtil::cm_util_ascii_to_def_alphabet(

    unsigned char          *default_alphabet_string,

    unsigned char          num_chars,

    const unsigned char    *ascii_string
)
{
  unsigned char temp_buffer[255];
  unsigned char n = 0;


  for( n = 0; n < num_chars; n++ )
  {
     temp_buffer[n] = ascii_to_def_alpha_table[ascii_string[n]];
  }

  cm_util_pack(default_alphabet_string, num_chars, temp_buffer); /*lint !e772 */
   
}


void SysUtil::sys_plmn_undefine_plmn_id
(
  sys_plmn_id_s_type*  plmn_ptr
)
{
  plmn_ptr->identity[0] = 0xFF;
  plmn_ptr->identity[1] = 0xFF;
  plmn_ptr->identity[2] = 0xFF;
} /* sys_plmn_undefine_plmn_id */


void SysUtil::sys_plmn_set_mcc_mnc
(
  boolean               mnc_includes_pcs_digit,
  unsigned int          mcc,
  unsigned int          mnc,
  sys_plmn_id_s_type*   plmn_ptr
)

{
  unsigned int          mcc_digit_1;
  unsigned int          mcc_digit_2;
  unsigned int          mcc_digit_3;

  unsigned int          mnc_digit_1;
  unsigned int          mnc_digit_2;
  unsigned int          mnc_digit_3;

  if ( (mcc > 999) ||
       (mnc_includes_pcs_digit && mnc > 999) ||
       (!mnc_includes_pcs_digit && mnc > 99) )
  {
    sys_plmn_undefine_plmn_id (plmn_ptr);
    return;
  }

  plmn_ptr->identity[0] = 0x00;
  plmn_ptr->identity[1] = 0x00;
  plmn_ptr->identity[2] = 0x00;

  mcc_digit_1 = mcc/100;
  mcc_digit_2 = (mcc - 100 * mcc_digit_1) / 10;
  mcc_digit_3 = mcc - 100 * mcc_digit_1 - 10 * mcc_digit_2; /*lint !e834 */

  if (mnc_includes_pcs_digit)
  {
    mnc_digit_1 = mnc/100;
    mnc_digit_2 = (mnc - 100 * mnc_digit_1) / 10;
    mnc_digit_3 = mnc - 100 * mnc_digit_1 - 10 * mnc_digit_2; /*lint !e834 */
  }
  else
  {
    mnc_digit_1 = mnc/10;
    mnc_digit_2 = mnc - 10 * mnc_digit_1;
    mnc_digit_3 = 0xF;
  }

  plmn_ptr->identity[0] = (unsigned char)((mcc_digit_2 << 4) + mcc_digit_1);
  plmn_ptr->identity[1] = (unsigned char)((mnc_digit_3 << 4) + mcc_digit_3);
  plmn_ptr->identity[2] = (unsigned char)((mnc_digit_2 << 4) + mnc_digit_1);

  return;
} /* sys_plmn_set_mcc_mnc */

unsigned int SysUtil::div4x2
(
  unsigned int dividend,       /* Dividend, note unsigned int     */
  unsigned short  divisor,         /* Divisor                  */
  unsigned short  *rem_ptr    /* Pointer to the remainder */
)
{
  *rem_ptr = (unsigned short) (dividend % divisor);

  return (dividend / divisor);

} /* END div4x2 */

void SysUtil::time_jul_from_secs
(
  /* Number of seconds since base date */
  unsigned int                          secs,

  /* OUT: Pointer to Julian date record */
  time_julian_type                *julian
)
{
  /* Loop index */
  unsigned int /* fast */         i;

  /* Days since beginning of year or quad-year */
  unsigned short                          days;

  /* Quad years since base date */
  unsigned int /* fast */         quad_years;

  /* Leap-year or non-leap year month table */
  const unsigned short                    *month_table;

  /* - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

  /* Add number of seconds from Jan 1 to Jan 6 from input seconds
     in order to have number of seconds since Jan 1, 1980 for calculation */

  secs += TIME_JUL_OFFSET_S;


  /* Divide elapsed seconds by 60: remainder is seconds of Julian date;
     quotient is number of elapsed minutes. */

  secs = div4x2 ( secs, 60, &julian->second );


  /* Divide elapsed minutes by 60: remainder is minutes of Julian date;
     quotient is elapsed hours. */

  secs = div4x2 ( secs, 60, &julian->minute );


  /* Divide elapsed hours by 24: remainder is hours of Julian date;
     quotient is elapsed days. */

  secs = div4x2 ( secs, 24, &julian->hour );


  /* Now things get messier. We have number of elapsed days. The 1st thing
     we do is compute how many leap year sets have gone by. We multiply
     this value by 4 (since there are 4 years in a leap year set) and add
     in the base year. This gives us a partial year value. */

  quad_years = div4x2( secs, TIME_JUL_QUAD_YEAR, &days );

  julian->year = TIME_JUL_BASE_YEAR + (4 * quad_years);


  /* Now we use the year_tab to figure out which year of the leap year
     set we are in. */

  for ( i = 0; days >= year_tab[ i + 1 ]; i++ )
  {
    /* No-op. Table seach. */
  }

  /* Subtract out days prior to current year. */
  days -= year_tab[ i ];
  
  /* Use search index to arrive at current year. */
  julian->year += i;  


  /* Take the day-of-week offset for the number of quad-years, add in
     the day-of-week offset for the year in a quad-year, add in the number
     of days into this year. */

  julian->day_of_week =
        (day_offset[3] * quad_years + day_offset[i] + days) % 7;


  /* Now we know year, hour, minute and second. We also know how many days
     we are into the current year. From this, we can compute day & month. */


  /* Use leap_month_tab in leap years, and norm_month_tab in other years */

  month_table = (i == 0) ? leap_month_tab : norm_month_tab;


  /* Search month-table to compute month */

  for ( i = 0; days >= month_table[ i + 1 ]; i++ )
  {
    /* No-op. Table seach. */
  }


  /* Compute & store day of month. */
  julian->day = days - month_table[ i ] + 1;  

  /* Store month. */
  julian->month = i + 1;


} /* time_jul_from_secs */



/*=============================================================================

FUNCTION TIME_JUL_TO_SECS

DESCRIPTION
  This procedure converts a specified Julian date and time to an  
  equivalent number of elapsed seconds since the base date.    

DEPENDENCIES
  None

RETURN VALUE
  Number of elapsed seconds since base date.       

SIDE EFFECTS
  None

=============================================================================*/

unsigned int SysUtil::time_jul_to_secs
(
  /* Pointer to Julian date record */
  const time_julian_type          *julian
)
{
  /* Time in various units (days, hours, minutes, and finally seconds) */
  unsigned int                          time;

  /* - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

  /* First, compute number of days contained in the last whole leap
     year set. */

  time = ( (julian->year - TIME_JUL_BASE_YEAR) / 4L ) * TIME_JUL_QUAD_YEAR;


  /* Now, add in days since last leap year to start of this month. */

  if ( (julian->year & 0x3) == 0 )
  {
    /* If this is a leap year, add in only days since the beginning of the
       year to start of this month. */

    time += leap_month_tab[ julian->month - 1 ];
  }
  else
  {
    /* If this is not a leap year, add in days since last leap year plus
       days since start of this year to start of this month. */

    time += year_tab[ julian->year & 0x3 ];

    time += norm_month_tab[ julian->month - 1 ];
  }

  /* Add in days in current month. */
  time += julian->day - 1;

  /* Add in elapsed hours, minutes, and seconds  */
  time = time * 24  +  julian->hour;
  time = time * 60  +  julian->minute;
  time = time * 60  +  julian->second;


  /* Subtract number of seconds from base (GPS) date of 6 Jan 1980 to
     calculation base date of 1 Jan 1980 */

  time -= TIME_JUL_OFFSET_S;


  /* Return elapsed seconds. */
  return time;

} /* time_jul_to_secs */



unsigned int SysUtil::StrToHex(char* buf)
{
	int i= strlen(buf)-1;
	int n=0;
	long l=0;
	char temp[10];
	long minus = 1;
	for(int k=i;k>=0;k--)
	{
		temp[0] = buf[k];
		temp[1] = NULL;
		l=strtol(temp, NULL, 16);
		n = n+l*ttt(i-k);

		if(buf[k]=='-')
			minus = -1;
	}
	return n*minus;
}

unsigned int SysUtil::ttt(int n)
{
	if(n<=0)
		return 1;
	return ttt(n-1)*16;
}

