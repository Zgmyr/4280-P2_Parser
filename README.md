## P2
Zachary Gmyr  
CS4280 - Program Translation Project

### Overview

This program implements a recursive-descent parser using the provided BNF grammar. It uses the lexical analyzer from P1 to retrieve tokens, validates input against the grammar, and dynamically constructs a parse tree.

Upon successful parsing, the program displays the parse tree using preorder traversal, with indentation representing tree depth. Syntax errors are reported with the received token, expected token(s), and line number. Dynamically allocated tree nodes are deallocated after traversal.

### Compilation & Usage

Use `make` in CLI to compile P2 using the provided Makefile.

Use `make clean` to remove compiled objects, the temporary input file (`tmp_input.fs26s2`), and the executable.

P2 supports three invocation methods:

1. **Standard input:** Run `./P2` to enter input manually. Signal EOF using `Ctrl+Z` then `Enter` on Windows, or `Ctrl+D` on Linux.

2. **Input redirection:** Redirect an existing file into standard input.

   `./P2 < input.fs26s2`

3. **File argument:** Supply the base filename without the `.fs26s2` extension, which is appended automatically.

   `./P2 input`

### Side Notes

- The parser uses implicit left factoring for productions with common prefixes.
- Identifiers, integers, and semantic operators are retained in the parse tree; structural tokens and empty productions are omitted.
- Invalid input produces a lexical or syntax error and terminates execution.