#include "symboltable.h"
#include "utils.h"
#include <stdio.h>

struct symrec
{
  char const *name;
  int sval;
  struct symrec *next;
};

typedef struct symrec symrec;

static symrec *symtable = NULL;


/**/
void putsym(char const *name, int val)
{
  symrec *res = (symrec *) malloc(sizeof(symrec));
  res->name = mystrdup(name);
  res->sval = val;
  res->next = symtable;
  symtable = res;
}

bool checksym(char const *name)
{
  for (symrec *p = symtable; p!=NULL; p = p->next)
  {
    if (strcmp(p->name, name) == 0) { return true;}
  }
  return false;
}

int getsym(char const *name)
{
  for (symrec *p = symtable; p!=NULL; p = p->next)
  {
    if (strcmp(p->name, name) == 0) { return p->sval;}
  }
  return -1;  /*Arbitrary value, if the symbol is not found.*/
}

void printsymboltable(FILE *fajl)
{
  fprintf(fajl, "Symbol table\n");
  for (symrec *p = symtable; p!=NULL; p = p->next)
  {
    fprintf(fajl, "%s = %d (0x%x)\n", p->name, p->sval, p->sval);
  }
  fprintf(fajl, "\n");
}
