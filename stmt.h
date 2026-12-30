//--------------------------------------------------------------------------------
// Module: stmt
// File: stmt.h
// Description:
//      Header file for statement nodes (declaration, assignment, print),
//      construction, execution, and cleanup.
//--------------------------------------------------------------------------------

#ifndef STMT_H
#define STMT_H

#include "expr.h"
#include <stdbool.h>

//--------------------------------------------------------------------------------
// Enumeration: stmt_type
//
// Description:
//      Identifies which kind of statement a stmt struct represents.
//--------------------------------------------------------------------------------

typedef enum {
  STMT_DECL,
  STMT_ASSIGN,
  STMT_PRINT
} stmt_type;

//--------------------------------------------------------------------------------
// Structure: stmt
//
// Description:
//      Represents a single statement:
//        STMT_DECL:   `int name;` (e == NULL) or `int name = e;` (e != NULL)
//        STMT_ASSIGN: `name = e;`
//        STMT_PRINT:  `print e;` (name == NULL)
//--------------------------------------------------------------------------------

typedef struct stmt_t {
  stmt_type type;
  char *name;
  expr *e;
} stmt;

//--------------------------------------------------------------------------------
// Statement construction, execution, and cleanup functions
//--------------------------------------------------------------------------------

extern stmt *makedecl(const char *name, expr *e);

extern stmt *makeassign(const char *name, expr *e);

extern stmt *makeprint(expr *e);

extern bool exec_stmt(stmt *s);

extern void destroy_stmt(stmt *s);

#endif // STMT_H
