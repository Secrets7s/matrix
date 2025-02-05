# ASCII 和 ANSI 字符对照表

## 概览

字符对照表的划分：

| Character code | Type                                            |
| :------------- | :---------------------------------------------- |
| [0 - 31]       | Control characters (C0)                         |
| [32 - 126]     | Printable characters                            |
| [127]          | Control characters                              |
| [128 - 159]    | Printable characters or Control characters (C1) |
| [160 - 255]    | Printable characters                            |

## ASCII Control0 Characters (0-31 and 127)

These characters are part of ASCII, Windows-1252 and ISO-8859-1.

控制字符是不被显示的字符，正常情况下，也没法输入，但是我们可以通过 `Ctrl + Key` 的组合键实现在终端输入对应控制字符，具体见下表中的 Key 列。Escape 列中的内容为转义字符，在程序的字符串中，常见的转义字符有 `\r \n` 等。

| Code | Dec  | Hex  | Oct  | Binary   | Key  | Escape | Name                      |
| :--: | :--- | :--- | :--- | :------- | :--- | :----- | :------------------------ |
| NUL  | 0    | 00   | 000  | 00000000 | ^@   | \0     | Null                      |
| SOH  | 1    | 01   | 001  | 00000001 | ^A   |        | Start of Heading          |
| STX  | 2    | 02   | 002  | 00000010 | ^B   |        | Start of Text             |
| ETX  | 3    | 03   | 003  | 00000011 | ^C   |        | End of Text               |
| EOT  | 4    | 04   | 004  | 00000100 | ^D   |        | End of Transmission       |
| ENQ  | 5    | 05   | 005  | 00000101 | ^E   |        | Enquiry                   |
| ACK  | 6    | 06   | 006  | 00000110 | ^F   |        | Acknowledge               |
| BEL  | 7    | 07   | 007  | 00000111 | ^G   | \a     | Bell                      |
|  BS  | 8    | 08   | 010  | 00001000 | ^H   | \b     | Backspace                 |
|  HT  | 9    | 09   | 011  | 00001001 | ^I   | \t     | Horizontal Tab            |
|  LF  | 10   | 0A   | 012  | 00001010 | ^J   | \n     | Line Feed                 |
|  VT  | 11   | 0B   | 013  | 00001011 | ^K   | \v     | Vertical Tab              |
|  FF  | 12   | 0C   | 014  | 00001100 | ^L   | \f     | Form Feed                 |
|  CR  | 13   | 0D   | 015  | 00001101 | ^M   | \r     | Carriage Return           |
|  SO  | 14   | 0E   | 016  | 00001110 | ^N   |        | Shift Out                 |
|  SI  | 15   | 0F   | 017  | 00001111 | ^O   |        | Shift In                  |
| DLE  | 16   | 10   | 020  | 00010000 | ^P   |        | Data Link Escape          |
| DC1  | 17   | 11   | 021  | 00010001 | ^Q   |        | Device Control 1 (XON)    |
| DC2  | 18   | 12   | 022  | 00010010 | ^R   |        | Device Control 2          |
| DC3  | 19   | 13   | 023  | 00010011 | ^S   |        | Device Control 3 (XOFF)   |
| DC4  | 20   | 14   | 024  | 00010100 | ^T   |        | Device Control 4          |
| NAK  | 21   | 15   | 025  | 00010101 | ^U   |        | Negative Acknowledge      |
| SYN  | 22   | 16   | 026  | 00010110 | ^V   |        | Synchronous Idle          |
| ETB  | 23   | 17   | 027  | 00010111 | ^W   |        | End of Transmission Block |
| CAN  | 24   | 18   | 030  | 00011000 | ^X   |        | Cancel                    |
|  EM  | 25   | 19   | 031  | 00011001 | ^Y   |        | End of Medium             |
| SUB  | 26   | 1A   | 032  | 00011010 | ^Z   |        | Substitute                |
| ESC  | 27   | 1B   | 033  | 00011011 | ^[   | \e     | Escape                    |
|  FS  | 28   | 1C   | 034  | 00011100 | ^\   |        | File Separator            |
|  GS  | 29   | 1D   | 035  | 00011101 | ^]   |        | Group Separator           |
|  RS  | 30   | 1E   | 036  | 00011110 | ^^   |        | Record Separator          |
|  US  | 31   | 1F   | 037  | 00011111 | ^_   |        | Unit Separator            |
| DEL  | 127  | 7F   | 177  | 01111111 | ^?   |        | Delete                    |

### C0 控制序列

C0 控制序列是以 `ESC` 开头（转义符）字节序列，它允许实现更多的控制，部分内容与 C1 重复。在 [C1 控制字符](#控制字符) 表格中的 **等效 ESC 序列** 中有描述。

| **控制序列**        | **十六进制表示**     | **功能描述**                           | **常见用途**                                     |
| ------------------- | -------------------- | -------------------------------------- | ------------------------------------------------ |
| ESC c             | \x1B c             | 复位到初始状态（RIS）                  | 重启终端，清空屏幕，恢复默认光标位置和属性       |
| ESC [             | \x1B [             | 控制序列引导符（CSI）                  | 后续字符指定具体操作，如清屏、光标移动等         |
| ESC D             | \x1B D             | 垂直制表符（Vertical Tab）             | 将光标向下移动一行                               |
| ESC E             | \x1B E             | 换行（Next Line）                      | 将光标移动到下一行                               |
| ESC H             | \x1B H             | 水平制表符设置（Horizontal Tab Set）   | 设置制表符的位置（Tab）                          |
| ESC M             | \x1B M             | 反向换行（Reverse Index）              | 将光标向上移动一行                               |
| ESC J             | \x1B J             | 清除屏幕或清除光标所在位置到屏幕的部分 | 清屏或清除光标所在位置到屏幕底部                 |
| ESC K             | \x1B K             | 清除光标所在行的部分                   | 清除光标到行尾或整行                             |
| ESC P             | \x1B P             | 设备控制字符串（DCS）                  | 发送设备控制命令（设备相关控制，如打印机控制等） |
| ESC ]             | \x1B ]             | 操作系统命令（OSC）                    | 设置操作系统相关属性，如设置终端标题等           |
| ESC \             | \x1B \             | 字符串终止符（ST）                     | 结束一个字符串操作，例如用于某些终端的字符串命令 |
| ESC ^             | \x1B ^             | 隐私消息（PM）                         | 发送隐私消息                                    |

## ASCII Characters (32-126)

These characters are part of ASCII, Windows-1252 and ISO-8859-1.

这些字符是可以打印的（Printable Characters）。

| Code | Dec  | Hex  | Oct  | Binary   | Entity   | Name                 |
| :--: | :--- | :--- | :--- | :------- | :------- | :------------------- |
|      | 32   | 20   | 040  | 00100000 |          | Space                |
|  !   | 33   | 21   | 041  | 00100001 | &excl;   | Exclamation mark     |
|  "   | 34   | 22   | 042  | 00100010 | &quot;   | Quotation mark       |
|  #   | 35   | 23   | 043  | 00100011 | &num;    | Number sign          |
|  $   | 36   | 24   | 044  | 00100100 | &dollar; | Dollar sign          |
|  %   | 37   | 25   | 045  | 00100101 | &percnt; | Percent sign         |
|  &   | 38   | 26   | 046  | 00100110 | &amp;    | Ampersand            |
|  '   | 39   | 27   | 047  | 00100111 | &apos;   | Apostrophe           |
|  (   | 40   | 28   | 050  | 00101000 | &lpar;   | Left parenthesis     |
|  )   | 41   | 29   | 051  | 00101001 | &rpar;   | Right parenthesis    |
|  *   | 42   | 2A   | 052  | 00101010 | &ast;    | Asterisk             |
|  +   | 43   | 2B   | 053  | 00101011 | &plus;   | Plus sign            |
|  ,   | 44   | 2C   | 054  | 00101100 | &comma;  | Comma                |
|  -   | 45   | 2D   | 055  | 00101101 |          | Hyphen (minus sign)  |
|  .   | 46   | 2E   | 056  | 00101110 | &period; | Period               |
|  /   | 47   | 2F   | 057  | 00101111 | &sol;    | Slash                |
|  0   | 48   | 30   | 060  | 00110000 |          | Digit 0              |
|  1   | 49   | 31   | 061  | 00110001 |          | Digit 1              |
|  2   | 50   | 32   | 062  | 00110010 |          | Digit 2              |
|  3   | 51   | 33   | 063  | 00110011 |          | Digit 3              |
|  4   | 52   | 34   | 064  | 00110100 |          | Digit 4              |
|  5   | 53   | 35   | 065  | 00110101 |          | Digit 5              |
|  6   | 54   | 36   | 066  | 00110110 |          | Digit 6              |
|  7   | 55   | 37   | 067  | 00110111 |          | Digit 7              |
|  8   | 56   | 38   | 070  | 00111000 |          | Digit 8              |
|  9   | 57   | 39   | 071  | 00111001 |          | Digit 9              |
|  :   | 58   | 3A   | 072  | 00111010 | &colon;  | Colon                |
|  ;   | 59   | 3B   | 073  | 00111011 | &semi;   | Semicolon            |
|  <   | 60   | 3C   | 074  | 00111100 | &lt;     | Less-than            |
|  =   | 61   | 3D   | 075  | 00111101 | &equals; | Equals sign          |
|  >   | 62   | 3E   | 076  | 00111110 | &gt;     | Greater-than         |
|  ?   | 63   | 3F   | 077  | 00111111 | &quest;  | Question mark        |
|  @   | 64   | 40   | 100  | 01000000 | &commat; | At sign              |
|  A   | 65   | 41   | 101  | 01000001 |          | Uppercase letter A   |
|  B   | 66   | 42   | 102  | 01000010 |          | Uppercase letter B   |
|  C   | 67   | 43   | 103  | 01000011 |          | Uppercase letter C   |
|  D   | 68   | 44   | 104  | 01000100 |          | Uppercase letter D   |
|  E   | 69   | 45   | 105  | 01000101 |          | Uppercase letter E   |
|  F   | 70   | 46   | 106  | 01000110 |          | Uppercase letter F   |
|  G   | 71   | 47   | 107  | 01000111 |          | Uppercase letter G   |
|  H   | 72   | 48   | 110  | 01001000 |          | Uppercase letter H   |
|  I   | 73   | 49   | 111  | 01001001 |          | Uppercase letter I   |
|  J   | 74   | 4A   | 112  | 01001010 |          | Uppercase letter J   |
|  K   | 75   | 4B   | 113  | 01001011 |          | Uppercase letter K   |
|  L   | 76   | 4C   | 114  | 01001100 |          | Uppercase letter L   |
|  M   | 77   | 4D   | 115  | 01001101 |          | Uppercase letter M   |
|  N   | 78   | 4E   | 116  | 01001110 |          | Uppercase letter N   |
|  O   | 79   | 4F   | 117  | 01001111 |          | Uppercase letter O   |
|  P   | 80   | 50   | 120  | 01010000 |          | Uppercase letter P   |
|  Q   | 81   | 51   | 121  | 01010001 |          | Uppercase letter Q   |
|  R   | 82   | 52   | 122  | 01010010 |          | Uppercase letter R   |
|  S   | 83   | 53   | 123  | 01010011 |          | Uppercase letter S   |
|  T   | 84   | 54   | 124  | 01010100 |          | Uppercase letter T   |
|  U   | 85   | 55   | 125  | 01010101 |          | Uppercase letter U   |
|  V   | 86   | 56   | 126  | 01010110 |          | Uppercase letter V   |
|  W   | 87   | 57   | 127  | 01010111 |          | Uppercase letter W   |
|  X   | 88   | 58   | 130  | 01011000 |          | Uppercase letter X   |
|  Y   | 89   | 59   | 131  | 01011001 |          | Uppercase letter Y   |
|  Z   | 90   | 5A   | 132  | 01011010 |          | Uppercase letter Z   |
|  [   | 91   | 5B   | 133  | 01011011 | &lbrack; | Left square bracket  |
|  \   | 92   | 5C   | 134  | 01011100 | &bsol;   | Backslash            |
|  ]   | 93   | 5D   | 135  | 01011101 | &rsqb;   | Right square bracket |
|  ^   | 94   | 5E   | 136  | 01011110 | &Hat;    | Caret                |
|  _   | 95   | 5F   | 137  | 01011111 | &lowbar; | Underscore           |
|  `   | 96   | 60   | 140  | 01100000 | &grave;  | Grave accent         |
|  a   | 97   | 61   | 141  | 01100001 |          | Lowercase letter a   |
|  b   | 98   | 62   | 142  | 01100010 |          | Lowercase letter b   |
|  c   | 99   | 63   | 143  | 01100011 |          | Lowercase letter c   |
|  d   | 100  | 64   | 144  | 01100100 |          | Lowercase letter d   |
|  e   | 101  | 65   | 145  | 01100101 |          | Lowercase letter e   |
|  f   | 102  | 66   | 146  | 01100110 |          | Lowercase letter f   |
|  g   | 103  | 67   | 147  | 01100111 |          | Lowercase letter g   |
|  h   | 104  | 68   | 150  | 01101000 |          | Lowercase letter h   |
|  i   | 105  | 69   | 151  | 01101001 |          | Lowercase letter i   |
|  j   | 106  | 6A   | 152  | 01101010 |          | Lowercase letter j   |
|  k   | 107  | 6B   | 153  | 01101011 |          | Lowercase letter k   |
|  l   | 108  | 6C   | 154  | 01101100 |          | Lowercase letter l   |
|  m   | 109  | 6D   | 155  | 01101101 |          | Lowercase letter m   |
|  n   | 110  | 6E   | 156  | 01101110 |          | Lowercase letter n   |
|  o   | 111  | 6F   | 157  | 01101111 |          | Lowercase letter o   |
|  p   | 112  | 70   | 160  | 01110000 |          | Lowercase letter p   |
|  q   | 113  | 71   | 161  | 01110001 |          | Lowercase letter q   |
|  r   | 114  | 72   | 162  | 01110010 |          | Lowercase letter r   |
|  s   | 115  | 73   | 163  | 01110011 |          | Lowercase letter s   |
|  t   | 116  | 74   | 164  | 01110100 |          | Lowercase letter t   |
|  u   | 117  | 75   | 165  | 01110101 |          | Lowercase letter u   |
|  v   | 118  | 76   | 166  | 01110110 |          | Lowercase letter v   |
|  w   | 119  | 77   | 167  | 01110111 |          | Lowercase letter w   |
|  x   | 120  | 78   | 170  | 01111000 |          | Lowercase letter x   |
|  y   | 121  | 79   | 171  | 01111001 |          | Lowercase letter y   |
|  z   | 122  | 7A   | 172  | 01111010 |          | Lowercase letter z   |
|  {   | 123  | 7B   | 173  | 01111011 | &lbrace; | Left curly brace     |
|  \|  | 124  | 7C   | 174  | 01111100 | &vert;   | Vertical bar         |
|  }   | 125  | 7D   | 175  | 01111101 | &rcub;   | Right curly brace    |
|  ~   | 126  | 7E   | 176  | 01111110 |          | Tilde                |

## ANSI Control1 Characters (128-159)

These characters are part of Windows-1252. In ISO-8859-1 these characters are control characters.

这是 ANSI 对 ASCII 打印字符的扩展，ASCII 中的打印字符都是阿拉伯字母，而这些扩展都是西欧字母。此外它还可以作为控制字符，在文本编辑器中它们被解释为西欧字符，在终端控制中被解释为控制字符。

### 西欧字符表

| Code | Dec  | Hex  | Oct  | Binary   | Entity   | Name                                       |
| :--: | :--- | :--- | :--- | :------- | :------- | :----------------------------------------- |
|  €   | 128  | 80   | 200  | 10000000 | &euro;   | Euro sign                                  |
|      | 129  | 81   | 201  | 10000001 |          | (Not used)                                 |
|  ‚   | 130  | 82   | 202  | 10000010 | &sbquo;  | Single low-9 quotation mark                |
|  ƒ   | 131  | 83   | 203  | 10000011 | &fnof;   | Latin small letter f with hook             |
|  „   | 132  | 84   | 204  | 10000100 | &bdquo;  | Double low-9 quotation mark                |
|  …   | 133  | 85   | 205  | 10000101 | &hellip; | Horizontal ellipsis                        |
|  †   | 134  | 86   | 206  | 10000110 | &dagger; | Dagger                                     |
|  ‡   | 135  | 87   | 207  | 10000111 | &Dagger; | Double dagger                              |
|  ˆ   | 136  | 88   | 210  | 10001000 | &circ;   | Modifier letter circumflex accent          |
|  ‰   | 137  | 89   | 211  | 10001001 | &permil; | Per mille sign                             |
|  Š   | 138  | 8A   | 212  | 10001010 | &Scaron; | Latin capital letter S with caron          |
|  ‹   | 139  | 8B   | 213  | 10001011 | &lsaquo; | Single left-pointing angle quotation mark  |
|  Œ   | 140  | 8C   | 214  | 10001100 | &OElig;  | Latin capital ligature OE                  |
|      | 141  | 8D   | 215  | 10001101 |          | (Not used)                                 |
|  Ž   | 142  | 8E   | 216  | 10001110 | &Zcaron; | Latin capital letter Z with caron          |
|      | 143  | 8F   | 217  | 10001111 |          | (Not used)                                 |
|      | 144  | 90   | 220  | 10010000 |          | (Not used)                                 |
|  ‘   | 145  | 91   | 221  | 10010001 | &lsquo;  | Left single quotation mark                 |
|  ’   | 146  | 92   | 222  | 10010010 | &rsquo;  | Right single quotation mark                |
|  “   | 147  | 93   | 223  | 10010011 | &ldquo;  | Left double quotation mark                 |
|  ”   | 148  | 94   | 224  | 10010100 | &rdquo;  | Right double quotation mark                |
|  •   | 149  | 95   | 225  | 10010101 | &bull;   | Bullet                                     |
|  –   | 150  | 96   | 226  | 10010110 | &ndash;  | En dash                                    |
|  —   | 151  | 97   | 227  | 10010111 | &mdash;  | Em dash                                    |
|  ˜   | 152  | 98   | 230  | 10011000 | &tilde;  | Small tilde                                |
|  ™   | 153  | 99   | 231  | 10011001 | &trade;  | Trade mark sign                            |
|  š   | 154  | 9A   | 232  | 10011010 | &scaron; | Latin small letter s with caron            |
|  ›   | 155  | 9B   | 233  | 10011011 | &rsaquo; | Single right-pointing angle quotation mark |
|  œ   | 156  | 9C   | 234  | 10011100 | &oelig;  | Latin small ligature oe                    |
|      | 157  | 9D   | 235  | 10011101 |          | (Not used)                                 |
|  ž   | 158  | 9E   | 236  | 10011110 | &zcaron; | Latin small letter z with caron            |
|  Ÿ   | 159  | 9F   | 237  | 10011111 | &Yuml;   | Latin capital letter Y with diaeresis      |

### 控制字符

| **十六进制 (Hex)** | **缩写 (Abbreviation)** | **名称 (Name)**                         | **等效 ESC 序列**  |
| ------------------ | ----------------------- | --------------------------------------- | ------------------ |
| 0x80            | PAD                   | Padding Character                       | 无等效 ESC         |
| 0x81             | HOP                   | High Octet Preset                       | 无等效 ESC         |
| 0x82             | BPH                   | Break Permitted Here                    | 无等效 ESC         |
| 0x83             | NBH                   | No Break Here                           | 无等效 ESC         |
| 0x84             | IND                   | Index                                   | `ESC D` (`\x1B D`) |
| 0x85             | NEL                   | Next Line                               | `ESC E` (`\x1B E`) |
| 0x86             | SSA                   | Start of Selected Area                  | 无等效 ESC         |
| 0x87             | ESA                   | End of Selected Area                    | 无等效 ESC         |
| 0x88             | HTS                   | Character Tabulation Set                | `ESC H` (`\x1B H`) |
| 0x89             | HTJ                   | Character Tabulation with Justification | 无等效 ESC         |
| 0x8A             | VTS                   | Line Tabulation Set                     | `ESC J` (`\x1B J`) |
| 0x8B             | PLD                   | Partial Line Down                       | `ESC K` (`\x1B K`) |
| 0x8C             | PLU                   | Partial Line Up                         | `ESC L` (`\x1B L`) |
| 0x8D             | RI                    | Reverse Index                           | `ESC M` (`\x1B M`) |
| 0x8E             | SS2                   | Single Shift Two                        | `ESC N` (`\x1B N`) |
| 0x8F             | SS3                   | Single Shift Three                      | `ESC O` (`\x1B O`) |
| 0x90             | DCS                   | Device Control String                   | `ESC P` (`\x1B P`) |
| 0x91             | PU1                   | Private Use 1                           | 无等效 ESC         |
| 0x92             | PU2                   | Private Use 2                           | 无等效 ESC         |
| 0x93             | STS                   | Set Transmit State                      | 无等效 ESC         |
| 0x94             | CCH                   | Cancel Character                        | 无等效 ESC         |
| 0x95             | MW                    | Message Waiting                         | 无等效 ESC         |
| 0x96             | SPA                   | Start of Protected Area                 | 无等效 ESC         |
| 0x97             | EPA                   | End of Protected Area                   | 无等效 ESC         |
| 0x98             | SOS                   | Start of String                         | 无等效 ESC         |
| 0x99             | SGCI                  | Single Graphic Character Introducer     | 无等效 ESC         |
| 0x9A             | SCI                   | Single Character Introducer             | 无等效 ESC         |
| 0x9B             | CSI                   | Control Sequence Introducer             | `ESC [` (`\x1B [`) |
| 0x9C             | ST                    | String Terminator                       | `ESC \` (`\x1B \`) |
| 0x9D             | OSC                   | Operating System Command                | `ESC ]` (`\x1B ]`) |
| 0x9E             | PM                    | Privacy Message                         | `ESC ^` (`\x1B ^`) |
| 0x9F             | APC                   | Application Program Command             | `ESC _` (`\x1B _`) |

## ANSI Characters (160-255)

These characters are part of Windows-1252 and ISO-8859-1.

| Code | Dec  | Hex  | Oct  | Binary   | Entity             | Name                                       |
| :--: | :--- | :--- | :--- | :------- | :----------------- | :----------------------------------------- |
|      | 160  | A0   | 240  | 10100000 | &nbsp;             | No-break space                             |
|  ¡   | 161  | A1   | 241  | 10100001 | &iexcl;            | Inverted exclamation mark                  |
|  ¢   | 162  | A2   | 242  | 10100010 | &cent;             | Cent sign                                  |
|  £   | 163  | A3   | 243  | 10100011 | &pound;            | Pound sign                                 |
|  ¤   | 164  | A4   | 244  | 10100100 | &curren;           | Currency sign                              |
|  ¥   | 165  | A5   | 245  | 10100101 | &yen;              | Yen sign                                   |
|  ¦   | 166  | A6   | 246  | 10100110 | &brvbar;           | Broken bar                                 |
|  §   | 167  | A7   | 247  | 10100111 | &sect;             | Section sign                               |
|  ¨   | 168  | A8   | 250  | 10101000 | &DoubleDot;        | Diaeresis                                  |
|  ©   | 169  | A9   | 251  | 10101001 | &copy;             | Copyright sign                             |
|  ª   | 170  | AA   | 252  | 10101010 | &ordf;             | Feminine ordinal indicator                 |
|  «   | 171  | AB   | 253  | 10101011 | &laquo;            | Left-pointing double angle quotation mark  |
|  ¬   | 172  | AC   | 254  | 10101100 | &not;              | Not sign                                   |
|  ­   | 173  | AD   | 255  | 10101101 | &shy;              | Soft hyphen                                |
|  ®   | 174  | AE   | 256  | 10101110 | &reg;              | Registered sign                            |
|  ¯   | 175  | AF   | 257  | 10101111 | &macr;             | Macron                                     |
|  °   | 176  | B0   | 260  | 10110000 | &deg;              | Degree sign                                |
|  ±   | 177  | B1   | 261  | 10110001 | &plusmn;           | Plus-minus sign                            |
|  ²   | 178  | B2   | 262  | 10110010 | &sup2;             | Superscript two                            |
|  ³   | 179  | B3   | 263  | 10110011 | &sup3;             | Superscript three                          |
|  ´   | 180  | B4   | 264  | 10110100 | &DiacriticalAcute; | Acute accent                               |
|  µ   | 181  | B5   | 265  | 10110101 | &micro;            | Micro sign                                 |
|  ¶   | 182  | B6   | 266  | 10110110 | &para;             | Pilcrow sign                               |
|  ·   | 183  | B7   | 267  | 10110111 | &CenterDot;        | Middle dot                                 |
|  ¸   | 184  | B8   | 270  | 10111000 | &Cedilla;          | Cedilla                                    |
|  ¹   | 185  | B9   | 271  | 10111001 | &sup1;             | Superscript one                            |
|  º   | 186  | BA   | 272  | 10111010 | &ordm;             | Masculine ordinal indicator                |
|  »   | 187  | BB   | 273  | 10111011 | &raquo;            | Right-pointing double angle quotation mark |
|  ¼   | 188  | BC   | 274  | 10111100 | &frac14;           | Vulgar fraction one quarter                |
|  ½   | 189  | BD   | 275  | 10111101 | &half;             | Vulgar fraction one half                   |
|  ¾   | 190  | BE   | 276  | 10111110 | &frac34;           | Vulgar fraction three quarters             |
|  ¿   | 191  | BF   | 277  | 10111111 | &iquest;           | Inverted question mark                     |
|  À   | 192  | C0   | 300  | 11000000 | &Agrave;           | Latin capital letter A with grave          |
|  Á   | 193  | C1   | 301  | 11000001 | &Aacute;           | Latin capital letter A with acute          |
|  Â   | 194  | C2   | 302  | 11000010 | &Acirc;            | Latin capital letter A with circumflex     |
|  Ã   | 195  | C3   | 303  | 11000011 | &Atilde;           | Latin capital letter A with tilde          |
|  Ä   | 196  | C4   | 304  | 11000100 | &Auml;             | Latin capital letter A with diaeresis      |
|  Å   | 197  | C5   | 305  | 11000101 | &Aring;            | Latin capital letter A with ring above     |
|  Æ   | 198  | C6   | 306  | 11000110 | &AElig;            | Latin capital letter AE                    |
|  Ç   | 199  | C7   | 307  | 11000111 | &Ccedil;           | Latin capital letter C with cedilla        |
|  È   | 200  | C8   | 310  | 11001000 | &Egrave;           | Latin capital letter E with grave          |
|  É   | 201  | C9   | 311  | 11001001 | &Eacute;           | Latin capital letter E with acute          |
|  Ê   | 202  | CA   | 312  | 11001010 | &Ecirc;            | Latin capital letter E with circumflex     |
|  Ë   | 203  | CB   | 313  | 11001011 | &Euml;             | Latin capital letter E with diaeresis      |
|  Ì   | 204  | CC   | 314  | 11001100 | &Igrave;           | Latin capital letter I with grave          |
|  Í   | 205  | CD   | 315  | 11001101 | &Iacute;           | Latin capital letter I with acute          |
|  Î   | 206  | CE   | 316  | 11001110 | &Icirc;            | Latin capital letter I with circumflex     |
|  Ï   | 207  | CF   | 317  | 11001111 | &Iuml;             | Latin capital letter I with diaeresis      |
|  Ð   | 208  | D0   | 320  | 11010000 | &ETH;              | Latin capital letter Eth                   |
|  Ñ   | 209  | D1   | 321  | 11010001 | &Ntilde;           | Latin capital letter N with tilde          |
|  Ò   | 210  | D2   | 322  | 11010010 | &Ograve;           | Latin capital letter O with grave          |
|  Ó   | 211  | D3   | 323  | 11010011 | &Oacute;           | Latin capital letter O with acute          |
|  Ô   | 212  | D4   | 324  | 11010100 | &Ocirc;            | Latin capital letter O with circumflex     |
|  Õ   | 213  | D5   | 325  | 11010101 | &Otilde;           | Latin capital letter O with tilde          |
|  Ö   | 214  | D6   | 326  | 11010110 | &Ouml;             | Latin capital letter O with diaeresis      |
|  ×   | 215  | D7   | 327  | 11010111 | &times;            | Multiplication sign                        |
|  Ø   | 216  | D8   | 330  | 11011000 | &Oslash;           | Latin capital letter O with stroke         |
|  Ù   | 217  | D9   | 331  | 11011001 | &Ugrave;           | Latin capital letter U with grave          |
|  Ú   | 218  | DA   | 332  | 11011010 | &Uacute;           | Latin capital letter U with acute          |
|  Û   | 219  | DB   | 333  | 11011011 | &Ucirc;            | Latin capital letter U with circumflex     |
|  Ü   | 220  | DC   | 334  | 11011100 | &Uuml;             | Latin capital letter U with diaeresis      |
|  Ý   | 221  | DD   | 335  | 11011101 | &Yacute;           | Latin capital letter Y with acute          |
|  Þ   | 222  | DE   | 336  | 11011110 | &THORN;            | Latin capital letter Thorn                 |
|  ß   | 223  | DF   | 337  | 11011111 | &szlig;            | Latin small letter sharp s                 |
|  à   | 224  | E0   | 340  | 11100000 | &agrave;           | Latin small letter a with grave            |
|  á   | 225  | E1   | 341  | 11100001 | &aacute;           | Latin small letter a with acute            |
|  â   | 226  | E2   | 342  | 11100010 | &acirc;            | Latin small letter a with circumflex       |
|  ã   | 227  | E3   | 343  | 11100011 | &atilde;           | Latin small letter a with tilde            |
|  ä   | 228  | E4   | 344  | 11100100 | &auml;             | Latin small letter a with diaeresis        |
|  å   | 229  | E5   | 345  | 11100101 | &aring;            | Latin small letter a with ring above       |
|  æ   | 230  | E6   | 346  | 11100110 | &aelig;            | Latin small letter ae                      |
|  ç   | 231  | E7   | 347  | 11100111 | &ccedil;           | Latin small letter c with cedilla          |
|  è   | 232  | E8   | 350  | 11101000 | &egrave;           | Latin small letter e with grave            |
|  é   | 233  | E9   | 351  | 11101001 | &eacute;           | Latin small letter e with acute            |
|  ê   | 234  | EA   | 352  | 11101010 | &ecirc;            | Latin small letter e with circumflex       |
|  ë   | 235  | EB   | 353  | 11101011 | &euml;             | Latin small letter e with diaeresis        |
|  ì   | 236  | EC   | 354  | 11101100 | &igrave;           | Latin small letter i with grave            |
|  í   | 237  | ED   | 355  | 11101101 | &iacute;           | Latin small letter i with acute            |
|  î   | 238  | EE   | 356  | 11101110 | &icirc;            | Latin small letter i with circumflex       |
|  ï   | 239  | EF   | 357  | 11101111 | &iuml;             | Latin small letter i with diaeresis        |
|  ð   | 240  | F0   | 360  | 11110000 | &eth;              | Latin small letter eth                     |
|  ñ   | 241  | F1   | 361  | 11110001 | &ntilde;           | Latin small letter n with tilde            |
|  ò   | 242  | F2   | 362  | 11110010 | &ograve;           | Latin small letter o with grave            |
|  ó   | 243  | F3   | 363  | 11110011 | &oacute;           | Latin small letter o with acute            |
|  ô   | 244  | F4   | 364  | 11110100 | &ocirc;            | Latin small letter o with circumflex       |
|  õ   | 245  | F5   | 365  | 11110101 | &otilde;           | Latin small letter o with tilde            |
|  ö   | 246  | F6   | 366  | 11110110 | &ouml;             | Latin small letter o with diaeresis        |
|  ÷   | 247  | F7   | 367  | 11110111 | &divide;           | Division sign                              |
|  ø   | 248  | F8   | 370  | 11111000 | &oslash;           | Latin small letter o with stroke           |
|  ù   | 249  | F9   | 371  | 11111001 | &ugrave;           | Latin small letter u with grave            |
|  ú   | 250  | FA   | 372  | 11111010 | &uacute;           | Latin small letter u with acute            |
|  û   | 251  | FB   | 373  | 11111011 | &ucirc;            | Latin small letter u with circumflex       |
|  ü   | 252  | FC   | 374  | 11111100 | &uuml;             | Latin small letter u with diaeresis        |
|  ý   | 253  | FD   | 375  | 11111101 | &yacute;           | Latin small letter y with acute            |
|  þ   | 254  | FE   | 376  | 11111110 | &thorn;            | Latin small letter thorn                   |
|  ÿ   | 255  | FF   | 377  | 11111111 | &yuml;             | Latin small letter y with diaeresis        |

# ASCII 和 ANSI 扩展知识

## ANSI 简介

ANSI 编码是一种字符编码标准，全称为 American National Standards Institute（美国国家标准协会）编码。它最初是为了在计算机和终端之间传输字符而创建的，现在已被广泛用于文本编辑器、操作系统和其他应用程序中。

ANSI 编码使用单字节编码，每个字符用一个字节（8位）来表示，支持 256 种不同的字符。这些字符包括英文字母、数字、标点符号和一些特殊字符，如控制字符和扩展字符。ANSI 编码的标准 ASCII 字符集包含 128 个字符，其中包括常见的键盘字符和控制字符。

由于只有 8 位，ANSI 编码不支持多语言字符集。为了支持国际化字符集，Unicode 编码成为了主流的字符编码标准。

尽管如此，ANSI 编码仍然在一些旧的应用程序中使用，比如早期版本的 Windows 操作系统。但是，由于它的局限性，它已经被许多其他字符编码标准所取代，如 UTF-8、UTF-16 等。

## ANSI 和 ASCII 的区别

ANSI 和 ASCII 都是字符编码标准，前者是对后者的扩展，他们的区别如下：

1. 范围不同：ASCII 编码只包含 128 个字符，包括英文字母、数字、标点符号和一些控制字符。而 ANSI 编码则扩展了 ASCII 编码，包含了 256 个字符，包括 ASCII 字符集的所有字符以及一些扩展字符。
2. 编码方式不同：ASCII 编码使用 7 位二进制数表示每个字符，因此每个字符只有 128 种可能的编码方式。而 ANSI 编码使用 8 位二进制数表示每个字符，因此每个字符有 256 种可能的编码方式。
3. 支持的语言不同：ASCII 编码只适用于英语和拉丁字母的语言，因此不能表示其他语言的字符。而 ANSI 编码可以表示一些其他语言的字符，如西里尔文、希腊文、希伯来文等。
4. 兼容性不同：ASCII 编码是一种标准的字符编码，几乎所有的计算机系统和应用程序都支持。而 ANSI 编码则在不同的操作系统和应用程序之间可能存在兼容性问题。

## ANSI 比 ASCII 多了哪些内容

ANSI 是 8bit，比 ASCII 多了 1 个bit，理论容量扩展了一倍，ANSI 主要是对 ASCII 的扩展，扩展内容如下：

1. 扩展字符集：除了阿拉伯字母以外，ANSI 还扩展了西里尔文、希腊文、希伯来文等；
2. 扩展控制字符：如换行符、制表符、回车等；
3. ANSI 定义了 `ANSI` 转移字符，用于与终端进行交互；

CSI (Control Sequence Introducer) sequences 就是 ANSI 中的内容，下文会作详细解释。

## ECMA-48 和 ANSI Control Sequence 的关系

> 注意：本小节讨论的是 ECMA-48 与 ANSI Control Sequence 的关系，并非与 ANSI Code 的关系。

两者都是字符控制序列，它们是一组字符串的组合，用于表示特殊的控制含义，例如控制光标位置、控制字体颜色等。常见的 ANSI 控制序列有 `ESC [ 1f`。

ANSI 控制序列是 ECMA-48 标准的一部分，ANSI 控制序列是对 ECMA-48 的扩展，这些扩展在 ECMA-48 中被定义为私有控制序列，这些<u>私有序列用于特定的应用程序或系统，而不是通用的控制目的</u>。

ECMA-48 和 ANSI 都是字符编码和终端控制序列的标准化组织。它们都致力于为终端和计算机交互提供一致的界面，以确保不同设备和操作系统之间的兼容性。

ECMA-48（也称为ISO/IEC 6429）是一个国际标准，由欧洲计算机制造商协会（ECMA）制定并于 1976 年首次发布。该标准定义了一系列控制序列，这些序列可以在文本终端或终端仿真器中使用，以控制文本的显示、颜色、光标位置等。ECMA-48 标准具有很高的通用性，是许多其他标准的基础，如 ANSI X3.64 和 ISO 8613-6。

ANSI（美国国家标准学会）是美国的一个非营利组织，旨在促进和标准化技术和产品。ANSI X3.64 是一种终端控制序列标准，它基于 ECMA-48 标准，并添加了一些额外的控制序列和特性。ANSI X3.64 标准主要在北美使用，而在其他地区，如欧洲，ECMA-48 更为普遍。

## SGR 颜色控制

ANSI 的颜色分为前景色（字本身）和背景色（字背景），通过 SGR 可以控制。颜色范围可以分为：

- 3bit：共计 8 种颜色，也称为标准色；
- 4bit：共计 16 种颜色，前 8 种等价于 3 bit 的标准色，后 8 种则是前 8 种的高亮模式；
- 8bit：共计 256 种颜色，前 16 个等价于 4 bit 的颜色，216 个扩展颜色，24 个灰度（注：它们不能同时存在）；
- 24bit：又称为真颜色，即 R*G*B 各 8 bits；

> 以上 4 种颜色表示法并不是所有的终端都支持显示。

**SGR 颜色控制宏定义**（方便下文使用）：

```c
#define ESC     "\x1B"
#define CSI     ESC"["
#define SGR(n)  CSI#n"m"
```

**3-bit 颜色控制**

标准颜色，基本上所有的终端都支持。

```shell
# 前景色
SGR(x)，x 取值范围为：30–37
# 背景色
SGR(x)，x 取值范围为：40–47
```

**4-bit 颜色控制**

在 3-bit 的基础上扩展高亮颜色。

```shell
# 前景色
SGR(x)，x 取值范围为：30–37, 90-97
# 背景色
SGR(x)，x 取值范围为：40–47, 100-107
```

**8-bit 颜色控制**

在 4-bit 的基础上扩展颜色：

- 0-7:  standard colors (as in ESC [ 30–37 m)
- 8-15: high intensity colors (as in ESC [ 90–97 m)
- 16-231: `色值 = 16 + 36 × R + 6 × G + B` (0 ≤ R, G, B ≤ 5), 6 × 6 × 6  = 216 colors
- 232-255:  grayscale from dark to light in 24 steps

216 色中 RGB 分别取 6 种情况，合计 216 种情况，R 的取值 * 36 得到真正的 R 色值，以此类推。例如：当 RGB 都取 0 时，则颜色分量计算结果是 RGB(0, 0, 0) 黑色，色值为 16，而 16 在 8-bit 的色值对照表中就是黑色。

![image-20230315145909682](figures/ANSI_character_table/image-20230315145909682.png)

```shell
# 前景色
SGR(38;5;x)，x 取值范围为：0-255
# 背景色
SGR(48;5;x)，x 取值范围为：0-255
```

> 不要看 8-bit 颜色即可以设置灰度、亮度，还可以指定颜色，但是他们在同一时刻只能出现一种情况。

**24-bit 颜色控制**

此颜色又被称为 `真值色`，即可以表示所有的颜色，其中 RGB 三个分量各占 8bits。

```shell
# 前景色
SGR(38;2;R;G;B)，RGB 取值范围分别为：0-255
# 背景色
SGR(48;2;R;G;B)，RGB 取值范围分别为：0-255
```