#include "include/interpreter.h"
#include "include/parser.h"
#include "include/token.h"


u0 free_expr( Expr * node )
{
	if ( !node )
		return;
	switch (node->type)
	{
		case EXPR_BINARY:
			free_expr(node->as.binary.left);
			free_expr(node->as.binary.right);
			break;
		case EXPR_UNARY:
			free_expr(node->as.unary.node);
			break;
		case EXPR_NUMBER:
		case EXPR_VARIABLE:
		case EXPR_ERROR:
			break;
	}
	free(node);
}


f64 evaluate( Expr * node )
{
	switch( node->type )
	{
		case EXPR_BINARY:
		{
			f64 left = evaluate( node->as.binary.left );
			f64 right = evaluate( node->as.binary.right );
			if( node->as.binary.opt_token->type == MINUS )
				return left - right;
			if( node->as.binary.opt_token->type == PLUS )
				return left + right;
			if( node->as.binary.opt_token->type == ASTRISK )
				return left * right;
			if( node->as.binary.opt_token->type == SLASH )
			{
				if( right == 0 )
				{
					printf("canot devide by zero" );
					return left;
				}
				return left / right;
			}
		}break;
		case EXPR_NUMBER: 
		{
			return node->as.number;
		}break;
		case EXPR_UNARY: 
		{
			f64 number = evaluate(node->as.unary.node );
			if( node->as.unary.opt_token->type == MINUS )
				number *= -1;
			return number;
		}break;
		case EXPR_VARIABLE: break;
		case EXPR_ERROR:
		{
 		}break;
	}
	
	return 0;
}
