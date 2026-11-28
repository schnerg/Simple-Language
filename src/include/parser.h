#ifndef PARSER_H
#define PARSER_H

#include "sys/global.h"
#include "token.h"
#include "lexer.h"

typedef enum :i32 
{
	EXPR_NUMBER,
	EXPR_VARIABLE,
	EXPR_BINARY,
	EXPR_UNARY,
	EXPR_ERROR
}ExpressionType;


typedef struct Expr Expr;


typedef struct 
{
	Token * opt_token;
	Expr * left;
	Expr * right;
}Binary_expr;

typedef struct
{
	Expr * node;
	Token * opt_token;
}Unary_opt;

typedef struct
{
	Token * error_token;
}Error_epxr;





struct Expr
{
	ExpressionType type;
	union
	{
		f64 number;
		char * var_name;
		Binary_expr binary;
		Unary_opt unary;
		Error_epxr error;
	}as;
};


typedef struct
{
	Token ** tokens;
	Token * current_token;
	i32 index;
}Parser;

Parser * init_parser( Token ** tokens );
u0 advance_parser( Parser * parser );
Expr * parse( Parser * parser );

#endif
