#include <stdio.h>
#include <string.h>
#include "ast.h"
#include "pasm.tab.h"
#include "symboltable.h"
#include "assembler.h"

astroot_t astroot;

int main(int argc, char **argv)
{
  int retval;
  int emit = 0;

  if (argc == 2 &&
      strcmp(argv[1], "--emit") == 0)
    emit = 1;

  astroot = NULL;
  retval = yyparse();

  if (!emit)
    printf("%d\n", retval);

  if (retval != 0)
    return retval;

  /* First pass only */

  if (argc == 2 &&
      strcmp(argv[1], "--first-pass") == 0)
  {
    retval = first_pass(astroot);

    if (retval == 0)
      printsymboltable(stdout);

    return retval;
  }

  /* Complete assembler with symbol table */

  if (argc == 2 &&
      strcmp(argv[1], "--assemble") == 0)
  {
    retval = first_pass(astroot);

    if (retval != 0)
      return retval;

    printsymboltable(stdout);

    return second_pass(astroot);
  }

  /* Machine-code output only */

  if (emit)
  {
    retval = first_pass(astroot);

    if (retval != 0)
      return retval;

    retval = second_pass(astroot);

    if (fflush(stdout) == EOF)
      return 1;

    return retval;
  }

  /* Original AST mode */

  printast(astroot);

  return 0;
}