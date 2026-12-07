/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison interface for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2021 Free Software Foundation,
   Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

#ifndef YY_YY_PASM_TAB_H_INCLUDED
# define YY_YY_PASM_TAB_H_INCLUDED
/* Debug traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif
#if YYDEBUG
extern int yydebug;
#endif

/* Token kinds.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
  enum yytokentype
  {
    YYEMPTY = -2,
    YYEOF = 0,                     /* "end of file"  */
    YYerror = 256,                 /* error  */
    YYUNDEF = 257,                 /* "invalid token"  */
    NUM = 258,                     /* NUM  */
    IDENT = 259,                   /* IDENT  */
    SECTION = 260,                 /* SECTION  */
    ORIGIN = 261,                  /* ORIGIN  */
    DW = 262,                      /* DW  */
    DB = 263,                      /* DB  */
    ZP = 264,                      /* ZP  */
    REG_A = 265,                   /* REG_A  */
    REG_P = 266,                   /* REG_P  */
    REG_Y = 267,                   /* REG_Y  */
    REG_S = 268,                   /* REG_S  */
    REG_X = 269,                   /* REG_X  */
    CFLAG = 270,                   /* CFLAG  */
    DFLAG = 271,                   /* DFLAG  */
    IFLAG = 272,                   /* IFLAG  */
    NFLAG = 273,                   /* NFLAG  */
    VFLAG = 274,                   /* VFLAG  */
    ZFLAG = 275,                   /* ZFLAG  */
    UMINUS = 276,                  /* UMINUS  */
    LF = 277,                      /* LF  */
    OTHER = 278,                   /* OTHER  */
    MOV = 279,                     /* MOV  */
    JMP = 280,                     /* JMP  */
    NOP = 281,                     /* NOP  */
    BRK = 282,                     /* BRK  */
    CMP = 283,                     /* CMP  */
    ADDC = 284,                    /* ADDC  */
    AND = 285,                     /* AND  */
    ASL = 286,                     /* ASL  */
    LSR = 287,                     /* LSR  */
    BR = 288,                      /* BR  */
    CALL = 289,                    /* CALL  */
    DEC = 290,                     /* DEC  */
    INC = 291,                     /* INC  */
    OR = 292,                      /* OR  */
    PULL = 293,                    /* PULL  */
    PUSH = 294,                    /* PUSH  */
    RET = 295,                     /* RET  */
    RETI = 296,                    /* RETI  */
    ROL = 297,                     /* ROL  */
    ROR = 298,                     /* ROR  */
    SET = 299,                     /* SET  */
    CLR = 300,                     /* CLR  */
    STOP = 301,                    /* STOP  */
    SUBC = 302,                    /* SUBC  */
    TRB = 303,                     /* TRB  */
    TSB = 304,                     /* TSB  */
    BIT = 305,                     /* BIT  */
    XOR = 306,                     /* XOR  */
    WAIT = 307                     /* WAIT  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 18 "pasm.y"

  int numval;
  char * identval;
  lines_node_t *linesnode;
  line_node_t *linenode;
  opcode_t opcode_value;
  expr_node_t * expr;
  argument_node_t arg_value;
  data_t * data_value;

#line 127 "pasm.tab.h"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif

/* Location type.  */
#if ! defined YYLTYPE && ! defined YYLTYPE_IS_DECLARED
typedef struct YYLTYPE YYLTYPE;
struct YYLTYPE
{
  int first_line;
  int first_column;
  int last_line;
  int last_column;
};
# define YYLTYPE_IS_DECLARED 1
# define YYLTYPE_IS_TRIVIAL 1
#endif


extern YYSTYPE yylval;
extern YYLTYPE yylloc;

int yyparse (void);


#endif /* !YY_YY_PASM_TAB_H_INCLUDED  */
