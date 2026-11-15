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
#include <vector>


using namespace std;

// current token from scanner
static Token tk;

static void program(ifstream&);
static void vars(ifstream&);
static void block(ifstream&);
static void stats(ifstream&);
static void stat(ifstream&);
static void in(ifstream&);
static void out(ifstream&);
static void cond(ifstream&);
static void iter(ifstream&);
static void assign(ifstream&);
static void rel(ifstream&);
static void exp(ifstream&);
static void M(ifstream&);
static void N(ifstream&);
static void R(ifstream&);

/* parserError:
 * Reports a syntax error when a single TokenID is expected.
 * Displays the received token's class, instance, and line number,
 * along with the expected TokenID, then terminates execution.
 */
static void parserError(Token tk, TokenID expectedTk) {

    cout << "PARSER ERROR: ";

    cout << tokenName(tk.tokenID) << " received ('" << tk.tokenInstance << "', line "
        << tk.lineNum << "), " << tokenName(expectedTk) << " expected\n";
    
    exit(1);
}

/* parserError:
 * Overload for syntax errors where multiple TokenIDs are expected.
 * Displays the received token's class, instance, and line number,
 * followed by all expected TokenIDs, then terminates execution.
 */
static void parserError(Token tk, const vector<TokenID>& expectedTks) {

    cout << "PARSER ERROR: ";

    cout << tokenName(tk.tokenID) << " received ('" << tk.tokenInstance << "', line "
        << tk.lineNum << "), expected one of {";
    
    // print each expected token from the given vector
    for (size_t i = 0; i < expectedTks.size(); i++) {
        cout << tokenName(expectedTks[i]);
        
        if (i + 1 < expectedTks.size())
            cout << ", ";
    }

    cout << "}\n";

    exit(1);
}


/* getNode:
 * Helper function that dynamically allocates a parse-tree node,
 * initializes its label, and returns a pointer to the new node.
 */
static node_t* getNode(const string& nonterminal_label) {
    return new node_t{nonterminal_label, {}, {}};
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

/* block:
 * Implements <block> -> go <vars> <stats> og
 * FIRST(<block>) = {GOtk}
 */
static void block(ifstream& inputFile) {
    // predict next token 'go'
    if (tk.tokenID != GOtk)
        parserError(tk, GOtk);
    
    // consume and get next token from scanner
    tk = scanner(inputFile);
    
    // process <vars>
    vars(inputFile);

    // process <stats>
    stats(inputFile);

    // predict next token 'og'
    if (tk.tokenID != OGtk)
        parserError(tk, OGtk);
    
    // consume and get next token from scanner
    tk = scanner(inputFile);

    // done, explicit return
    return;
}

/* stats:
 * Implements <stats> -> <stat> | <stat> ; <stats>, using implicit left factoring
 * FIRST(<stats>) = {INtk, OUTtk, GOtk, IFtk, LOOPtk, VARtk}
 */
static void stats(ifstream& inputFile) {
    // process <stat>
    stat(inputFile);

    // predict <stats> -> <stat> ; <stats>
    if (tk.tokenID == SEMICOLtk) {
        // consume and get next token from scanner
        tk = scanner(inputFile);

        // process <stats>
        stats(inputFile);

        // done, explicit return
        return;
    }
    
    // done on <stats> -> <stat>, explicit return
    return;
}

/* stat:
 * Implements <stat> -> <in> | <out> | <block> | <cond> | <iter> | <assign>
 * FIRST(<stat>) = {INtk, OUTtk, GOtk, IFtk, LOOPtk, VARtk}
 */
static void stat(ifstream& inputFile) {
    switch (tk.tokenID) {
        // predict <stat> -> <in>
        case INtk:
            // process <in>
            in(inputFile);
            
            // done, explicit return
            return;

        // predict <stat> -> <out>
        case OUTtk:
            // process <out>
            out(inputFile);

            // done, explicit return
            return;
            
        // predict <stat> -> <block>
        case GOtk:
            // process <block>
            block(inputFile);
            
            // done, explicit return
            return;
            
        // predict <stat> -> <cond>
        case IFtk:
            // process <cond>
            cond(inputFile);

            // done, explicit return
            return;
            
        // predict <stat> -> <iter>
        case LOOPtk:
            // process <iter>
            iter(inputFile);
            
            // done, explicit return
            return;
            
        // predict <stat> -> <assign>
        case VARtk:
            // process <assign>
            assign(inputFile);
            
            // done, explicit return
            return;
            
        
        // syntax error for no match, terminate program
        default:
            parserError(tk, {INtk, OUTtk, GOtk, IFtk, LOOPtk, VARtk});
    }
}

/* in:
 * Implements <in> -> in identifier
 * FIRST(<in>) = {INtk}
 */
static void in(ifstream& inputFile) {
    // predict next token 'in'
    if (tk.tokenID != INtk)
        parserError(tk, INtk);
    
    // consume and get next token from scanner
    tk = scanner(inputFile);
    
    // predict next token 'identifier'
    if (tk.tokenID != IDtk)
        parserError(tk, IDtk);
    
    // consume and get next token from scanner
    tk = scanner(inputFile);

    // done, explicit return
    return;
}

/* out:
 * Implements <out> -> out <exp>
 * FIRST(<out>) = {OUTtk}
 */
static void out(ifstream& inputFile) {
    // predict next token 'out'
    if (tk.tokenID != OUTtk)
        parserError(tk, OUTtk);
    
    // consume and get next token from scanner
    tk = scanner(inputFile);

    // process <exp>
    exp(inputFile);

    // done, explicit return
    return;
}

/* cond:
 * Implements <cond> -> if ( <exp> <rel> <exp> ) <stat> fi
 * FIRST(<cond>) = {IFtk}
 */
static void cond(ifstream& inputFile) {
    // predict next token 'if'
    if (tk.tokenID != IFtk)
        parserError(tk, IFtk);
    
    // consume and get next token from scanner
    tk = scanner(inputFile);
    
    // predict next token '('
    if (tk.tokenID != LPARENtk)
        parserError(tk, LPARENtk);
    
    // consume and get next token from scanner
    tk = scanner(inputFile);
    
    // process <exp>
    exp(inputFile);
    
    // proces <rel>
    rel(inputFile);
    
    // process <exp>
    exp(inputFile);
    
    // predict next token ')'
    if (tk.tokenID != RPARENtk)
        parserError(tk, RPARENtk);
    
    // consume and get next token from scanner
    tk = scanner(inputFile);

    // process <stat>
    stat(inputFile);

    // predict next token 'fi'
    if (tk.tokenID != FItk)
        parserError(tk, FItk);
    
    // consume and get next token from scanner
    tk = scanner(inputFile);
    
    // done, explicit return
    return;
}

/* iter:
 * Implements <iter> -> loop <stat> ( <exp> <rel> <exp> ) pool
 * FIRST(<iter>) = {LOOPtk}
 */
static void iter(ifstream& inputFile) {
    // predict next token 'loop'
    if (tk.tokenID != LOOPtk)
        parserError(tk, LOOPtk);
    
    // consume and get next token from scanner
    tk = scanner(inputFile);

    // process <stat>
    stat(inputFile);

    // predict next token '('
    if (tk.tokenID != LPARENtk)
        parserError(tk, LPARENtk);
    
    // consume and get next token from scanner
    tk = scanner(inputFile);

    // process <exp>
    exp(inputFile);

    // process <rel>
    rel(inputFile);

    // process <exp>
    exp(inputFile);

    // predict next token ')'
    if (tk.tokenID != RPARENtk)
        parserError(tk, RPARENtk);
    
    // consume and get next token from scanner
    tk = scanner(inputFile);

    // predict next token 'pool'
    if (tk.tokenID != POOLtk)
        parserError(tk, POOLtk);
    
    // consume and get next token from scanner
    tk = scanner(inputFile);

    // done, explicit return
    return;
}

/* assign:
 * Implements <assign> -> var identifier = <exp>
 * FIRST(<assign>) = {VARtk}
 */
static void assign(ifstream& inputFile) {
    // predict next token 'var'
    if (tk.tokenID != VARtk)
        parserError(tk, VARtk);
    
    // consume and get next token from scanner
    tk = scanner(inputFile);

    // predict next token 'identifier'
    if (tk.tokenID != IDtk)
        parserError(tk, IDtk);
    
    // consume and get next token from scanner
    tk = scanner(inputFile);

    // predict next token '='
    if (tk.tokenID != EQtk)
        parserError(tk, EQtk);
    
    // consume and get next token from scanner
    tk = scanner(inputFile);

    // process <exp>
    exp(inputFile);

    // done, explicit return
    return;
}

/* rel:
 * Implements <rel> -> .le | .lt | .ge | .gt | == | !=
 * FIRST(<rel>) = {LEtk, LTtk, GEtk, GTtk, EQEQtk, NEQtk}
 */
static void rel(ifstream& inputFile) {
    switch (tk.tokenID) {
        // predict <rel> -> .le
        case LEtk:
            // consume and get next token from scanner
            tk = scanner(inputFile);

            // done, explicit return
            return;
            
        // predict <rel> -> .lt
        case LTtk:
            // consume and get next token from scanner
            tk = scanner(inputFile);

            // done, explicit return
            return;
            
        // predict <rel> -> .ge
        case GEtk:
            // consume and get next token from scanner
            tk = scanner(inputFile);

            // done, explicit return
            return;
            
        // predict <rel> -> .gt
        case GTtk:
            // consume and get next token from scanner
            tk = scanner(inputFile);

            // done, explicit return
            return;
        
        // predict <rel> -> ==
        case EQEQtk:
            // consume and get next token from scanner
            tk = scanner(inputFile);

            // done, explicit return
            return;
            
        // predict <rel> -> !=
        case NEQtk:
            // consume and get next token from scanner
            tk = scanner(inputFile);

            // done, explicit return
            return;
        
        // syntax error for no match, terminate program
        default:
            parserError(tk, {LEtk, LTtk, GEtk, GTtk, EQEQtk, NEQtk});
    }
}

/* exp:
 * Implements <exp> -> <M> * <exp> | <M>
 * FIRST(<exp>) = {MINUStk, LPARENtk, IDtk, INTtk}
 */
static void exp(ifstream& inputFile) {
    // process <M>
    M(inputFile);

    // predict <exp> -> <M> * <exp>
    if (tk.tokenID == ASTERISKtk) {
        // consume and get next token from scanner
        tk = scanner(inputFile);

        // process <exp>
        exp(inputFile);

        // done, explicit return
        return;
    }

    // done on <exp> -> <M>, explicit return
    return;
}

/* M:
 * Implements <M> -> <N> + <M> | <N> - <M> | <N>
 * FIRST(<M>) = {MINUStk, LPARENtk, IDtk, INTtk}
 */
static void M(ifstream& inputFile) {
    // process <N>
    N(inputFile);

    // predict <M> -> <N> + <M>
    if (tk.tokenID == PLUStk) {
        // consume and get next token from scanner
        tk = scanner(inputFile);

        // process <M>
        M(inputFile);

        // done, explicit return
        return;
    }
    // predict <M> -> <N> - <M>
    else if (tk.tokenID == MINUStk) {
        // consume and get next token from scanner
        tk = scanner(inputFile);

        // process <M>
        M(inputFile);

        // done, explicit return
        return;
    }
    
    // done on <M> -> <N>, explicit return
    return;
}

/* N:
 * Implements <N> -> - <N> | <R>
 * FIRST(<N>) = {MINUStk, LPARENtk, IDtk, INTtk}
 */
static void N(ifstream& inputFile) {
    // predict <N> -> - <N>
    if (tk.tokenID == MINUStk) {
        // consume and get next token from scanner
        tk = scanner(inputFile);

        // process <N>
        N(inputFile);

        // done, explicit return
        return;
    }
    // predict <N> -> <R>
    else {
        // process <R>
        R(inputFile);

        // done, explicit return
        return;
    }
}

/* R:
 * Implements <R> -> ( <exp> ) | identifier | integer
 * FIRST(<R>) = {LPARENtk, IDtk, INTtk}
 */
static void R(ifstream& inputFile) {
    switch (tk.tokenID) {
        // predict <R> -> ( <exp> )
        case LPARENtk:
            // consume and get next token from scanner
            tk = scanner(inputFile);
    
            // process <exp>
            exp(inputFile);
    
            // predict next token ')'
            if (tk.tokenID != RPARENtk)
                parserError(tk, RPARENtk);
            
            // consume and get next token from scanner
            tk = scanner(inputFile);
    
            // done, explicit return
            return;
            
        // predict <R> -> identifier
        case IDtk:
            // consume and get next token from scanner
            tk = scanner(inputFile);
    
            // done, explicit return
            return;
        
        // predict <R> -> integer
        case INTtk:
            // consume and get next token from scanner
            tk = scanner(inputFile);
    
            // done, explicit return
            return;
         
        // syntax error for no match, terminate program
        default:
            parserError(tk, {LPARENtk, IDtk, INTtk});
    }
}


/* PARSE TREE INTERFACE (used by main.cpp for displaying parse tree) */


// WIP: display parse tree with preorder traversal
// each node should print on separate line, using indentations as with P0.
// format with node label followed by stored tokens, call children left-to-right
void testTree() {

    return;
}