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