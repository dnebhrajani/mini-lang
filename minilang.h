//--------------------------------------------------------------------------------
// Module: prog
// File: minilang.h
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
// External global variables
//--------------------------------------------------------------------------------

extern prog* y_prog;
extern int y_lineno;

//--------------------------------------------------------------------------------
// Program construction, execution, and cleanup functions
//--------------------------------------------------------------------------------

extern prog *makeprog(void);

extern void prog_add_stmt(prog *p, stmt *s);

extern bool check_prog(prog *p);

extern bool exec_prog(prog *p);

extern void destroy_prog(prog *p);

extern int minilanglex(void);

extern void minilangerror(const char *);

extern int minilangparse(void);

extern int minilangwrap(void);

#endif // PROG_H
