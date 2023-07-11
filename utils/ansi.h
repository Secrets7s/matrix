#ifndef __ANSI_H
#define __ANSI_H

/* whether it is printable character */
#define ISCHAR(ch) (ch >= 0x20 && ch < 0x7f)
/* whether it is number character */
#define ISNUMBER(ch) (ch > 0x2f && ch < 0x3a)
/* whether it is uppercase alphabet */
#define ISUPCASE(ch) (ch > 0x40 && ch < 0x5b)
/* whether it is lowercase alphabet */
#define ISLOWCASE(ch) (ch > 0x60 && ch < 0x7b)
/* whether it is alphabet */
#define ISALPHA(ch) ((ch > 0x40 && ch < 0x5b) || (ch > 0x60 && ch < 0x7b))
/* is ctrl code */
#define ISCTRL0(ch) (ch >= 0x00 && ch < 0x80)

/* ANSI control0 code (CO table) table, same as ASCII */
/*      abbr.              oct  dec  hex     escap   desc */
#define NUT     '\x00'  /* 00   0    0x00    \0      null */
#define SOH     '\x01'  /* 00   0    0x01    xx      start of headline */
#define STX     '\x02'  /* 00   0    0x02    xx      start of text */
#define ETX     '\x03'  /* 00   0    0x03    xx      end of text */
#define EOT     '\x04'  /* 00   0    0x04    xx      end of transmission */
#define ENQ     '\x05'  /* 00   0    0x05    xx      enquiry */
#define ACK     '\x06'  /* 00   0    0x06    xx      acknowledge */
#define BEL     '\x07'  /* 00   0    0x07    xx      bell */
#define BS      '\x08'  /* 00   0    0x08    \b      backspace */
#define HT      '\x09'  /* 00   0    0x09    xx      horizontal tab */
#define LF      '\x0A'  /* 00   0    0x0A    xx      line feed, NL(new line) */
#define VT      '\x0B'  /* 00   0    0x0B    xx      vertical tab */
#define FF      '\x0C'  /* 00   0    0x0C    xx      form feed, NP(new page) */
#define CR      '\x0D'  /* 00   0    0x0D    xx      carriage return */
#define SO      '\x0E'  /* 00   0    0x0E    xx      shift out */
#define SI      '\x0F'  /* 00   0    0x0F    xx      shift in */
#define DLE     '\x10'  /* 00   0    0x10    xx      data link escape */
#define DCI     '\x11'  /* 00   0    0x11    xx      device control 1 */
#define DC2     '\x12'  /* 00   0    0x12    xx      device control 2 */
#define DC3     '\x13'  /* 00   0    0x13    xx      device control 3 */
#define DC4     '\x14'  /* 00   0    0x14    xx      device control 4 */
#define NAK     '\x15'  /* 00   0    0x15    xx      negative acknowledge */
#define SYN     '\x16'  /* 00   0    0x16    xx      synchronous idle */
#define TB      '\x17'  /* 00   0    0x17    xx      end of trans. block */
#define CAN     '\x18'  /* 00   0    0x18    xx      cancel */
#define EM      '\x19'  /* 00   0    0x19    xx      end of medium */
#define SUB     '\x1A'  /* 00   0    0x1A    xx      substitute */
#define ESC     '\x1B'  /* 00   0    0x1B    \e      escape */
#define FS      '\x1C'  /* 00   0    0x1C    xx      file separator */
#define GS      '\x1D'  /* 00   0    0x1D    xx      group separator */
#define RS      '\x1E'  /* 00   0    0x1E    xx      record separator */
#define US      '\x1F'  /* 00   0    0x1F    xx      unit separator */
#define DEL     '\x7F'  /* 00   0    0x7F    xx      delete */
// define to string (? \0, 2-bit), for CSI
#define _NUT    "\x00"
#define _SOH    "\x01"
#define _STX    "\x02"
#define _ETX    "\x03"
#define _EOT    "\x04"
#define _ENQ    "\x05"
#define _ACK    "\x06"
#define _BEL    "\x07"
#define _BS     "\x08"
#define _HT     "\x09"
#define _LF     "\x0A"
#define _VT     "\x0B"
#define _FF     "\x0C"
#define _CR     "\x0D"
#define _SO     "\x0E"
#define _SI     "\x0F"
#define _DLE    "\x10"
#define _DCI    "\x11"
#define _DC2    "\x12"
#define _DC3    "\x13"
#define _DC4    "\x14"
#define _NAK    "\x15"
#define _SYN    "\x16"
#define _TB     "\x17"
#define _CAN    "\x18"
#define _EM     "\x19"
#define _SUB    "\x1A"
#define _ESC    "\x1B"
#define _FS     "\x1C"
#define _GS     "\x1D"
#define _RS     "\x1E"
#define _US     "\x1F"
#define _DEL    "\x7F"

/* ANSI control1 code (C1 table) table, escape sequence (not an exhaustive list) */
/* escape sequence format: ESC <C1>, e.g (`\e[` is CSI) */
#define SS2         _ESC"N"         /* ESC N, (0x8EU) Single Shift Two */
#define SS3         _ESC"O"         /* ESC O, (0x8FU) Single Shift Three */
#define DCS         _ESC"P"         /* ESC P, (0x90U) Device Control String */
#define CSI         _ESC"["         /* ESC [, (0x9BU) Control Sequence Introducer */
#define ST          _ESC"\\"        /* ESC \, (0x9CU) String Terminator */
#define OSC         _ESC"]"         /* ESC ], (0x9DU) Operating System Command */
#define SOS         _ESC"X"         /* ESC X, (0x98U) Start of String */
#define PM          _ESC"^"         /* ESC ^, (0x9EU) Privacy Message */
#define APC         _ESC"_"         /* ESC _, (0x9FU) Application Program Command */

/* CSI (Control Sequence Introducer) sequences */
#define _CUU(n)     CSI#n"A"        /* Cursor Up */
#define _CUD(n)     CSI#n"B"        /* Cursor Down */
#define _CUF(n)     CSI#n"C"        /* Cursor Forward */
#define _CUB(n)     CSI#n"D"        /* Cursor Back */
#define _CNL(n)     CSI#n"E"        /* Cursor Next Line */
#define _CPL(n)     CSI#n"F"        /* Cursor Previous Line */
#define _CHA(n)     CSI#n"G"        /* Cursor Horizontal Absolute */
#define _CUP(x, y)  CSI#x";"#y"H"   /* Cursor Position */
#define _ED(n)      CSI#n"J"        /* Erase in Display, 0=erase all front, 1=erase all back, 2=rease all screen */
#define _EL(n)      CSI#n"K"        /* Erase in Line */
#define _SU(n)      CSI#n"S"        /* Scroll Up */
#define _SD(n)      CSI#n"T"        /* Scroll Down */
#define _HVP(n, m)  CSI#n";"#m"H"   /* Vertical Position */
#define _DCH(n)     CSI#n"P"        /* delete preceding charactor */
#define _SGR(n)     CSI#n"m"        /* Select Graphic Rendition */
#define AUXON       CSI"5i"         /* Port On */
#define AUXOFF      CSI"4i"         /* Port Off */
#define IME         CSI"4h"         /* insert mode enable, NOTE: custom name */
#define IMD         CSI"4l"         /* insert mode disable, NOTE: custom name */
#define DSR         CSI"6n"         /* Device Status Report (Get cursor position) */
#define SCP         CSI"s"          /* Save Current Cursor Position */
#define RCP         CSI"u"          /* Restore Saved Cursor Position */
// #define SCP         _ESC"7"          /* Save Current Cursor Position */
// #define RCP         _ESC"8"          /* Restore Saved Cursor Position */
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
#define DCH(n)      _DCH(n)
#define SGR(n)      _SGR(n)

/* SGR (Select Graphic Rendition) parameters */
// from 0 ~ 107, see the table [SGR (Select Graphic Rendition) parameters]
// online doc: https://handwiki.org/wiki/ANSI_escape_code
// local path: document/specifications/ANSI escape code.pdf

/* SGR colors */
#define Black               0
#define Red                 1
#define Green               2
#define Yellow              3
#define Blue                4
#define Magenta             5
#define Cyan                6
#define White               7
#define BrightBlack         0
#define BrightRed           1
#define BrightGreen         2
#define BrightYellow        3
#define BrightBlue          4
#define BrightMagenta       5
#define BrightCyan          6
#define BrightWhite         7

#define RGB8(n)             5;n
#define RGB24(r, g, b)      2;r;g;b

#define _fcolor4(c)         SGR(3##c)                   // 4-bit foreground color, 0 ≤ c ≤ 7
#define _fcolor4b(c)        SGR(9##c)                   // 4-bit background color, 0 ≤ c ≤ 7
#define _bcolor4(b)         SGR(4##b)                   // 4-bit foreground bright color, 0 ≤ b ≤ 7
#define _bcolor4b(b)        SGR(10##b)                  // 4-bit background bright color, 0 ≤ b ≤ 7
#define _fcolor8(n)         SGR(38;RGB8(n))             // 8-bit foreground color, 0 ≤ c ≤ 255 (when c in [231:16], the formulas is `c = 16+36*r+6*g+b (0 ≤ r, g, b ≤ 5)`)
#define _bcolor8(n)         SGR(48;RGB8(n))             // 8-bit background color, 0 ≤ c ≤ 255 (when c in [231:16], the formulas is `c = 16+36*r+6*g+b (0 ≤ r, g, b ≤ 5)`)
#define _ucolor8(n)         SGR(58;RGB8(n))             // 8-bit underline color, 0 ≤ c ≤ 255 (when c in [231:16], the formulas is `c = 16+36*r+6*g+b (0 ≤ r, g, b ≤ 5)`)
#define _fcolor24(r, g, b)  SGR(38;RGB24(r, g, b))      // 24-bit foreground color, 0 ≤ r|g|b ≤ 255
#define _bcolor24(r, g, b)  SGR(48;RGB24(r, g, b))      // 24-bit background color, 0 ≤ r|g|b ≤ 255
#define _ucolor24(r, g, b)  SGR(58;RGB24(r, g, b))      // 24-bit underline color, 0 ≤ r|g|b ≤ 255
// solve the problem of macro not expanding
#define fcolor4(c)          _fcolor4(c)
#define fcolor4b(c)         _fcolor4b(c)
#define bcolor4(b)          _bcolor4(b)
#define bcolor4b(b)         _bcolor4b(b)
#define fcolor8(n)          _fcolor8(n)
#define bcolor8(n)          _bcolor8(n)
#define ucolor8(n)          _ucolor8(n)
#define fcolor24(r, g, b)   _fcolor24(r, g, b)
#define bcolor24(r, g, b)   _bcolor24(r, g, b)
#define ucolor24(r, g, b)   _ucolor24(r, g, b)

#endif
