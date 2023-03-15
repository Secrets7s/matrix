#ifndef __ANSI_H
#define __ANSI_H
#include "matrix.h"

/* ANSI control0 code (CO table) table, same as ASCII */
/*      abbr.              oct  dec  hex     escap   desc */
#define NUT     "\x00"  /* 00   0    0x00    \0      null */
#define SOH     "\x01"  /* 00   0    0x01    xx      start of headline */
#define STX     "\x02"  /* 00   0    0x02    xx      start of text */
#define ETX     "\x03"  /* 00   0    0x03    xx      end of text */
#define EOT     "\x04"  /* 00   0    0x04    xx      end of transmission */
#define ENQ     "\x05"  /* 00   0    0x05    xx      enquiry */
#define ACK     "\x06"  /* 00   0    0x06    xx      acknowledge */
#define BEL     "\x07"  /* 00   0    0x07    xx      bell */
#define BS      "\x08"  /* 00   0    0x08    \b      backspace */
#define HT      "\x09"  /* 00   0    0x09    xx      horizontal tab */
#define LF      "\x0A"  /* 00   0    0x0A    xx      line feed, NL(new line) */
#define VT      "\x0B"  /* 00   0    0x0B    xx      vertical tab */
#define FF      "\x0C"  /* 00   0    0x0C    xx      form feed, NP(new page) */
#define CR      "\x0D"  /* 00   0    0x0D    xx      carriage return */
#define SO      "\x0E"  /* 00   0    0x0E    xx      shift out */
#define SI      "\x0F"  /* 00   0    0x0F    xx      shift in */
#define DLE     "\x10"  /* 00   0    0x10    xx      data link escape */
#define DCI     "\x11"  /* 00   0    0x11    xx      device control 1 */
#define DC2     "\x12"  /* 00   0    0x12    xx      device control 2 */
#define DC3     "\x13"  /* 00   0    0x13    xx      device control 3 */
#define DC4     "\x14"  /* 00   0    0x14    xx      device control 4 */
#define NAK     "\x15"  /* 00   0    0x15    xx      negative acknowledge */
#define SYN     "\x16"  /* 00   0    0x16    xx      synchronous idle */
#define TB      "\x17"  /* 00   0    0x17    xx      end of trans. block */
#define CAN     "\x18"  /* 00   0    0x18    xx      cancel */
#define EM      "\x19"  /* 00   0    0x19    xx      end of medium */
#define SUB     "\x1A"  /* 00   0    0x1A    xx      substitute */
#define ESC     "\x1B"  /* 00   0    0x1B    \e      escape */
#define FS      "\x1C"  /* 00   0    0x1C    xx      file separator */
#define GS      "\x1D"  /* 00   0    0x1D    xx      group separator */
#define RS      "\x1E"  /* 00   0    0x1E    xx      record separator */
#define US      "\x1F"  /* 00   0    0x1F    xx      unit separator */
#define DEL     "\x7F"  /* 00   0    0x7F    xx      delete */

/* ANSI control1 code (C1 table) table, escape sequence (not an exhaustive list) */
/* escape sequence format: ESC <C1>, e.g (`\e[` is CSI) */
#define SS2     ESC"N"  /* ESC N, (0x8EU) Single Shift Two */
#define SS3     ESC"O"  /* ESC O, (0x8FU) Single Shift Three */
#define DCS     ESC"P"  /* ESC P, (0x90U) Device Control String */
#define CSI     ESC"["  /* ESC [, (0x9BU) Control Sequence Introducer */
#define ST      ESC"\\" /* ESC \, (0x9CU) String Terminator */
#define OSC     ESC"]"  /* ESC ], (0x9DU) Operating System Command */
#define SOS     ESC"X"  /* ESC X, (0x98U) Start of String */
#define PM      ESC"^"  /* ESC ^, (0x9EU) Privacy Message */
#define APC     ESC"_"  /* ESC _, (0x9FU) Application Program Command */

/* CSI (Control Sequence Introducer) sequences */
#define _CUU(n)     CSI#n"A"        /* Cursor Up */
#define _CUD(n)     CSI#n"B"        /* Cursor Down */
#define _CUF(n)     CSI#n"C"        /* Cursor Forward */
#define _CUB(n)     CSI#n"D"        /* Cursor Back */
#define _CNL(n)     CSI#n"E"        /* Cursor Next Line */
#define _CPL(n)     CSI#n"F"        /* Cursor Previous Line */
#define _CHA(n)     CSI#n"G"        /* Cursor Horizontal Absolute */
#define _CUP(x, y)  CSI#x";"#y"H"   /* Cursor Position */
#define _ED(n)      CSI#n"J"        /* Erase in Display */
#define _EL(n)      CSI#n"K"        /* Erase in Line */
#define _SU(n)      CSI#n"S"        /* Scroll Up */
#define _SD(n)      CSI#n"T"        /* Scroll Down */
#define _HVP(n, m)  CSI#n";"#m"H"   /* Vertical Position */
#define _SGR(n)     CSI#n"m"        /* Select Graphic Rendition */
#define AUXON       CSI"5i"         /* Port On */
#define AUXOFF      CSI"4i"         /* Port Off */
#define DSR         CSI"6n"         /* Device Status Report */
#define SCP         CSI"s"          /* Save Current Cursor Position */
#define RCP         CSI"u"          /* Restore Saved Cursor Position */
                                    /* ...... */
// solve the problem of macro not expanding
#define CUU(n)      _CUU(n)
#define CUD(n)      _CUD(n)
#define CUF(n)      _CUF(n)
#define CUB(n)      _CUB(n)
#define CNL(n)      _CNL(n)
#define CPL(n)      _CPL(n)
#define CHA(n)      _CHA(n)
#define CUP(x, y)   _CUP(x, y)
#define ED(n)       _ED(n)
#define EL(n)       _EL(n)
#define SU(n)       _SU(n)
#define SD(n)       _SD(n)
#define HVP(n, m)   _HVP(n, m)
#define SGR(n)      _SGR(n)

/* SGR (Select Graphic Rendition) parameters */
// from 0 ~ 107, see the table [SGR (Select Graphic Rendition) parameters]
// online doc: https://handwiki.org/wiki/ANSI_escape_code
// local path: document/specifications/ANSI escape code.pdf

/* Colors */
// samples:
// printf(SGR(38;RGB8(5)) "matrix\n");  // set foreground color
// printf(SGR(48;RGB24(55, 44, 224)) "matrix\n");   // set background color
// printf(SGR(58;RGB24(55, 44, 224)) "matrix\n");   // set underline color
#define RGB8(n)         5;n
#define RGB24(r, g, b)  2;r;g;b

#endif
