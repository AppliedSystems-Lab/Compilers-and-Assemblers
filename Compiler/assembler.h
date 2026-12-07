#ifndef ASSEMBLER_H
#define ASSEMBLER_H

typedef enum
{
  EVAL_OK,
  EVAL_UNRESOLVED,
  EVAL_ERROR
} eval_result_t;

eval_result_t eval_expr(const expr_node_t *node, int *value);

int first_pass(astroot_t root);
int second_pass(astroot_t root);

#endif