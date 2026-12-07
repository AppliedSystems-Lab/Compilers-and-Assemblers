#include <stdio.h>
#include <limits.h>
#include "ast.h"
#include "symboltable.h"
#include "assembler.h"


/* Recursive expression evaluation */

eval_result_t eval_expr(const expr_node_t *node, int *value)
{
  int left, right;
  long long result;
  eval_result_t status;

  if (node == NULL || value == NULL)
    return EVAL_ERROR;

  switch (node->et)
  {
  case ET_NUM:
    *value = node->num;
    return EVAL_OK;

  case ET_IDENT:
    if (!checksym(node->ident))
      return EVAL_UNRESOLVED;

    *value = getsym(node->ident);
    return EVAL_OK;

  default:
    break;
  }

  status = eval_expr(node->left, &left);

  if (status != EVAL_OK)
    return status;

  status = eval_expr(node->right, &right);

  if (status != EVAL_OK)
    return status;

  switch (node->et)
  {
  case ET_PLUS:
    result = (long long) left + right;
    break;

  case ET_MINUS:
    result = (long long) left - right;
    break;

  case ET_MULT:
    result = (long long) left * right;
    break;

  case ET_DIV:
    if (right == 0)
      return EVAL_ERROR;

    result = (long long) left / right;
    break;

  case ET_MOD:
    if (right == 0)
      return EVAL_ERROR;

    result = (long long) left % right;
    break;

  default:
    return EVAL_ERROR;
  }

  if (result < INT_MIN || result > INT_MAX)
    return EVAL_ERROR;

  *value = (int) result;

  return EVAL_OK;
}


/* Calculate instruction size */

static int instruction_size(const line_node_t *line)
{
  unsigned char bytes[3];

  /* Bit operations */

  if (line->arg1.at_at == AT_BIT_EXPR)
  {
    if (line->opcode == OP_BR &&
        line->arg2.at_at == AT_IMMEDIATE &&
        line->arg1.at_bit_value != NULL)
      return 3;

    if ((line->opcode == OP_SET ||
         line->opcode == OP_CLR) &&
        line->arg2.at_at == AT_NONE &&
        line->arg1.at_bit_value == NULL)
      return 2;

    return -1;
  }

  /* Dummy values are sufficient to determine size */

  return getmachinebytes(0, line->opcode,
                        line->arg1.at_at, 0,
                        line->arg2.at_at, 0, bytes);
}


/* Report an assembler error */

static int fail(const line_node_t *line,
                const char *message)
{
  fprintf(stderr, "Line %d: %s\n",
          line->location.first_line, message);

  return 1;
}


/* First pass of the assembler */

int first_pass(astroot_t root)
{
  int pc = 0;

  for (lines_node_t *p = root;
       p != NULL;
       p = p->nextlines)
  {
    line_node_t *line = p->currentline;
    int value, size;

    if (line == NULL)
      continue;

    /* Set section origin */

    if (line->lt == LT_SECTION)
    {
      if (eval_expr(line->expr, &value) != EVAL_OK ||
          value < 0 || value > 0xffff)
        return fail(line,
                    "Invalid or unresolved section origin");

      pc = value;
    }

    /* Record current memory address */

    line->bytepos = pc;

    /* Process symbols and labels */

    if (line->lt == LT_DEFINITION ||
        line->lt == LT_LABEL ||
        line->lt == LT_LABEL_PLUS_INSTRUCTION ||
        line->lt == LT_LABEL_PLUS_DATA)
    {
      if (checksym(line->ident))
        return fail(line, "Duplicate symbol");

      value = pc;

      if (line->lt == LT_DEFINITION)
      {
        if (eval_expr(line->expr, &value) != EVAL_OK)
          return fail(line,
                      "Invalid or unresolved definition");
      }
      else if (pc > 0xffff)
      {
        return fail(line, "Label outside address space");
      }

      putsym(line->ident, value);
    }

    /* Calculate occupied memory */

    switch (line->lt)
    {
    case LT_INSTRUCTION:
    case LT_LABEL_PLUS_INSTRUCTION:

      size = instruction_size(line);

      if (size <= 0)
        return fail(line,
                    "Unsupported instruction or addressing mode");

      if (size > 0x10000 - pc)
        return fail(line,
                    "Instruction exceeds address space");

      pc += size;
      break;

    case LT_DATA:
    case LT_LABEL_PLUS_DATA:

      size = line->isbyte ? 1 : 2;

      for (data_t *d = line->data;
           d != NULL;
           d = d->next)
      {
        if (size > 0x10000 - pc)
          return fail(line, "Data exceeds address space");

        pc += size;
      }

    default:
      break;
    }
  }

  

  return 0;
}
/* Resolve an operand value */

static int operand_value(argument_node_t arg, int *value)
{
  *value = 0;

  if (arg.at_expr == NULL)
    return 0;

  return eval_expr(arg.at_expr, value) != EVAL_OK;
}
/* Encode an instruction */

static int encode_instruction(const line_node_t *line,
                              unsigned char bytes[3])
{
  int num1, num2, size;

  if (operand_value(line->arg1, &num1) ||
      operand_value(line->arg2, &num2))
  {
    fail(line, "Invalid or unresolved operand");
    return -1;
  }

  /* Zero-page bit instructions */

  if (line->arg1.at_at == AT_BIT_EXPR ||
      line->arg2.at_at == AT_BIT_EXPR)
  {
    int bit, condition, offset;

    size = instruction_size(line);

    if (line->arg1.at_at != AT_BIT_EXPR || size <= 0)
    {
      fail(line, "Invalid bit instruction");
      return -1;
    }

    if (line->arg1.at_expr == NULL || num1 < 0 || num1 > 0xff)
    {
      fail(line, "Zero-page address must be 0 to 255");
      return -1;
    }

    if (eval_expr(line->arg1.at_bit, &bit) != EVAL_OK ||
        bit < 0 || bit > 7)
    {
      fail(line, "Bit index must be 0 to 7");
      return -1;
    }

    bytes[1] = (unsigned char) num1;

    /* SMB and RMB instructions */

    if (size == 2)
    {
      bytes[0] = (unsigned char)
          ((line->opcode == OP_SET ? 0x87 : 0x07) + bit * 16);

      return 2;
    }

    /* BBR and BBS instructions */

    if (eval_expr(line->arg1.at_bit_value, &condition) != EVAL_OK ||
        condition < 0 || condition > 1)
    {
      fail(line, "Bit condition must be 0 or 1");
      return -1;
    }

    if (line->arg2.at_expr == NULL || num2 < 0 || num2 > 0xffff)
    {
      fail(line, "Invalid branch target");
      return -1;
    }

    offset = num2 - (line->bytepos + 3);

    if (offset < -128 || offset > 127)
    {
      fail(line, "Bit branch target out of range");
      return -1;
    }

    bytes[0] = (unsigned char)
        ((condition == 1 ? 0x8f : 0x0f) + bit * 16);

    bytes[2] = (unsigned char) offset;

    return 3;
  }

  if (line->opcode == OP_BR &&
      (line->arg1.at_expr == NULL ||
       num1 < 0 || num1 > 1))
  {
    fail(line, "Branch condition must be 0 or 1");
    return -1;
  }

  if (line->opcode == OP_MOV &&
      line->arg1.at_at == AT_IMMEDIATE)
  {
    fail(line, "Cannot move into an immediate value");
    return -1;
  }

  size = getmachinebytes(line->bytepos, line->opcode,
                        line->arg1.at_at, num1,
                        line->arg2.at_at, num2, bytes);

  if (size <= 0)
  {
    if (size == -5)
      fail(line, "Branch target out of range");
    else
      fail(line, "Invalid instruction or operand");

    return -1;
  }

  if (size != instruction_size(line))
  {
    fail(line, "Instruction size mismatch between passes");
    return -1;
  }

  return size;
}
/* Second pass of the assembler */

int second_pass(astroot_t root)
{
  int started = 0;

  for (lines_node_t *p = root;
       p != NULL;
       p = p->nextlines)
  {
    line_node_t *line = p->currentline;
    unsigned char bytes[3];
    int size, value;

    if (line == NULL)
      continue;

    switch (line->lt)
    {
    case LT_SECTION:

      printf("w%04x\n", (unsigned) line->bytepos);
      started = 1;
      break;

    case LT_INSTRUCTION:
    case LT_LABEL_PLUS_INSTRUCTION:

      size = encode_instruction(line, bytes);

      if (size <= 0)
        return 1;

      if (!started)
      {
        printf("w%04x\n", (unsigned) line->bytepos);
        started = 1;
      }

      for (int i = 0; i < size; i++)
        printf("%02x ", (unsigned) bytes[i]);

      printf("\n");
      break;

    case LT_DATA:
    case LT_LABEL_PLUS_DATA:

      if (!started)
      {
        printf("w%04x\n", (unsigned) line->bytepos);
        started = 1;
      }

      for (data_t *d = line->data;
           d != NULL;
           d = d->next)
      {
        if (eval_expr(d->expression, &value) != EVAL_OK)
          return fail(line,
                      "Invalid or unresolved data expression");

        if (value < 0 ||
            value > (line->isbyte ? 0xff : 0xffff))
          return fail(line, "Data value out of range");

        printf("%02x ", (unsigned) (value & 0xff));

        if (!line->isbyte)
          printf("%02x ",
                 (unsigned) ((value >> 8) & 0xff));
      }

      printf("\n");
      break;

    default:
      break;
    }
  }

  return 0;
}