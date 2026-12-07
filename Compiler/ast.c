#include <stdio.h>
#include <string.h>
#include "ast.h"

const argument_node_t empty_argument = {
  AT_NONE, NULL, NULL, NULL
};


lines_node_t *addline(lines_node_t *oldlines, line_node_t *newline)
{
  if (oldlines && newline)
  {
    if (oldlines->lastlines)
    {
      lines_node_t *newnode = newlines();
      newnode->currentline = newline;
      oldlines->lastlines->nextlines = newnode;
      oldlines->lastlines = newnode;
    } else {
      oldlines->currentline = newline;
      oldlines->lastlines = oldlines;
      oldlines->nextlines = NULL;
    }
  }
  return oldlines;

}

lines_node_t *newlines()
{
  lines_node_t *retval=(lines_node_t *) malloc(sizeof(lines_node_t));
  retval->currentline=NULL;
  retval->nextlines=NULL;
  retval->lastlines=NULL;
  return retval;
}

line_node_t *newline_label(char *ident, YYLTYPE loc)
{
  line_node_t *retval=(line_node_t *) malloc(sizeof(line_node_t));
  retval->lt=LT_LABEL;
  retval->location=loc;
  retval->ident=ident;
  return retval;
}

line_node_t *newline_data(data_t* data,bool isbyte, YYLTYPE loc)
{
  line_node_t *retval=(line_node_t *) malloc(sizeof(line_node_t));
  retval->lt=LT_DATA;
  retval->location=loc;
  retval->data=data;
  retval->isbyte=isbyte;
  return retval;
}

line_node_t *newline_data_label(char* label,data_t* data,bool isbyte, YYLTYPE loc)
{
  line_node_t *retval=(line_node_t *) malloc(sizeof(line_node_t));
  retval->lt=LT_LABEL_PLUS_DATA;
  retval->ident=label;
  retval->location=loc;
  retval->data=data;
  retval->isbyte=isbyte;
  return retval;
}


/*
line_node_t *newline_instruction(/*write the necessary input here*//* YYLTYPE loc)
{
  return NULL;
}
*/

line_node_t *newline_instruction(opcode_t opcode,argument_node_t arg1, argument_node_t arg2, YYLTYPE loc)
{
  line_node_t *retval=(line_node_t *) malloc(sizeof(line_node_t));
  retval->lt=LT_INSTRUCTION;
  retval->location=loc;
  retval->opcode=opcode;
  retval->arg1=arg1;
  retval->arg2=arg2;
  return retval;
}

line_node_t *newline_instruction_label(char* label,opcode_t opcode,argument_node_t arg1, argument_node_t arg2, YYLTYPE loc)
{
  line_node_t *retval =
    (line_node_t *) calloc(1, sizeof(line_node_t));
  retval->lt=LT_LABEL_PLUS_INSTRUCTION;
  retval->ident=label;
  retval->location=loc;
  retval->opcode=opcode;
  retval->arg1=arg1;
  retval->arg2=arg2;
  return retval;
}



line_node_t *newline_section(
    char *ident, expr_node_t *origin, YYLTYPE loc)
{
    line_node_t *retval =
        (line_node_t *) calloc(1, sizeof(line_node_t));

    retval->lt = LT_SECTION;
    retval->location = loc;
    retval->ident = ident;
    retval->expr = origin;

    return retval;
}


line_node_t *newline_Definition(char *ident,expr_node_t* e, YYLTYPE loc)
{
  line_node_t *retval=(line_node_t *) malloc(sizeof(line_node_t));
  retval->lt=LT_DEFINITION;
  retval->location=loc;
  retval->ident=ident;
  retval->expr=e;
  return retval;
}

 data_t * newdata(expr_node_t *e ){
  data_t *ret_val=(data_t*) malloc (sizeof(data_t));
  ret_val->next=NULL;
  ret_val->last=ret_val;
  ret_val->expression=e;
  return ret_val;
 }
 data_t * dataappend(data_t *oldlist, expr_node_t *newexpr){
  data_t *ret_val=(data_t*) malloc (sizeof(data_t));
  oldlist->last->next=ret_val;
  oldlist->last=ret_val;
  ret_val->next=NULL;
  ret_val->last=NULL;
  ret_val->expression=newexpr;
  return oldlist;
 }


expr_node_t* create_expr_node(
    expr_type_t et,
    const char* ident,
    int num,
    expr_node_t* left,
    expr_node_t* right)
{
    expr_node_t* node = malloc(sizeof(expr_node_t));

    if (node == NULL)
        return NULL;

    node->et = et;
    node->num = num;
    node->ident = NULL;
    node->left = left;
    node->right = right;

    if (et == ET_IDENT && ident != NULL)
        node->ident = strdup(ident);

    return node;
}


void printexprnode(expr_node_t *node)
{
  if (node)
  {
    switch (node->et)
    {
    case ET_NUM:
      printf("    Expression Type: Number, Value: %d\n", node->num);
      break;
    case ET_IDENT:
      printf("    Expression Type: Identifier, Name: %s\n", node->ident);
      break;
    case ET_PLUS:
      printf("    Expression Type: Addition\n");
      printexprnode(node->left);
      printexprnode(node->right);
       break;
    case ET_MINUS:
      printf("    Expression Type: Subtraction\n");
      printexprnode(node->left);
      printexprnode(node->right);
      break;
    case ET_MULT:
      printf("    Expression Type: Multiplication\n");
      printexprnode(node->left);
      printexprnode(node->right);
      break;
    case ET_DIV:
      printf("    Expression Type: Division\n");
      printexprnode(node->left);
      printexprnode(node->right);
      break;
    case ET_MOD:
      printf("    Expression Type: Modulo\n");
      printexprnode(node->left);
      printexprnode(node->right);
      break;
    default:
      printf("Expression Type not yet implemented\n");
      break;
    }
  }
  else
  {
    printf("    Empty Expression node\n");
  }
}

void printargument(argument_node_t arg)
{
  switch (arg.at_at)
  {
  case AT_REG_A:
    printf("  REG_A\n"); break;
  case AT_REG_X:
    printf("  REG_X\n"); break;
  case AT_REG_Y:
    printf("  REG_Y\n"); break;
  case AT_REG_P:
    printf("  REG_P\n"); break;
  case AT_REG_S:
    printf("  REG_S\n"); break;


  case AT_CFLAG:
    printf("  CFLAG\n");
    if (arg.at_expr != NULL)
        printexprnode(arg.at_expr);
    break;

  case AT_ZFLAG:
    printf("  ZFLAG\n");
    if (arg.at_expr != NULL)
        printexprnode(arg.at_expr);
    break;

  case AT_IFLAG:
    printf("  IFLAG\n");
    break;

  case AT_DFLAG:
    printf("  DFLAG\n");
    break;

  case AT_VFLAG:
    printf("  VFLAG\n");
    if (arg.at_expr != NULL)
        printexprnode(arg.at_expr);
    break;

  case AT_NFLAG:
    printf("  NFLAG\n");
    if (arg.at_expr != NULL)
        printexprnode(arg.at_expr);
    break;

  case AT_ALWAYS:
    printf("  ALWAYS\n");
    break;


  case AT_IMMEDIATE:
    printf("  IMMEDIATE\n");
    printexprnode(arg.at_expr);
    break;
  case AT_ABSOLUTE:
    printf("  ABSOLUTE\n");
    printexprnode(arg.at_expr);
    break;
  case AT_ABSOLUTE_X:
    printf("  ABSOLUTE_X\n");
    printexprnode(arg.at_expr);
    break;
  case AT_ABSOLUTE_Y:
    printf("  ABSOLUTE_Y\n");
    printexprnode(arg.at_expr);
    break;
  case AT_ZEROPAGE:
    printf("  ZEROPAGE\n");
    printexprnode(arg.at_expr);
    break;
  case AT_ZEROPAGE_X:
    printf("  ZEROPAGE_X\n");
    printexprnode(arg.at_expr);
    break;
  case AT_ZEROPAGE_Y:
    printf("  ZEROPAGE_Y\n");
    printexprnode(arg.at_expr);
    break;
  case AT_INDIRECT_ZP:
    printf("  INDIRECT_ZP\n");
    printexprnode(arg.at_expr);
    break;
  case AT_INDIRECT_ZP_X:
    printf("  INDIRECT_ZP_X\n");
    printexprnode(arg.at_expr);
    break;
  case AT_INDIRECT_Y_ZP:
    printf("  INDIRECT_Y_ZP\n");
    printexprnode(arg.at_expr);
    break;
  case AT_BIT_EXPR:
    printf("  ZEROPAGE_BIT\n");

    printf("    Address:\n");
    printexprnode(arg.at_expr);

    printf("    Bit index:\n");
    printexprnode(arg.at_bit);

    if (arg.at_bit_value != NULL)
    {
      printf("    Bit value:\n");
      printexprnode(arg.at_bit_value);
    }
    break;

  case AT_BIT0:
  case AT_BIT1:
  case AT_BIT2:
  case AT_BIT3:
  case AT_BIT4:
  case AT_BIT5:
  case AT_BIT6:
  case AT_BIT7:
    printf("  BIT%d\n", arg.at_at - AT_BIT0);
    printexprnode(arg.at_expr);
    break;

  case AT_NONE:
    break;
  default:
    printf("  UNKNOWN argument2\n");
    break;
  }
}

void printlinenode(line_node_t *node)
{
  data_t* curr;
  if(node)
  {
    switch(node->lt)
    {
      case LT_LABEL:
        printf("LINE: label, bytepos=%d, ident=%s\n",node->bytepos, node->ident);
        break;
      case LT_INSTRUCTION:
        printf("LINE: Instruction, bytepos=%d, opcode=%d\n",node->bytepos, node->opcode);
        printargument(node->arg1);
        printargument(node->arg2);
        break;
      case LT_LABEL_PLUS_INSTRUCTION:
        printf("LINE: Instruction with label, bytepos=%d, ident=%s opcode=%d\n",node->bytepos,node->ident, node->opcode);
        printargument(node->arg1);
        printargument(node->arg2);
        break;
      case LT_LABEL_PLUS_DATA:
        printf("LINE:  Label plus data , bytepos=%d, ident=%s\n",node->bytepos, node->ident);
        if(node->isbyte) { printf("  BYTES:\n"); } else { printf("  WORDS:\n"); }
         curr = node->data; 
          while(curr){
            printexprnode(curr->expression);
            curr = curr->next;
        }
        break;
      case LT_SECTION:
   	 printf("LINE: Section, bytepos=%d, ident=%s\n",
           node->bytepos, node->ident);
    	printf("  Origin:\n");
    	printexprnode(node->expr);
    	break;
      case LT_DATA:
        printf("LINE: Data, bytepos=%d, ident=%s\n", node->bytepos, (char *)node->data);
        if(node->isbyte) { printf("  BYTES:\n"); } else { printf("  WORDS:\n"); }
        curr = node->data; 
        while(curr){
          printexprnode(curr->expression);
          curr = curr->next;
        }
        break;
      case LT_DEFINITION:
        printf("LINE: Definition, bytepos=%d, ident=%s\n",node->bytepos,(char*) node->ident);
        printexprnode(node->expr);
        break;
      default: printf("Line type not yet implemented\n"); break;
    }
  } else {
    printf("Empty LINE node\n");
  }
}


void printlinesnode(lines_node_t *node)
{
  lines_node_t *currnode = node;
  while(currnode)
  {
    printlinenode(currnode->currentline);
    currnode = currnode->nextlines;
  }
}

void printast(astroot_t root)
{
  printf("Abstract syntax tree\n");
  if (root)
  {
    printlinesnode(root);
  } else {
    printf("Empty AST\n");
  }
}
