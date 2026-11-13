/*
 * scanner.h
 * Zachary Gmyr
 * CMP SCI 4280 - Program Translation Project (P1)
 * 10/24/2026
 *
 * Declares the public interface for the lexical analyzer, allowing
 * main.cpp to invoke testScanner() with an input file stream.
 */

#ifndef SCANNER_H
#define SCANNER_H

#include <iostream>
#include <fstream>
#include <string>
#include <utility>
#include <cstdio>
#include "token.h"

Token scanner(std::ifstream&);

void testScanner(std::ifstream&);

#endif