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
#define CUU(n)      CSI#n"A"        /* Cursor Up */
#define CUD(n)      CSI#n"B"        /* Cursor Down */
#define CUF(n)      CSI#n"C"        /* Cursor Forward */
#define CUB(n)      CSI#n"D"        /* Cursor Back */
#define CNL(n)      CSI#n"E"        /* Cursor Next Line */
#define CPL(n)      CSI#n"F"        /* Cursor Previous Line */
#define CHA(n)      CSI#n"G"        /* Cursor Horizontal Absolute */
#define CUP(x, y)   CSI#x";"#y"H"   /* Cursor Position */
#define ED(n)       CSI#n"J"        /* Erase in Display */
#define EL(n)       CSI#n"K"        /* Erase in Line */
#define SU(n)       CSI#n"S"        /* Scroll Up */
#define SD(n)       CSI#n"T"        /* Scroll Down */
#define HVP(n, m)   CSI#n";"#m"H"   /* Vertical Position */
#define SGR(n)      CSI#n"m"        /* Select Graphic Rendition */
#define AUX         CSI"5i"         /* Port On */
#define AUX         CSI"4i"         /* Port Off */
#define DSR         CSI"6n"         /* Device Status Report */
#define SCP         CSI"s"          /* Save Current Cursor Position */
#define RCP         CSI"u"          /* Restore Saved Cursor Position */
                                    /* CSI ? 25 h	    DECTCEM */
                                    /* CSI ? 25 l	    DECTCEM */
                                    /* CSI ? 1004 h    Enable reporting focus. */
                                    /* CSI ? 1004 l    Disable reporting focus. */
                                    /* CSI ? 1049 h    Enable alternative screen buffer, from xterm */
                                    /* CSI ? 1049 l    Disable alternative screen buffer, from xterm */
                                    /* CSI ? 2004 h    Turn on bracketed paste mode. */
                                    /* CSI ? 2004 l    Turn off bracketed paste mode. */

/* others */
// #define _RGB8(n)        "5;"#n          /* 8-bit color param maker, full 8-bit color, see comparison table, color = 16 + 36 * r + 6 * g + b */
// #define RGB8(n)         _RGB8(n)
// #define _RGB24(r, g, b) "2;"#r";"#g";"#b    // 需要将 "" 都去掉
// #define RGB24(r, g, b)  _RGB24(r, g, b)

#endif
