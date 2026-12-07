#ifndef COMDEF_H
#define COMDEF_H
/*===========================================================================

                   S T A N D A R D    D E C L A R A T I O N S

DESCRIPTION
  This header file contains general types and macros that are of use
  to all modules.

Copyright (c) 1990,1992 by QUALCOMM, Incorporated.  All Rights Reserved.
===========================================================================*/


/*===========================================================================

                      EDIT HISTORY FOR FILE

  This section contains comments describing changes made to this file.
  Notice that changes are listed in reverse chronological order.

  $Header:   M:/SSDM/VCS/COMDEF.H_V   1.4   12 Feb 1993 14:04:42   DNGUYEN  $
   
when       who     what, where, why
--------   ---     ----------------------------------------------------------
01/28/93   tw[     Added ARRSIZE macro to return number of array elements.
07/17/92   jah     Changed int1 from 'char' to 'signed char'
06/10/92   jah     Added WORD_LO/HI, INC_SAT
05/19/92   jah     Added header comments for macros & made them lint-friendly
05/04/92   jah     Added define for ROM
03/02/92   jah     Added in/outp prototypes, INT* Macro comments w/lint
02/20/92   arh     Added LOCAL macro and ifdef/endif around file

===========================================================================*/


/*===========================================================================

                        DATA DECLARATIONS

===========================================================================*/

/*---------------------------------------------------------------------------
                        STANDARD CONSTANTS
---------------------------------------------------------------------------*/

#define  ON   1     /* On value. */
#define  OFF  0     /* Off value. */

/*---------------------------------------------------------------------------
                         STANDARD TYPES
---------------------------------------------------------------------------*/

typedef  BYTE           byte;        /* Unsigned 8  bit value type. */
typedef  WORD           word;        /* Unsigned 16 bit value type. */
typedef  DWORD          dword;       /* Unsigned 32 bit value type. */
typedef  unsigned char      boolean;     /* Boolean value type. */

typedef  unsigned long int  uint32;      /* Unsigned 32 bit value */
typedef  unsigned short     uint16;      /* Unsigned 16 bit value */
typedef  unsigned char      uint8;       /* Unsigned 8  bit value */

typedef  signed long int    int32;       /* Signed 32 bit value */
typedef  signed short       int16;       /* Signed 16 bit value */
typedef  signed char        int8;        /* Signed 8  bit value */

/* This group are the deprecated types.  Their use should be
** discontinued and new code should use the types above
*/
typedef  unsigned char     byte;         /* Unsigned 8  bit value type. */
typedef  unsigned short    word;         /* Unsinged 16 bit value type. */
typedef  unsigned long     dword;        /* Unsigned 32 bit value type. */

typedef  unsigned char     uint1;        /* Unsigned 8  bit value type. */
typedef  unsigned short    uint2;        /* Unsigned 16 bit value type. */
typedef  unsigned long     uint4;        /* Unsigned 32 bit value type. */

typedef  signed char       int1;         /* Signed 8  bit value type. */
typedef  signed short      int2;         /* Signed 16 bit value type. */
typedef  long int          int4;         /* Signed 32 bit value type. */

typedef  signed long       sint31;       /* Signed 32 bit value */
typedef  signed short      sint15;       /* Signed 16 bit value */
typedef  signed char       sint7;        /* Signed 8  bit value */
 

typedef  byte           boolean;     /* Boolean value type. */
typedef  _int64          qword;    /* Unsigned 64 bit value type. */
typedef enum {BYTET,WORDT,DWORDT,INT1,INT2,INT4,
                BYTEP,WORDP,DWORDP,INT1P,INT2P,INT4P,
                WINDOW,NONE, STRING} field_type;

#define SIGN 0x100
#define ZERO 0x200

#define  ARR_SIZE( a )  ( sizeof( (a) ) / sizeof( (a[0]) ) )
#define  MEM_B( x )  ( *( (byte *) (x) ) )
#define  MEM_W( x )  ( *( (word *) (x) ) )
#define  MAX( x, y ) ( ((x) > (y)) ? (x) : (y) )
#define  MIN( x, y ) ( ((x) < (y)) ? (x) : (y) )
#define FPOS( type, field ) \
  /*lint -e545 */   ( (word) &(( type *) 0)-> field )   /*lint +e545 */
#define FSIZ( type, field ) sizeof( ((type *) 0)->field )
#define  FLIPW( ray ) ( (((word) (ray)[0]) * 256) + (ray)[1] )
#define  FLOPW( ray, val ) \
  (ray)[0] = ((val) / 256); \
  (ray)[1] = ((val) & 0xFF)
#define  PTR20( xptr ) ( (((dword)(xptr)/65536) * 16) + ((dword)(xptr)%65536) )

#define  B_PTR( var )  ( (byte *) (void *) &(var) )
#define  W_PTR( var )  ( (word *) (void *) &(var) )
#define  WORD_LO(xxx)  ((byte) ((word)(xxx) & 255))
#define  WORD_HI(xxx) \
  /*lint -e572 */  ((byte) ((word)(xxx) >> 8))  /*lint +e572 */
#define RND8( x )       ((((x) + 7) / 8 ) * 8 )
#define  UPCASE( c ) ( ((c) >= 'a' && (c) <= 'z') ? ((c) - 0x20) : (c) )
#define  DECCHK( c ) ((c) >= '0' && (c) <= '9')

#define  HEXCHK( c ) ( ((c) >= '0' && (c) <= '9') ||\
                       ((c) >= 'A' && (c) <= 'F') ||\
                       ((c) >= 'a' && (c) <= 'f') )
#define  INC_SAT( val )  val = ((val)+1 > (val)) ? (val)+1 : (val)


#endif  /* COMDEF_H */
#ifdef _lint    /* get lint to 'know' the parameter is accessed */

#define  INTLOCK_SAV(sav_var)   sav_var = 1
#define  INTFREE_SAV(sav_var)   sav_var = sav_var + 1

#else

#define  INTLOCK_SAV( sav_var )  _asm {_asm pushf  _asm pop sav_var _asm cli }
#define  INTFREE_SAV( sav_var )  _asm { _asm push sav_var _asm popf }
typedef unsigned __int64 uint64;
typedef __int64 int64;
//typedef unsigned long uint64[2];
//typedef signed long int64[2];
#endif