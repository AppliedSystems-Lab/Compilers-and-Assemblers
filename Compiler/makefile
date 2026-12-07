# We have to switch off these default rules
%.c: %.y
%.c: %.l

bisontester: lex.yy.c bisontester.c pasm.tab.h utils.c utils.h ast.h ast.c symboltable.h symboltable.c machinecodes.h machinecodes.c assembler.c assembler.h
	gcc -o bisontester bisontester.c lex.yy.c pasm.tab.c utils.c ast.c symboltable.c machinecodes.c assembler.c

lex.yy.c: pasm.flex pasm.tab.h
	flex pasm.flex

pasm.tab.h: pasm.y
	bison -d pasm.y

.PHONY: clean
clean:
	rm lex.yy.c bisontester pasm.tab.h pasm.tab.c
