/*
 *
 *  ORIGINAL GRAMMAR:
 *     <program> -> <vars> <block>
 *     <vars>    -> empty | identifier % integer <vars>
 *     <block>   -> go <vars> <stats> og
 *     <stats>   -> <stat> | <stat> ; <stats>
 *   ! <stat>    -> <in> | <out> | <block> | <cond> | <iter> | <assign>
 *     <in>      -> in identifier
 *     <out>     -> out <exp>
 *     <cond>    -> if (<exp> <rel> <exp>) <stat> fi
 *     <iter>    -> loop <stat> (<exp> <rel> <exp>) pool
 *     <assign>  -> var identifier = <exp>
 *     <rel>     -> .le | .lt | .ge | .gt | == | !=
 *   ! <exp>     -> <M> * <exp> | <M>
 *   ! <M>       -> <N> + <M> | <N> - <M> | <N>
 *     <N>       -> - <N> | <R>
 *     <R>       -> (<exp>) | identifier | integer
 * 
 *   LL(1) GRAMMAR MODIFICATIONS:
 *     <stats> -> <stat> <X>
 *     <X>     -> empty | ; <stats>
 *     <exp>   -> <M> <Y>
 *     <Y>     -> empty | * <exp>
 *     <M>     -> <N> <Z>
 *     <Z>     -> empty | + <M> | - <M>
 * 
 */

#include "parser.h"
#include "scanner.h"
#include <cstdlib>


using namespace std;

// current token from scanner
static Token tk;

static void program(ifstream&);
static void vars(ifstream&);
static void block(ifstream&);


/* parserError:
 * Helper function used by parser and nonterminal functions to report syntax errors.
 * Displays the received token's class, instance, and line number, along with the
 * expected TokenID, then terminates program execution.
 */
static void parserError(Token tk, TokenID expectedTk) {

    cout << "PARSER ERROR: ";

    cout << tokenName(tk.tokenID) << " received ('" << tk.tokenInstance << "', line "
        << tk.lineNum << "), " << tokenName(expectedTk) << " expected\n";
    
    exit(1);
}

/* parser:
 * Auxiliary parser function. Retrieves the first token, invokes program(),
 * and verifies EOFtk upon successful parsing.
 */
void parser(ifstream& inputFile) {
    // get the first token from scanner
    tk = scanner(inputFile);

    // call the first nonterminal
    program(inputFile);

    // expect EOFtk after parsing
    if (tk.tokenID != EOFtk)
        parserError(tk, EOFtk);

    // done, explicit return
    cout << "parser OK\n";
    
    cout << "DEBUG: last token = '" << tk.tokenInstance << "' ("
        << tokenName(tk.tokenID) << ")\n";
    
    return;
}


/* NONTERMINAL FUNCTIONS */


/* program:
 * Implements <program> -> <vars> <block>.
 * FIRST(<program>) = {IDtk, GOtk}
 */
static void program(ifstream& inputFile) {
    // process <vars>
    vars(inputFile);

    // process <block>
    block(inputFile);

    // done, explicit return
    return;
}

/* vars:
 * Implements <vars> -> empty | identifier % integer <vars>.
 * FIRST(empty) = {empty}
 * FIRST(identifier % integer <vars>) = {IDtk}
 */
static void vars(ifstream& inputFile) {
    // predict <vars> -> empty
    if (tk.tokenID != IDtk) {
        // emtpy production, explicit return
        return;
    }

    // else, predict <vars> -> identifier % integer <vars>
    
    // consume IDtk, get next token from scanner
    tk = scanner(inputFile);

    // predict next token '%'
    if (tk.tokenID != PERCENTtk)
        parserError(tk, PERCENTtk);

    // consume and get next token from scanner
    tk = scanner(inputFile);
    
    // predict next token 'integer'
    if (tk.tokenID != INTtk)
        parserError(tk, INTtk);
    
    // consume and get next token from scanner
    tk = scanner(inputFile);

    // process <vars>
    vars(inputFile);

    // done, explicit return
    return;
}

// WIP
static void block(ifstream& inputFile) {
    return;
}


/* PARSE TREE INTERFACE (used by main.cpp for displaying parse tree) */


// WIP: display parse tree with preorder traversal
// each node should print on separate line, using indentations as with P0.
// format with node label followed by stored tokens, call children left-to-right
void testTree() {

    return;
}