#ifndef INTERPRETER_H
#define INTERPRETER_H

#include "sys/global.h"
#include "parser.h"


typedef struct
{
}Interpreter;

f64 evaluate( Expr * node );
u0 free_expr( Expr * node );

#endif
