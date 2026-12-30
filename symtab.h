//--------------------------------------------------------------------------------
// Module: symtab
// File: symtab.h
// Description:
//      Header file for a symbol table mapping variable names to int values
//      and initialization state using libll.
//--------------------------------------------------------------------------------

#ifndef SYMTAB_H
#define SYMTAB_H

#include <stdbool.h>

//--------------------------------------------------------------------------------
// Functions of the symbol table
//--------------------------------------------------------------------------------

extern bool symtab_decl(const char *name);

extern bool symtab_decl_init(const char *name, int value);

extern bool symtab_assign(const char *name, int value);

extern bool symtab_exists(const char *name);

extern bool symtab_get(const char *name, int *out_value);

extern void symtab_clear(void);

#endif // SYMTAB_H
