#ifndef FAULT_H
#define FAULT_H

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>

#define alert( message ) printf( "[%s:%i]: %s\n", __func__, __LINE__, message )

#define die( message ){ printf( "[%s:%i]: %s\n", __func__, __LINE__, message );\
	printf( "Critical faulure\nExited with code: %i\n", errno );\
	exit( errno );\
}

#endif
