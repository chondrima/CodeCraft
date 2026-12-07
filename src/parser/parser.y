%code requires {
    #include "../ast/ast.h"
}

%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../ast/ast.h"
#include "../semantic/semantic.h"
#include "../tac/tac.h"
#include "../interpreter/interpreter.h"

int yylex(void);
void yyerror(const char *s);

extern int yylineno;

ASTNode *root = NULL;
static int syntax_errors = 0;

/* Create Binary Expression Node */
ASTNode *make_binary(const char *op, ASTNode *left, ASTNode *right)
{
    ASTNode *node = ast_create(AST_BINARY, op);

    ast_add_child(node, left);
    ast_add_child(node, right);

    return node;
}

/* Create Unary Expression Node */
ASTNode *make_unary(const char *op, ASTNode *operand)
{
    ASTNode *node = ast_create(AST_UNARY, op);

    ast_add_child(node, operand);

    return node;
}
%}

/* Semantic Value Types */
%union {
    char *str;
    ASTNode *node;
}

/* Tokens */
%token INT FLOAT BOOL
%token IF ELSE WHILE FOR RETURN PRINT
%token TRUE FALSE

%token <str> ID INTEGER FLOAT_NUM STRING

%token PLUS MINUS MULTIPLY DIVIDE MODULO
%token ASSIGN EQUAL NOT_EQUAL
%token GREATER LESS GREATER_EQUAL LESS_EQUAL
%token AND OR NOT
%token INCREMENT DECREMENT

%token LBRACE RBRACE LPAREN RPAREN SEMICOLON
%token INVALID

/* AST Node Types */
%type <node> program
%type <node> main_function
%type <node> statement_list statement
%type <node> declaration assignment
%type <node> if_statement while_statement for_statement
%type <node> print_statement return_statement block
%type <node> expression condition
%type <node> declaration_no_semicolon
%type <node> for_init for_update

%type <str> data_type

/* Operator Precedence */
%left OR
%left AND
%left EQUAL NOT_EQUAL
%left GREATER LESS GREATER_EQUAL LESS_EQUAL
%left PLUS MINUS
%left MULTIPLY DIVIDE MODULO
%right NOT
%right UMINUS

/* Dangling Else */
%nonassoc LOWER_THAN_ELSE
%nonassoc ELSE

%%

/* ================= PROGRAM ================= */

program:
      %empty
      {
          root = ast_create(AST_PROGRAM, NULL);
          $$ = root;
      }
    | main_function
      {
          $$ = $1;
          root = $$;
      }
    | statement_list
      {
          root = ast_create(AST_PROGRAM, NULL);
          ast_add_child(root, $1);
          $$ = root;
      }
    ;

    ;

/* ================= MAIN FUNCTION ================= */

main_function:
      data_type ID LPAREN RPAREN block
      {
          if (strcmp($1, "int") != 0 || strcmp($2, "main") != 0) {
              yyerror("expected int main()");
              free($2);
              ast_free($5);
              YYABORT;
          }

          $$ = ast_create(AST_PROGRAM, "main");
          ast_add_child($$, $5);
          free($2);
      }
    ;

/* ================= STATEMENTS ================= */

statement_list:
      statement
      {
          $$ = ast_create(AST_BLOCK, NULL);
          ast_add_child($$, $1);
      }
    | error SEMICOLON
      {
          $$ = ast_create(AST_BLOCK, NULL);
          yyerrok;
      }
    | statement_list statement
      {
          ast_add_child($1, $2);
          $$ = $1;
      }
    | statement_list error SEMICOLON
      {
          printf("Syntax Error: Invalid statement at line %d\n",
                 yylineno);
          yyerrok;
          $$ = $1;
      }
    ;

statement:

      declaration
      {
          $$ = $1;
      }

    | assignment
      {
          $$ = $1;
      }

    | if_statement
      {
          $$ = $1;
      }

    | while_statement
      {
          $$ = $1;
      }

    | for_statement
      {
          $$ = $1;
      }

    | print_statement
      {
          $$ = $1;
      }

    | return_statement
      {
          $$ = $1;
      }

    | block
      {
          $$ = $1;
      }

    ;

/* ================= DECLARATION ================= */

declaration:

      data_type ID SEMICOLON
      {
          $$ = ast_create(AST_DECLARATION, $1);

          ast_add_child($$,
              ast_create(AST_IDENTIFIER, $2));

          free($2);
      }

    | data_type ID ASSIGN expression SEMICOLON
      {
          $$ = ast_create(AST_DECLARATION, $1);

          ast_add_child($$,
              ast_create(AST_IDENTIFIER, $2));

          ast_add_child($$, $4);

          free($2);
      }

    ;

data_type:

      INT
      {
          $$ = "int";
      }

    | FLOAT
      {
          $$ = "float";
      }

    | BOOL
      {
          $$ = "bool";
      }

    ;

/* ================= ASSIGNMENT ================= */

assignment:

      ID ASSIGN expression SEMICOLON
      {
          $$ = ast_create(AST_ASSIGNMENT, "=");

          ast_add_child($$,
              ast_create(AST_IDENTIFIER, $1));

          ast_add_child($$, $3);

          free($1);
      }

    | ID INCREMENT SEMICOLON
      {
          $$ = make_unary("++",
              ast_create(AST_IDENTIFIER, $1));

          free($1);
      }

    | ID DECREMENT SEMICOLON
      {
          $$ = make_unary("--",
              ast_create(AST_IDENTIFIER, $1));

          free($1);
      }

    ;

/* ================= IF ELSE ================= */

if_statement:

      IF LPAREN condition RPAREN statement
      %prec LOWER_THAN_ELSE
      {
          $$ = ast_create(AST_IF, NULL);

          ast_add_child($$, $3);
          ast_add_child($$, $5);
      }

    | IF LPAREN condition RPAREN statement ELSE statement
      {
          $$ = ast_create(AST_IF, "else");

          ast_add_child($$, $3);
          ast_add_child($$, $5);
          ast_add_child($$, $7);
      }

    ;

/* ================= WHILE ================= */

while_statement:

      WHILE LPAREN condition RPAREN statement
      {
          $$ = ast_create(AST_WHILE, NULL);

          ast_add_child($$, $3);
          ast_add_child($$, $5);
      }

    ;

/* ================= FOR LOOP ================= */

for_statement:

      FOR LPAREN for_init SEMICOLON
      condition SEMICOLON for_update RPAREN statement
      {
          $$ = ast_create(AST_FOR, NULL);

          /*
             Child 0 = Initialization
             Child 1 = Condition
             Child 2 = Update
             Child 3 = Body
          */

          ast_add_child($$, $3);
          ast_add_child($$, $5);
          ast_add_child($$, $7);
          ast_add_child($$, $9);
      }

    ;

for_init:

      ID ASSIGN expression
      {
          $$ = ast_create(AST_ASSIGNMENT, "=");

          ast_add_child($$,
              ast_create(AST_IDENTIFIER, $1));

          ast_add_child($$, $3);

          free($1);
      }

    | declaration_no_semicolon
      {
          $$ = $1;
      }

    | /* Empty */
      {
          $$ = ast_create(AST_BLOCK, "__EMPTY_FOR_INIT__");
      }

    ;

declaration_no_semicolon:

      data_type ID
      {
          $$ = ast_create(AST_DECLARATION, $1);

          ast_add_child($$,
              ast_create(AST_IDENTIFIER, $2));

          free($2);
      }

    | data_type ID ASSIGN expression
      {
          $$ = ast_create(AST_DECLARATION, $1);

          ast_add_child($$,
              ast_create(AST_IDENTIFIER, $2));

          ast_add_child($$, $4);

          free($2);
      }

    ;

for_update:

      ID INCREMENT
      {
          $$ = make_unary("++",
              ast_create(AST_IDENTIFIER, $1));

          free($1);
      }

    | ID DECREMENT
      {
          $$ = make_unary("--",
              ast_create(AST_IDENTIFIER, $1));

          free($1);
      }

    | ID ASSIGN expression
      {
          $$ = ast_create(AST_ASSIGNMENT, "=");

          ast_add_child($$,
              ast_create(AST_IDENTIFIER, $1));

          ast_add_child($$, $3);

          free($1);
      }

    | /* Empty */
      {
          $$ = ast_create(AST_BLOCK, "__EMPTY_FOR_UPDATE__");
      }

    ;

/* ================= RETURN ================= */

return_statement:

      RETURN expression SEMICOLON
      {
          $$ = ast_create(AST_RETURN, NULL);

          ast_add_child($$, $2);
      }

    ;

/* ================= PRINT ================= */

print_statement:

      PRINT expression SEMICOLON
      {
          $$ = ast_create(AST_PRINT, NULL);

          ast_add_child($$, $2);
      }

    ;

/* ================= BLOCK ================= */

block:
      LBRACE RBRACE
      {
          $$ = ast_create(AST_BLOCK, NULL);
      }
    | LBRACE statement_list RBRACE
      {
          $$ = $2;
      }
    ;

/* ================= CONDITIONS ================= */

condition:

      expression
      {
          $$ = $1;
      }

    ;

/* ================= EXPRESSIONS ================= */

expression:

      INTEGER
      {
          $$ = ast_create(AST_INTEGER, $1);

          free($1);
      }

    | FLOAT_NUM
      {
          $$ = ast_create(AST_FLOAT, $1);

          free($1);
      }

    | STRING
      {
          $$ = ast_create(AST_STRING, $1);

          free($1);
      }

    | TRUE
      {
          $$ = ast_create(AST_BOOLEAN, "true");
      }

    | FALSE
      {
          $$ = ast_create(AST_BOOLEAN, "false");
      }

    | ID
      {
          $$ = ast_create(AST_IDENTIFIER, $1);

          free($1);
      }

    | LPAREN expression RPAREN
      {
          $$ = $2;
      }

    | expression PLUS expression
      {
          $$ = make_binary("+", $1, $3);
      }

    | expression MINUS expression
      {
          $$ = make_binary("-", $1, $3);
      }

    | expression MULTIPLY expression
      {
          $$ = make_binary("*", $1, $3);
      }

    | expression DIVIDE expression
      {
          $$ = make_binary("/", $1, $3);
      }

    | expression MODULO expression
      {
          $$ = make_binary("%", $1, $3);
      }

    | expression GREATER expression
      {
          $$ = make_binary(">", $1, $3);
      }

    | expression LESS expression
      {
          $$ = make_binary("<", $1, $3);
      }

    | expression GREATER_EQUAL expression
      {
          $$ = make_binary(">=", $1, $3);
      }

    | expression LESS_EQUAL expression
      {
          $$ = make_binary("<=", $1, $3);
      }

    | expression EQUAL expression
      {
          $$ = make_binary("==", $1, $3);
      }

    | expression NOT_EQUAL expression
      {
          $$ = make_binary("!=", $1, $3);
      }

    | expression AND expression
      {
          $$ = make_binary("&&", $1, $3);
      }

    | expression OR expression
      {
          $$ = make_binary("||", $1, $3);
      }

    | NOT expression
      {
          $$ = make_unary("!", $2);
      }

    | MINUS expression %prec UMINUS
      {
          $$ = make_unary("-", $2);
      }

    ;

%%

/* ================= ERROR HANDLING ================= */

void yyerror(const char *s)
{
    ++syntax_errors;
    fprintf(stderr,
        "Syntax Error at line %d: %s\n",
        yylineno, s);
}

/* ================= MAIN FUNCTION ================= */

int main(void)
{
    printf("Enter source code:\n");

    if (yyparse() != 0 || syntax_errors > 0) {
        fprintf(stderr, "Parsing failed!\n");
        ast_free(root);
        return EXIT_FAILURE;
    }

    printf("\nParsing completed successfully!\n");
    printf("\nGenerated AST:\n");
    ast_print(root, 0);

    printf("\nStarting Semantic Analysis...\n");
    if (!semantic_analyze(root)) {
        ast_free(root);
        return EXIT_FAILURE;
    }

    printf("\nGenerating Three Address Code...\n");
    generate_tac(root);

    printf("\nExecuting Program...\n");
    execute_program(root);

    ast_free(root);
    return EXIT_SUCCESS;
}
