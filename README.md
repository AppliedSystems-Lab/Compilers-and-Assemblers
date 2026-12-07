# Assembler

An implementation of a two-pass assembler for the W65C02 processor, extending the Abstract Syntax Tree developed in Homework 6.

## Implemented functionality

- Lexical analysis using Flex
- Syntax analysis using Bison
- Abstract Syntax Tree construction
- Recursive expression evaluation
- Symbol table management
- Two-pass assembly
- Label and memory address resolution
- Machine-code generation
- Zero-page bit operations (RMB, SMB, BBR and BBS)
- DB and DW data declarations
- Syntax and semantic error detection

## Compilation

The project requires GCC, Make, Flex and Bison.

Compile using:

    make -B

## Execution

Print the Abstract Syntax Tree:

    ./bisontester.exe < input.asm

Print the symbol table:

    ./bisontester.exe --first-pass < input.asm

Generate machine code and display the symbol table:

    ./bisontester.exe --assemble < input.asm

Generate machine code only:

    ./bisontester.exe --emit < input.asm

Save machine code to a file:

    ./bisontester.exe --emit < input.asm > output.hex

## Testing

The assembler was tested against the supplied assembly programs. The generated machine code for pasmexample2.asm matches the expected output provided in the course material.

Additional tests were performed for arithmetic expressions, branch offsets, bit operations, invalid characters and unresolved symbols.

## Current limitations

- Forward references in constant definitions and section origins are not supported.
- Overlapping memory sections are not detected.
- Relative branch address wraparound is not supported.
- Assembly errors may leave partially generated output.
- The output uses the course-specific hexadecimal format rather than Intel HEX.