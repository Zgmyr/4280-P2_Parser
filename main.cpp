/**
 * main.cpp
 * Zachary Gmyr
 * CMP SCI 4280 - Program Translation Project (P1)
 * start date: 10/16/2026
 * last modified: 10/24/2026
 * 
 * Main driver for P1. Handles three invocation methods:
 *   1. P1                  - Reads input from keyboard (standard input).
 *   2. P1 < input.fs26s2   - Reads redirected standard input.
 *   3. P1 input            - Opens input.fs26s2 using the base filename argument.
 *
 * For standard input, characters are saved to a temporary file (tmp_input.fs26s2)
 * before processing. When a filename argument is provided, the '.fs26s2' extension
 * is appended automatically.
 *
 * Validates input arguments and file access, then calls testScanner() to
 * recognize and display tokens with their classes, instances, and line numbers.
 */

#include <iostream>
#include <string>
#include <fstream>
#include <cstdlib>
#include "scanner.h"
#include "parser.h"

using namespace std;

int main(int argc, char* argv[]) {

    // store program input as a file to be read by the scanner
    ifstream inputFile;
    
	// validate argument count
	if (argc > 2) {
        cout << "ERROR: too many arguments were passed to P1; 0 or 1 arguments are expected" << endl;
        exit(1);
    }
	
	// handle one of 3 valid P1 invocations (keyboard / redirection / file argument)
	if (argc == 1) {
        // read from standard input (keyboard or redirection)
		
        // temporary file to store standard input (keyboard or redirection)
        ofstream tempFile("tmp_input.fs26s2");
        if (!tempFile) {
            cout << "ERROR: failed to open 'tmp_input.fs26s2' file for writing" << endl;
            exit(1);
        }
        
        cout << "Input tokens to be read by the lexical analyzer, then signal EOF when finished:\n"
			"(EOF: Ctrl+Z then ENTER on Windows, or Ctrl+D on Linux)\n";
		
        char ch;

        while (cin.get(ch))
            tempFile.put(ch);
        
        cout << "Standard input saved to \'tmp_input.fs26s2\' temporary file\n";

        // close temporary input file and reopen for reading
        tempFile.close();
        inputFile.open("tmp_input.fs26s2");
        if (!inputFile) {
            cout << "ERROR: failed to open tmp_input.fs26s2 for reading" << endl;
            exit(1);
        }
	}
	else {
		// read from file argument (argv[1])
        string baseFilename = string(argv[1]);

        inputFile.open(baseFilename + ".fs26s2");

        if (!inputFile) {
            cout << "ERROR: failed to open " << baseFilename + ".fs26s2" << " for reading" << endl;
            exit(1);
        }
	}

    // call parser() to build tree
    node_t* root = parser(inputFile);

    inputFile.close();
    
    // call testTree() to display with preorder traversal
    testTree(root);

    
    return 0;
}
