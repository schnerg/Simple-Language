#ifndef TOKEN_H
#define TOKEN_H

#include "sys/global.h"

typedef struct
{
enum :i32{
		INFIX,
		ID,
		COLON,
		KEYWORD,
		SEMI,
		L_PAREN,
		R_PAREN,
		L_BRACE,
		R_BRACE,
		EQUALS,
		INT,
		SLASH,
		PLUS,
		MINUS,
		ASTRISK,
		STRING,
		NOT,
		R_BRACKET,
		L_BRACKET,
		CALL,
		ERROR,
		END,
	}type;
	char * value;
	i32 line_num;
	i32 collumn;
	i32 index;
}Token;


Token * init_token( i32 type, i32 line, i32 collumn, char * value );

#endif

