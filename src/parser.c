#include "include/parser.h"
#include "include/lexer.h"
#include <complex.h>
#include <stdio.h>
#include <stdlib.h>


Parser * init_parser( Token ** tokens )
{
	Parser * parser = calloc( 1, sizeof( Parser ) );
	parser->tokens = tokens;
	parser->current_token = tokens[0];
	parser->index = 0;
	return parser;
}


u0 advance_parser( Parser * parser )
{
	if( parser->current_token->type == END )
		return;
	parser->current_token = parser->tokens[++parser->index];
	return;
}


Expr * create_number( f64 val )
{
	Expr * node = calloc( 1, sizeof( Expr ) );
	node->type = EXPR_NUMBER;
	node->as.number = val;
	return node;
}


Expr * create_unary( Expr * node, Token * opt_token )
{
	Expr * new_node = calloc( 1, sizeof( Expr ) );
	new_node->type = EXPR_UNARY;
	new_node->as.unary.opt_token = opt_token;
	new_node->as.unary.node = node;
	return new_node;
}


Expr * create_binary( Expr * left, Expr * right, Token * opt_token )
{
	Expr * node = calloc( 1, sizeof( Expr ) );
	node->type = EXPR_BINARY;
	node->as.binary.opt_token = opt_token;
	node->as.binary.left = left;
	node->as.binary.right = right;
	return node;
}


Expr * create_error( Token * token )
{
	Expr * node = calloc( 1, sizeof( Expr ) );
	node->type = EXPR_ERROR;
	node->as.error.error_token = token;
	return node;
}

Expr * factor( Parser * parser );


Expr * binary_opt( Parser * parser, Expr *( *func)( Parser * parser ), i32 opts[2] )
{
	Expr * left = func( parser );
	if( left->type == EXPR_ERROR ) return left;
	while( parser->current_token->type == opts[0] || parser->current_token->type == opts[1] )
	{
		Token * opt_token = parser->current_token;
		advance_parser( parser );
		Expr * right = func( parser );
		if( right->type == EXPR_ERROR ) 
		{
			free( left );
			return right;
		}
		left = create_binary( left, right, opt_token );
	}
	return left;
}


Expr * term( Parser * parser )
{
	return binary_opt( parser, factor,(i32[2]){ ASTRISK, SLASH } );
}


Expr * expr( Parser * parser )
{
	return binary_opt( parser, term, (i32[2]){ PLUS, MINUS } );
}


Expr * factor( Parser * parser )
{
	Token * token = parser->current_token;
	if( token->type == PLUS || token->type == MINUS )
	{
		advance_parser( parser );
		Expr * node = factor( parser );
		if( node->type == EXPR_ERROR ) return node;
		return create_unary( node, token );
	}
	else if( token->type == L_PAREN )
	{
		advance_parser( parser );
		Expr * expresion = expr( parser );
		if( expresion->type == EXPR_ERROR ) return expresion;

		if( parser->current_token->type  == R_PAREN )
		{
			advance_parser( parser );
			return expresion;
		}
		else 
		{
			free( expresion );
			Token * error_token = parser->current_token;
			printf( "\033[31mERROR:\033[0m Expected L_PAREN\nType %s line:%i col:%i\n", type_to_string( error_token->type ), error_token->line_num, error_token->collumn );
			return create_error( error_token );
		}
	}
	else if( token->type == INT )
	{
		advance_parser( parser );
		return create_number( atof( token->value ) );
	}
	else
	{
		printf( "\033[31mERROR:\033[0m Expected INT or FLOAT\nType %s line:%i col:%i\n", type_to_string( token->type ), token->line_num, token->collumn );
		return create_error( token );
	}
}


Expr * parse( Parser * parser )
{
	Expr * result = expr( parser );
	if( parser->current_token->type != END )
		return create_error( parser->current_token );
	return result;
}
