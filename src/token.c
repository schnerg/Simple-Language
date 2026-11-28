#include "include/token.h"

Token * init_token( i32 type, i32 line, i32 collumn, char * value )
{
	Token * token = calloc( 1, sizeof( Token ) );
	token->type = type;
	token->value = value;
	token->line_num = line;
	token->collumn = collumn;
	token->index=0;
	return token;
}
