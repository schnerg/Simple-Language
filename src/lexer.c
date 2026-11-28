#include "include/lexer.h"


char * type_to_string( i32 type )
{
	char * types[]= { "INFIX", "ID", "COLON", "KEYWORD", "SEMI", "L_PAREN","R_PAREN", "L_BRACE", "R_BRACE", "EQUALS", "INT", "SLASH", "PLUS", "MINUS","ASTRISK","STRING","NOT","R_BRACKET","L_BRACKET","CALL", "ERROR"};
	return types[type];
}


#define NUM_KEY_WORDS 4
char * keywords[NUM_KEY_WORDS] = { "i64", "i8", "return", "print" };

bool is_a_keyword( char * value )
{
	for( i32 i = 0; i < NUM_KEY_WORDS; i++ )
		if( strcmp( keywords[i], value ) == 0 )
			return true;
	return false;
}


Lexer * init_lexer( char * source )
{
	Lexer * lexer = calloc( 1, sizeof( Lexer ) );
	if( lexer == NULL )die( "Failed to create lexer!" );
	lexer->i = 0;
	lexer->c = source[0];
	lexer->line = 0;
	lexer->collumn = 0;
	lexer->source = source;
	return lexer;
}


u0 advance_lexer( Lexer * lexer )
{
	lexer->c = lexer->source[++lexer->i];
	lexer->collumn++;
	return;	
}


Token * get_int( Lexer * lexer )
{

	i32 line = lexer->line;
	i32 collumn = lexer->collumn;
	char * value = calloc( 2, sizeof( char ) );
	i32 i = 0;
	while( lexer->c != '\0' )
	{
		if( !isdigit( lexer->c ) )
			break;
		value[i++] = lexer->c;
		value = realloc( value, ( i + 1 ) * sizeof( char ) );
		advance_lexer( lexer );
	}
	value[i] = '\0';
	return init_token( INT, line, collumn, value );
}


Token * get_string( Lexer * lexer )
{
	i32 line = lexer->line;
	i32 collumn = lexer->collumn;
	char * value = calloc( 2, sizeof( char ) );
	i32 i = 0;
	value[i++] = lexer->c;
	value = realloc( value, ( i + 1 ) * sizeof( char ) );
	advance_lexer( lexer );
	while( lexer->c != '\0' )
	{
		value[i++] = lexer->c;
		value = realloc( value, ( i + 1 ) * sizeof( char ) );
		if( lexer->c == '"' )
			break;
		advance_lexer( lexer );
	}
	value[i] = '\0';
	advance_lexer( lexer );
	return init_token( STRING, line, collumn, value );
}


Token * get_id( Lexer * lexer )
{
	i32 line = lexer->line;
	i32 collumn = lexer->collumn;
	char * value = calloc( 2, sizeof( char ) );
	i32 i = 0;
	while( lexer->c != '\0' )
	{
		if( !isalnum( lexer->c ) && lexer->c != '_' )
			break;
		value[i++] = lexer->c;
		value = realloc( value, ( i + 1 ) * sizeof( char ) );
		advance_lexer( lexer );
	}
	value[i] = '\0';
	if( is_a_keyword( value ) )
		return init_token( KEYWORD, line, collumn, value );
	else
		return init_token( ID, line, collumn, value );
}


char * char_to_str( char c )
{
	char * str = calloc( 2, sizeof( char ) );
	str[0] = c;
	str[1] = '\0';
	return str;
}


Token * advance_lexer_with_token( Lexer * lexer, i32 type, i32 line, i32 collumn, char * value )
{
	advance_lexer( lexer );
	return init_token( type, line, collumn, value );
}


bool is_newline( Lexer * lexer )
{
	if( lexer->c == '\n' )
	{
		advance_lexer( lexer );
		lexer->collumn = 0;
		lexer->line++;
		return true;
	}
	return false;
}


Token * lex( Lexer * lexer )
{
	while( lexer->c != '\0' )
	{
		
		if( is_newline( lexer ) )
			continue;
		
		if( isspace( lexer->c ) )
		{
			advance_lexer( lexer );
			continue;
		}
		
		if( lexer->c == '"' )
			return get_string( lexer );
	
		if( isalpha( lexer->c ) )
			return get_id( lexer );
	
		if( isdigit( lexer->c ) )
			return get_int( lexer );
		
		switch( lexer->c )
		{
			case '<' : return advance_lexer_with_token( lexer, L_BRACKET,  lexer->line, lexer->collumn, char_to_str( lexer->c ) );break;
			case '>' : return advance_lexer_with_token( lexer, R_BRACKET,  lexer->line, lexer->collumn, char_to_str( lexer->c ) );break;
			case '!' : return advance_lexer_with_token( lexer, NOT,  lexer->line, lexer->collumn, char_to_str( lexer->c ) );break;
			case ')' : return advance_lexer_with_token( lexer, R_PAREN,  lexer->line, lexer->collumn, char_to_str( lexer->c ) );break;
			case '(' : return advance_lexer_with_token( lexer, L_PAREN,  lexer->line, lexer->collumn, char_to_str( lexer->c ) );break;
			case '{' : return advance_lexer_with_token( lexer, L_BRACE,  lexer->line, lexer->collumn, char_to_str( lexer->c ) );break;
			case '}' : return advance_lexer_with_token( lexer, R_BRACE,  lexer->line, lexer->collumn, char_to_str( lexer->c ) );break;
			case ';' : return advance_lexer_with_token( lexer, SEMI,  lexer->line, lexer->collumn, char_to_str( lexer->c ) );break;
			case '=' : return advance_lexer_with_token( lexer, EQUALS,  lexer->line, lexer->collumn, char_to_str( lexer->c ) );break;
			case '*' : return advance_lexer_with_token( lexer, ASTRISK,  lexer->line, lexer->collumn, char_to_str( lexer->c ) );break;
			case '-' : return advance_lexer_with_token( lexer, MINUS,  lexer->line, lexer->collumn, char_to_str( lexer->c ) );break;
			case '+' : return advance_lexer_with_token( lexer, PLUS,  lexer->line, lexer->collumn, char_to_str( lexer->c ) );break;
			case '/' : return advance_lexer_with_token( lexer, SLASH,  lexer->line, lexer->collumn, char_to_str( lexer->c ) );break;
			default : return advance_lexer_with_token( lexer, ERROR,  lexer->line, lexer->collumn, char_to_str( lexer->c ) );break;
		}
	}
	return NULL;
}
