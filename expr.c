//--------------------------------------------------------------------------------
// Module: expr
// File: expr.c
// Description:
//      Implementation of an integer arithmetic and bitwise expression tree.
//--------------------------------------------------------------------------------

#include "expr.h"
#include "symtab.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static expr *alloc_expr(expr_type type) {
  expr *node = (expr *)malloc(sizeof(expr));
  if (!node) {
    fprintf(stderr, "[FATAL] expr: Unable to allocate memory for tree node.\n");
    exit(EXIT_FAILURE);
  }

  node->type = type;
  node->value = 0;
  node->name = NULL;
  node->op = '\0';
  node->left = NULL;
  node->right = NULL;
  return node;
}

static int is_valid_unary_operator(char op) {
  return (op == '+' || op == '-' || op == '~');
}

static int is_valid_operator(char op) {
  return (op == '+' || op == '-' || op == '*' || op == '/' ||
          op == '&' || op == '|' || op == '^');
}

//--------------------------------------------------------------------------------
// Function: makenumber
//
// Description:
//      Creates a leaf node holding an integer value.
//--------------------------------------------------------------------------------

expr *makenumber(int value) {
  expr *node = alloc_expr(EXPR_NUMBER);
  node->value = value;
  return node;
}

//--------------------------------------------------------------------------------
// Function: makevariable
//
// Description:
//      Creates a leaf node holding a dynamically copied variable name.
//--------------------------------------------------------------------------------

expr *makevariable(const char *name) {
  if (!name || name[0] == '\0') {
    fprintf(stderr, "[FATAL] makevariable(): Invalid null or empty variable name.\n");
    exit(EXIT_FAILURE);
  }

  size_t len = strlen(name);
  char *copy = (char *)malloc(len + 1);
  if (!copy) {
    fprintf(stderr, "[FATAL] makevariable(): Unable to allocate memory for variable name.\n");
    exit(EXIT_FAILURE);
  }
  memcpy(copy, name, len + 1);

  expr *node = alloc_expr(EXPR_VARIABLE);
  node->name = copy;
  return node;
}

//--------------------------------------------------------------------------------
// Function: makeunary
//
// Description:
//      Creates a unary operator node ('+', '-', '~') and takes ownership of
//      the operand subtree (stored in `left`; `right` remains NULL).
//--------------------------------------------------------------------------------

expr *makeunary(char op, expr *operand) {
  if (!is_valid_unary_operator(op)) {
    fprintf(stderr, "[FATAL] makeunary(): Invalid unary operator '%c'.\n", op);
    exit(EXIT_FAILURE);
  }
  if (!operand) {
    fprintf(stderr, "[FATAL] makeunary(): Unary operator requires a non-null operand.\n");
    exit(EXIT_FAILURE);
  }

  expr *node = alloc_expr(EXPR_UNARY);
  node->op = op;
  node->left = operand;
  return node;
}

//--------------------------------------------------------------------------------
// Function: make_expr
//
// Description:
//      Creates an internal binary operator node and takes ownership of the
//      left and right child subtrees.
//--------------------------------------------------------------------------------

expr *make_expr(char op, expr *left, expr *right) {
  if (!is_valid_operator(op)) {
    fprintf(stderr, "[FATAL] make_expr(): Invalid operator '%c'.\n", op);
    exit(EXIT_FAILURE);
  }
  if (!left || !right) {
    fprintf(stderr, "[FATAL] make_expr(): Operator requires non-null left and right children.\n");
    exit(EXIT_FAILURE);
  }

  expr *node = alloc_expr(EXPR_OPERATOR);
  node->op = op;
  node->left = left;
  node->right = right;
  return node;
}

//--------------------------------------------------------------------------------
// Function: eval
//
// Description:
//      Recursively evaluates the expression tree. Looks up variables in the
//      symbol table and exits with an error message on invalid nodes,
//      undefined variables, unknown operators, or division by zero.
//--------------------------------------------------------------------------------

int eval(expr *root) {
  if (!root) {
    fprintf(stderr, "[ERROR] eval(): Cannot evaluate NULL expression.\n");
    exit(EXIT_FAILURE);
  }

  switch (root->type) {
  case EXPR_NUMBER:
    return root->value;

  case EXPR_VARIABLE: {
    int var_value = 0;
    if (!root->name || !symtab_exists(root->name)) {
      fprintf(stderr,
              "[ERROR] eval(): Undefined variable '%s'.\n",
              root->name ? root->name : "(null)");
      exit(EXIT_FAILURE);
    }
    if (!symtab_get(root->name, &var_value)) {
      fprintf(stderr,
              "[ERROR] eval(): Uninitialized variable '%s'.\n",
              root->name);
      exit(EXIT_FAILURE);
    }
    return var_value;
  }

  case EXPR_UNARY: {
    int operand_val = eval(root->left);

    switch (root->op) {
    case '+':
      return operand_val;
    case '-':
      return -operand_val;
    case '~':
      return ~operand_val;
    default:
      fprintf(stderr, "[ERROR] eval(): Invalid unary operator '%c'.\n", root->op);
      exit(EXIT_FAILURE);
    }
  }

  case EXPR_OPERATOR: {
    int left_val = eval(root->left);
    int right_val = eval(root->right);

    switch (root->op) {
    case '+':
      return left_val + right_val;
    case '-':
      return left_val - right_val;
    case '*':
      return left_val * right_val;
    case '/':
      if (right_val == 0) {
        fprintf(stderr, "[ERROR] eval(): Division by zero.\n");
        exit(EXIT_FAILURE);
      }
      return left_val / right_val;
    case '&':
      return left_val & right_val;
    case '|':
      return left_val | right_val;
    case '^':
      return left_val ^ right_val;
    default:
      fprintf(stderr, "[ERROR] eval(): Invalid operator '%c'.\n", root->op);
      exit(EXIT_FAILURE);
    }
  }

  default:
    fprintf(stderr, "[ERROR] eval(): Unknown expression node type.\n");
    exit(EXIT_FAILURE);
  }
}

//------------------------------------------------------------------------------
// Function Name: finduse()
//
// Description:
//      Finds if a variable v is used in an expression e. Returns 1 if found,
//      0 otherwise.
//------------------------------------------------------------------------------
int finduse(const char *v, const expr *e) {
  if (!e) { /* No expression search */
    fprintf(stderr, "Internal Error: Please report context and error code E01.\n");
    exit(EXIT_FAILURE);
  }
  if (!v || v[0] == '\0') {
    return 0;
  }

  if (e->type == EXPR_VARIABLE) {
    return (e->name != NULL && strcmp(e->name, v) == 0);
  }

  /* Check LHS of unary/binary expression */
  if (e->left && finduse(v, e->left)) {
    return 1;
  }

  /* Check RHS of binary expression */
  if (e->right && finduse(v, e->right)) {
    return 1;
  }

  return 0;
}

//--------------------------------------------------------------------------------
// Function: print_expr
//
// Description:
//      Recursively prints an expression in parenthesized infix form.
//--------------------------------------------------------------------------------

void print_expr(const expr *root) {
  if (!root) {
    return;
  }

  switch (root->type) {
  case EXPR_NUMBER:
    printf("%d", root->value);
    break;

  case EXPR_VARIABLE:
    printf("%s", root->name ? root->name : "(null)");
    break;

  case EXPR_UNARY:
    printf("(%c", root->op);
    print_expr(root->left);
    printf(")");
    break;

  case EXPR_OPERATOR:
    printf("(");
    print_expr(root->left);
    printf(" %c ", root->op);
    print_expr(root->right);
    printf(")");
    break;

  default:
    printf("(unknown)");
    break;
  }
}

//--------------------------------------------------------------------------------
// Function: destroy_expr
//
// Description:
//      Recursively frees an expression AST, including child subtrees,
//      dynamically allocated variable names, and the nodes themselves.
//--------------------------------------------------------------------------------

void destroy_expr(expr *root) {
  if (!root) {
    return;
  }

  destroy_expr(root->left);
  destroy_expr(root->right);

  free(root->name);
  free(root);
}
