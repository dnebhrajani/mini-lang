//--------------------------------------------------------------------------------
// Module: expr
// File: expr.h
// Description:
//      Header file for a dedicated arithmetic expression tree supporting numbers, 
//      variables, unary operators, and binary operators.
//--------------------------------------------------------------------------------

#ifndef EXPR_H
#define EXPR_H

//--------------------------------------------------------------------------------
// Enumeration: expr_type
//
// Description:
//      Identifies which kind of tree node an expr struct represents.
//--------------------------------------------------------------------------------

typedef enum {
  EXPR_NUMBER,
  EXPR_VARIABLE,
  EXPR_UNARY,
  EXPR_OPERATOR
} expr_type;

//--------------------------------------------------------------------------------
// Structure: expr
//
// Description:
//      Represents a single node in an arithmetic expression tree.
//      Only the field matching `type` is active; unused fields are initialized
//      to default values (0, NULL, or '\0').
//--------------------------------------------------------------------------------

typedef struct expr_t {
  expr_type type;
  int value;
  char *name;
  char op;
  struct expr_t *left;
  struct expr_t *right;
} expr;

//--------------------------------------------------------------------------------
// tree construction, evaluation, and cleanup functions
//--------------------------------------------------------------------------------

extern expr *makenumber(int value);

extern expr *makevariable(const char *name);

extern expr *makeunary(char op, expr *operand);

extern expr *make_expr(char op, expr *left, expr *right);

extern int eval(expr *root);

extern int finduse(const char *v, const expr *e);

extern void print_expr(const expr *root);

extern void destroy_expr(expr *root);

#endif // EXPR_H
