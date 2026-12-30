//--------------------------------------------------------------------------------
// Module: prog
// File: prog.h
// Description:
//      Header file for a program represented as a libll linked list of stmt *.
//--------------------------------------------------------------------------------

#ifndef PROG_H
#define PROG_H

#include "libll.h"
#include "stmt.h"
#include <stdbool.h>

//--------------------------------------------------------------------------------
// Structure: prog
//
// Description:
//      Holds an ordered list of statements to execute sequentially.
//--------------------------------------------------------------------------------

typedef struct prog_t {
  ll *stmts;
} prog;

//--------------------------------------------------------------------------------
// Program construction, execution, and cleanup functions
//--------------------------------------------------------------------------------

extern prog *makeprog(void);

extern void prog_add_stmt(prog *p, stmt *s);

extern bool exec_prog(prog *p);

extern void destroy_prog(prog *p);

#endif // PROG_H
