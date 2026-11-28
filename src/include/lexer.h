#ifndef LEXER_H
#define LEXER_H

#include "sys/global.h"
#include "token.h"
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct
{
	i32 i;
	i32 line;
	i32 collumn;
	char c;
	char * source;
}Lexer;

char * type_to_string( i32 type );
Token * lex( Lexer * lexer );
Lexer * init_lexer( char * source );
char * char_to_str( char c );

#endif
