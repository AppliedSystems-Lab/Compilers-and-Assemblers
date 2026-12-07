%{

#include <stdio.h>
#include "ast.h"

void yyerror (char const *s);
extern int yylex (void);

extern astroot_t astroot;
line_node_t* expression_list;

%}

%locations
%define parse.error verbose


%union{
  int numval;
  char * identval;
  lines_node_t *linesnode;
  line_node_t *linenode;
  opcode_t opcode_value;
  expr_node_t * expr;
  argument_node_t arg_value;
  data_t * data_value;
}


%token <numval> NUM
%token <identval> IDENT
%token SECTION ORIGIN DW DB ZP

%token REG_A REG_P
%token REG_Y REG_S
%token REG_X
%token CFLAG DFLAG IFLAG NFLAG VFLAG ZFLAG

%left '+' '-'
%left '*' '/' '%'
%precedence UMINUS

%token LF
%token OTHER
%token ',' ':'

/*opcode tokens*/
%token MOV JMP NOP  BRK CMP ADDC AND ASL LSR BR CALL DEC INC
%token OR PULL PUSH RET RETI ROL
%token ROR SET CLR STOP SUBC TRB TSB BIT XOR WAIT

%type <linesnode> asmfile
%type <linesnode> lines
%type <linenode> line
%type <linenode> statement
%type <opcode_value> opcode
%type <expr> expr
%type <arg_value> argument
%type <data_value> dbargs

%start asmfile

%%

asmfile : lines     { astroot = $1; }

lines : lines line  { $$ = addline($1, $2); }
      | %empty      { $$ = newlines(); }


line : LF
       { $$ = NULL; }

     | IDENT '=' expr LF
       { $$ = newline_Definition($1, $3, @$); }

     | SECTION IDENT ORIGIN expr LF
       { $$ = newline_section($2, $4, @$); }

     | IDENT ':' LF
       { $$ = newline_label($1, @$); }

     | IDENT ':' statement LF
       {
           $$ = $3;
           $$->ident = $1;
           $$->location = @$;

           if ($$->lt == LT_INSTRUCTION)
               $$->lt = LT_LABEL_PLUS_INSTRUCTION;

           else if ($$->lt == LT_DATA)
               $$->lt = LT_LABEL_PLUS_DATA;
       }

     | statement LF
       { $$ = $1; }
     ;



statement : opcode argument ',' argument
            {
                $$ = newline_instruction($1, $2, $4, @$);
            }

          | opcode argument
            {
                $$ = newline_instruction(
                    $1, $2, empty_argument, @$);
            }

          | opcode
            {
                $$ = newline_instruction(
                    $1, empty_argument, empty_argument, @$);
            }

          | DB dbargs
 	    { $$ = newline_data($2, true, @$); }

	  | DW dbargs
  	    { $$ = newline_data($2, false, @$); }
          ;


dbargs : expr
         { $$ = newdata($1); }

       | dbargs ',' expr
         { $$ = dataappend($1, $3); }
       ;
      


argument : REG_A { $$ = (argument_node_t){AT_REG_A, NULL}; }
         | REG_X { $$ = (argument_node_t){AT_REG_X, NULL}; }
         | REG_Y { $$ = (argument_node_t){AT_REG_Y, NULL}; }
         | REG_P { $$ = (argument_node_t){AT_REG_P, NULL}; }
         | REG_S { $$ = (argument_node_t){AT_REG_S, NULL}; }

         /* Immediate and absolute addressing */
         | expr
           { $$ = (argument_node_t){AT_IMMEDIATE, $1}; }

         | '[' expr ']'
           { $$ = (argument_node_t){AT_ABSOLUTE, $2}; }

         | '[' expr '+' REG_X ']'
           { $$ = (argument_node_t){AT_ABSOLUTE_X, $2}; }

         | '[' expr '+' REG_Y ']'
           { $$ = (argument_node_t){AT_ABSOLUTE_Y, $2}; }

         | '[' REG_X ']'
           {
               $$ = (argument_node_t){
                   AT_ABSOLUTE_X,
                   create_expr_node(ET_NUM, NULL, 0, NULL, NULL)
               };
           }

         | '[' REG_Y ']'
           {
               $$ = (argument_node_t){
                   AT_ABSOLUTE_Y,
                   create_expr_node(ET_NUM, NULL, 0, NULL, NULL)
               };
           }

         /* Processor flags */
         | CFLAG { $$ = (argument_node_t){AT_CFLAG, NULL}; }
         | DFLAG { $$ = (argument_node_t){AT_DFLAG, NULL}; }
         | IFLAG { $$ = (argument_node_t){AT_IFLAG, NULL}; }
         | NFLAG { $$ = (argument_node_t){AT_NFLAG, NULL}; }
         | VFLAG { $$ = (argument_node_t){AT_VFLAG, NULL}; }
         | ZFLAG { $$ = (argument_node_t){AT_ZFLAG, NULL}; }

         /* Conditional branches */
         | CFLAG '=' NUM
           {
               $$ = (argument_node_t){
                   AT_CFLAG,
                   create_expr_node(ET_NUM, NULL, $3, NULL, NULL)
               };
           }

         | NFLAG '=' NUM
           {
               $$ = (argument_node_t){
                   AT_NFLAG,
                   create_expr_node(ET_NUM, NULL, $3, NULL, NULL)
               };
           }

         | VFLAG '=' NUM
           {
               $$ = (argument_node_t){
                   AT_VFLAG,
                   create_expr_node(ET_NUM, NULL, $3, NULL, NULL)
               };
           }

         | ZFLAG '=' NUM
           {
               $$ = (argument_node_t){
                   AT_ZFLAG,
                   create_expr_node(ET_NUM, NULL, $3, NULL, NULL)
               };
           }

         /* Zero-page addressing */
         | ZP '[' expr ']'
           { $$ = (argument_node_t){AT_ZEROPAGE, $3}; }

         | ZP '[' expr '+' REG_X ']'
           { $$ = (argument_node_t){AT_ZEROPAGE_X, $3}; }

         | ZP '[' expr '+' REG_Y ']'
           { $$ = (argument_node_t){AT_ZEROPAGE_Y, $3}; }

         /* Indirect addressing */
         | '[' ZP '[' expr ']' ']'
           { $$ = (argument_node_t){AT_INDIRECT_ZP, $4}; }

         | '[' ZP '[' expr '+' REG_X ']' ']'
           { $$ = (argument_node_t){AT_INDIRECT_ZP_X, $4}; }

         | '[' ZP '[' expr ']' '+' REG_Y ']'
           { $$ = (argument_node_t){AT_INDIRECT_Y_ZP, $4}; }

                  /* Zero-page bit operations */
         | ZP '[' expr ']' '[' expr ']'
           {
               $$ = (argument_node_t){
                   AT_BIT_EXPR,
                   $3,
                   $6,
                   NULL
               };
           }

         | ZP '[' expr ']' '[' expr ']' '=' NUM
           {
               $$ = (argument_node_t){
                   AT_BIT_EXPR,
                   $3,
                   $6,
                   create_expr_node(
                       ET_NUM, NULL, $9, NULL, NULL)
               };
           }
         ;



expr : NUM
       { $$ = create_expr_node(ET_NUM, NULL, $1, NULL, NULL); }

     | IDENT
       { $$ = create_expr_node(ET_IDENT, $1, 0, NULL, NULL); }

     | expr '+' expr
       { $$ = create_expr_node(ET_PLUS, NULL, 0, $1, $3); }

     | expr '-' expr
       { $$ = create_expr_node(ET_MINUS, NULL, 0, $1, $3); }

     | expr '*' expr
       { $$ = create_expr_node(ET_MULT, NULL, 0, $1, $3); }

     | expr '/' expr
       { $$ = create_expr_node(ET_DIV, NULL, 0, $1, $3); }

     | expr '%' expr
       { $$ = create_expr_node(ET_MOD, NULL, 0, $1, $3); }

     | '(' expr ')'
       { $$ = $2; }

     | '-' expr %prec UMINUS
       {
           $$ = create_expr_node(
               ET_MINUS, NULL, 0,
               create_expr_node(ET_NUM, NULL, 0, NULL, NULL),
               $2);
       }
     ;


opcode  : MOV  { $$ = OP_MOV; }
        | SUBC { $$ = OP_SUBC; }
        | STOP { $$ = OP_STOP; }
        | JMP  { $$ = OP_JMP; }
        | NOP  { $$ = OP_NOP; }
        | BRK  { $$ = OP_BRK; }
        | CMP  { $$ = OP_CMP; }
        | ADDC { $$ = OP_ADDC; }
        | AND  { $$ = OP_AND; }
        | ASL  { $$ = OP_ASL; }
        | LSR  { $$ = OP_LSR; }
        | BR   { $$ = OP_BR; }
        | CALL { $$ = OP_CALL; }
        | DEC  { $$ = OP_DEC; }
        | INC  { $$ = OP_INC; }
        | OR   { $$ = OP_OR; }
        | PULL { $$ = OP_PULL; }
        | PUSH { $$ = OP_PUSH; }
        | RET  { $$ = OP_RET; }
        | RETI { $$ = OP_RETI; }
        | ROL  { $$ = OP_ROL; }
        | ROR  { $$ = OP_ROR; }
        | SET  { $$ = OP_SET; }
        | CLR  { $$ = OP_CLR; }
        | TRB  { $$ = OP_TRB; }
        | TSB  { $$ = OP_TSB; }
        | BIT  { $$ = OP_BIT; }
        | XOR  { $$ = OP_XOR; }
        | WAIT { $$ = OP_WAIT; }
        ;


%%

void yyerror(char const *s)
{
    fprintf(stderr, "%s\n", s);
    fprintf(stderr, "location: %d.%d-%d.%d\n",
        yylloc.first_line, yylloc.first_column,
        yylloc.last_line, yylloc.last_column);

}

