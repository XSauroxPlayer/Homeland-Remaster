#ifndef _VAR_H_
#define _VAR_H_

#define EQUALS 0
#define PLUSEQUALS 1

int SetVar( const CString &szVarName, const int &iValue, const int &iOperator, 
		   Player *pPlayer = NULL);

#endif