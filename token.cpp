#include "token.h"

using namespace std;

/* tokenName:
 * Helper function used to look up a given TokenID,
 * returns corresponding string name of id.
 */
string tokenName(TokenID id) {

    // lookup TokenID, return string token name
    switch (id) {
        case EOFtk:
            return "EOFtk";
        case IDtk:
            return "IDtk";
        case GOtk:
            return "GOtk";
        case OGtk:
            return "OGtk";
        case IFtk:
            return "IFtk";
        case FItk:
            return "FItk";
        case LOOPtk:
            return "LOOPtk";
        case POOLtk:
            return "POOLtk";
        case VARtk:
            return "VARtk";
        case INtk:
            return "INtk";
        case OUTtk:
            return "OUTtk";
        case FUNCtk:
            return "FUNCtk";
        case RETtk:
            return "RETtk";
        case INTtk:
            return "INTtk";
        case LEtk:
            return "LEtk";
        case LTtk:
            return "LTtk";
        case GEtk:
            return "GEtk";
        case GTtk:
            return "GTtk";
        case EQtk:
            return "EQtk";
        case EQEQtk:
            return "EQEQtk";
        case NEQtk:
            return "NEQtk";
        case CARETtk:
            return "CARETtk";
        case PERCENTtk:
            return "PERCENTtk";
        case ASTERISKtk:
            return "ASTERISKtk";
        case MINUStk:
            return "MINUStk";
        case PLUStk:
            return "PLUStk";
        case COLtk:
            return "COLtk";
        case SEMICOLtk:
            return "SEMICOLtk";
        case LPARENtk:
            return "LPARENtk";
        case RPARENtk:
            return "RPARENtk";
        case LBRACEtk:
            return "LBRACEtk";
        case RBRACEtk:
            return "RBRACEtk";
        case LBRACKETtk:
            return "LBRACKETtk";
        case RBRACKETtk:
            return "RBRACKETtk";
        default:
            // token should be recognized by the above 33 cases
            return "UNKNOWNtk";
    }
}