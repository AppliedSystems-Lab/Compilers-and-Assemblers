
#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>
#include "machinecodes.h"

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

typedef enum
{
  ET_NUM,
  ET_IDENT,
  ET_PLUS,
  ET_MINUS,
  ET_MULT,
  ET_DIV,
  ET_MOD
} expr_type_t;


typedef struct expr_node_t
{
  expr_type_t et;
  int num;
  char * ident;
  struct expr_node_t *left, *right;  /*subexpressions*/
} expr_node_t;


typedef enum
{
  LT_LABEL  ,        /* line with a label*/
  LT_INSTRUCTION,    /* instruction */
  LT_DEFINITION,
  LT_SECTION,
  LT_DATA,
  LT_LABEL_PLUS_INSTRUCTION,
  LT_LABEL_PLUS_DATA
} line_type_t;


typedef struct
{
    argument_type_t at_at;
    expr_node_t *at_expr;
    expr_node_t *at_bit;
    expr_node_t *at_bit_value;
} argument_node_t;

extern const argument_node_t empty_argument;

//data(expressions) linked list
typedef struct data_t {
  expr_type_t et;
  int num;
  char* ident;
  struct data_t *next;
  struct data_t *last;
  struct expr_node_t *expression;
} data_t;

typedef struct line_node_t
{
  line_type_t lt;
  YYLTYPE location;
  int bytepos;
  bool isbyte;

  char * ident;       /*for labels and definitions*/
  opcode_t opcode;    /*for instructions*/
  expr_node_t *expr;  /*for definitions and instructions*/
  data_t *data;                 /*for data, you need a linked list of expressions, write it yourself*/
  argument_node_t arg1, arg2;
} line_node_t;



typedef struct lines_node_t
{
  line_node_t *currentline;
  struct lines_node_t *nextlines;
  struct lines_node_t *lastlines;
} lines_node_t;


typedef lines_node_t *astroot_t;

lines_node_t *addline(lines_node_t *oldlines, line_node_t *newline);
lines_node_t *newlines();

line_node_t *newline_label(char *ident, YYLTYPE loc);
line_node_t *newline_section(
    char *ident, expr_node_t *origin, YYLTYPE loc);
expr_node_t* create_expr_node(expr_type_t et, const char* ident, int num, expr_node_t* left, expr_node_t* right);
//line_node_t *newline_instruction(/*write the necessary input here*/ YYLTYPE loc);

line_node_t *newline_instruction(opcode_t opcode, argument_node_t arg1, argument_node_t arg2,YYLTYPE loc);
line_node_t *newline_instruction_label(char *label, opcode_t opcode, argument_node_t arg1, argument_node_t arg2,YYLTYPE loc);
line_node_t *newline_data(data_t* data,bool isbyte, YYLTYPE loc);
line_node_t *newline_data_label(char *label,data_t* data,bool isbyte, YYLTYPE loc);
line_node_t *newline_Definition(char *ident,expr_node_t* e, YYLTYPE loc);
void printast(astroot_t root);
 data_t * newdata(expr_node_t *e );
 data_t * dataappend(data_t *oldlist, expr_node_t *newexpr);
 
