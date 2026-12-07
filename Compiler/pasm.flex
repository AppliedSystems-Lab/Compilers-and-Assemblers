
%{

#include "ast.h"
#include "pasm.tab.h"
#include <stdlib.h>
#include "utils.h"
static int linepos=1, columnpos=1;

#define SETLOCATION {yylloc.first_line = linepos; yylloc.first_column=columnpos; yylloc.last_line=linepos; columnpos += yyleng; yylloc.last_column=columnpos;}

%}

%option noyywrap
NUM [0-9]+
BIN 0[bB][01]+
HEX 0[xX][0-9a-fA-F]+
IDENT [_a-zA-Z][_a-zA-Z0-9]+

%%

a|A  {  SETLOCATION; return REG_A; }
x|X  {  SETLOCATION; return REG_X; }
y|Y  {  SETLOCATION; return REG_Y; }
p|P  {  SETLOCATION; return REG_P; }
s|S  {  SETLOCATION; return REG_S; }

cflag|CFLAG  {  SETLOCATION; return CFLAG; }
dflag|DFLAG  {  SETLOCATION; return DFLAG; }
iflag|IFLAG  {  SETLOCATION; return IFLAG; }
nflag|NFLAG  {  SETLOCATION; return NFLAG; }
vflag|VFLAG  {  SETLOCATION; return VFLAG; }
zflag|ZFLAG  {  SETLOCATION; return ZFLAG; }

mov|MOV   {SETLOCATION;  yylval.numval =0; return MOV; }
jmp|JMP   {SETLOCATION;  yylval.numval =0; return JMP; }
nop|NOP   {SETLOCATION;  yylval.numval =0; return NOP; }
brk|BRK   {SETLOCATION;  yylval.numval =0; return BRK; }
cmp|CMP   {SETLOCATION;  yylval.numval =0; return CMP; }
addc|ADDC {SETLOCATION;  yylval.numval =0; return ADDC;}
and|AND   {SETLOCATION;  yylval.numval =0; return AND;}
asl|ASL   {SETLOCATION;  yylval.numval =0; return ASL;}
lsr|LSR   {SETLOCATION;  yylval.numval =0; return LSR;}
br|BR     {SETLOCATION;  yylval.numval =0; return BR;}
call|CALL {SETLOCATION;  yylval.numval =0; return CALL;}
dec|DEC   {SETLOCATION;  yylval.numval =0; return DEC; }
inc|INC   {SETLOCATION;  yylval.numval =0; return INC;}
or|OR     {SETLOCATION;  yylval.numval =0; return OR;}
pull|PULL {SETLOCATION;  yylval.numval =0; return PULL;}
push|PUSH {SETLOCATION;  yylval.numval =0; return PUSH;}
ret|RET   {SETLOCATION;  yylval.numval =0; return RET;}
reti|RETI {SETLOCATION;  yylval.numval =0; return RETI;}
rol|ROL   {SETLOCATION;  yylval.numval =0; return ROL;}
ror|ROR   {SETLOCATION;  yylval.numval =0; return ROR;}
set|SET   {SETLOCATION;  yylval.numval =0; return SET;}
clr|CLR   {SETLOCATION;  yylval.numval =0; return CLR;}
stop|STOP {SETLOCATION;  yylval.numval =0; return STOP;}
subc|SUBC {SETLOCATION;  yylval.numval =0; return SUBC;}
trb|TRB   {SETLOCATION;  yylval.numval =0; return TRB;}
tsb|TSB   {SETLOCATION;  yylval.numval =0; return TSB;}
bit|BIT   {SETLOCATION;  yylval.numval =0; return BIT;}
xor|XOR   {SETLOCATION;  yylval.numval =0; return XOR;}
wait|WAIT {SETLOCATION;  yylval.numval =0; return WAIT;}

db|DB {SETLOCATION;  return DB;}
dw|DW {SETLOCATION;  return DW;}
zp|ZP {SETLOCATION;  return ZP;}

origin {SETLOCATION;  return ORIGIN;}
section {SETLOCATION;  return SECTION;}

"(" {SETLOCATION; return '(';}
")" {SETLOCATION; return ')';}
"," {SETLOCATION; return ',';}
"+" {SETLOCATION; return '+';}
"-" {SETLOCATION; return '-';}
"*" {SETLOCATION; return '*';}
"/" {SETLOCATION; return '/';}
"%" {SETLOCATION; return '%';}
"=" {SETLOCATION; return '=';}
"[" {SETLOCATION; return '[';}
"]" {SETLOCATION; return ']';}
":" {SETLOCATION; return ':'; }




;.*       {SETLOCATION;} //we eat up comments
[ \t\r]     {SETLOCATION;} //we eat up whitespace
{BIN} { SETLOCATION;  yylval.numval=(int)strtol(yytext+2, NULL, 2); return NUM; }
{HEX} { SETLOCATION; yylval.numval=(int)strtol(yytext+2, NULL, 16); return NUM; }
{NUM} { SETLOCATION;  yylval.numval=atoi(yytext); return NUM; }
{IDENT} { SETLOCATION; yylval.identval=strndup(yytext,yyleng); return IDENT; }
\n { SETLOCATION linepos++; columnpos=1;  yylval.numval = 0;  return LF;}
.  { SETLOCATION; return OTHER; }


%%

