#ifndef _FIELD_H
#define _FIELD_H

#include <stddef.h>

int readline(char** line, size_t* capacity, size_t* length);

int readfield(char** field, size_t* row_size, size_t* col_size);

#endif
