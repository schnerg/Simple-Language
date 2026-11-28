#include "include/main.h"
#include "include/lexer.h"
#include <stdlib.h>





char * get_input()
{
	printf( "\033[34m[Simple Language]> \033[0m" );
	i32 length = 0;
	i32 capacity = 10;
	char * str = calloc( capacity, sizeof( char ) );
	i32 c = 0;
	while( ( c = getchar() ) != '\n' && c != EOF )
	{
		if( length >= capacity )
		{
			capacity *= 2;
			char * temp = realloc( str, capacity * sizeof( char ) );
			if( temp == NULL )
			{
				free( str );
				return NULL;
			}
			str = temp;
		}
		str[length++] = (char)c;
	}
	str[length] = '\0';
	return str;
}


Token ** tokenize( char * str )
{
	Lexer * lexer = init_lexer( str );
	Token * token = NULL;
	i32 count = 0;
	Token ** tokens = NULL;
	while( ( token = lex( lexer ) ) != NULL )
	{
		tokens = realloc( tokens, ++count * sizeof( Token * ));
		tokens[count -1] = token;
		printf( "Value:[%s] type:[%s] Line:[%i] col[%i]\n", token->value, type_to_string( token->type ), token->line_num, token->collumn );
	}
	tokens = realloc( tokens, ++count * sizeof( Token * ));
	tokens[count -1] = init_token( END, 0,0, strdup("") );
	free( lexer );
	return tokens ;
}

Expr * get_ast( Token ** tokens )
{
	Parser * parser = init_parser( tokens );
	Expr * ast = parse( parser );
	free( parser );
	return ast;
}


i32 main( i32 argc, char * argv[] )
{
	while( true )
	{
		char * input = get_input();
		Token ** tokens = tokenize( input );
		free( input );
		Expr * ast = get_ast( tokens );
 		f64 value = evaluate( ast );
		printf( "%f\n", value );
		free_expr( ast );
		for( i32 i = 0; tokens[i]->type != END; i++  )
		{
			Token * token = tokens[i];
			free(token->value );
			free( token );
		}
		free(tokens);
	}
	return 0;
}


