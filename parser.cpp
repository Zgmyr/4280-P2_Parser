#include "parser.h"
#include "scanner.h"
#include <cstdlib>


using namespace std;

// current token from scanner
static Token tk;

void program(ifstream&);

/* parserError:
 * Helper function used by parser (and nontermianl functions) to handle parsing errors
 * when reading tokens from scanner. Reports the offending TokenID, instance, and line number,
 * as well as the expected TokenID. Results in terminating program execution.
 */
static void parserError(Token tk, TokenID expectedTk) {

    cout << "PARSER ERROR: ";

    cout << tokenName(tk.tokenID) << " received ('" << tk.tokenInstance << "', line "
        << tk.lineNum << "), " << tokenName(expectedTk) << " expected\n";
    
    exit(1);
}

// WIP: auxiliary parser function
void parser(ifstream& inputFile) {
    // get the first token from scanner
    tk = scanner(inputFile);

    // call the first nonterminal
    program(inputFile);

    // last of stack expects EOFtk
    if (tk.tokenID == EOFtk) {
        cout << "parser OK\n";
        return;
    }
    else {
        parserError(tk, EOFtk);
    }

}

// WIP: first nonterminal <program>
void program(ifstream& inputFile) {
    cout << "test from program(), token is '" << tk.tokenInstance << "' (" << tokenName(tk.tokenID) << ")\n";
    tk.tokenID = EOFtk;
}

// WIP: display parse tree with preorder traversal
// each node should print on separate line, using indentations as with P0.
// format with node label followed by stored tokens, call children left-to-right
void testTree() {

    return;
}

