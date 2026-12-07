# Formal Grammar Specification

## 1. Introduction

This document describes the formal grammar of our Compiler Construction project. The grammar defines the syntax rules of the programming language accepted by our compiler.

The parser is implemented using GNU Bison and follows a Context-Free Grammar (CFG).

## 2. Program Structure

```text
program
    → statement_list

statement_list
    → ε
    | statement_list statement
    | statement_list error SEMICOLON
```

Here, ε represents an empty statement list. The error production supports basic syntax error recovery.

## 3. Statement Grammar

```text
statement
    → declaration
    | assignment
    | if_statement
    | while_statement
    | for_statement
    | print_statement
    | return_statement
    | block
```

## 4. Variable Declaration

```text
declaration
    → data_type ID SEMICOLON
    | data_type ID ASSIGN expression SEMICOLON

data_type
    → INT
    | FLOAT
    | BOOL
```

Examples:

```c
int x;
float average;
bool status;
int number = 10;
```

## 5. Assignment

```text
assignment
    → ID ASSIGN expression SEMICOLON
    | ID INCREMENT SEMICOLON
    | ID DECREMENT SEMICOLON
```

Examples:

```c
x = 20;
x++;
x--;
```

## 6. If-Else Statement

```text
if_statement
    → IF LPAREN condition RPAREN statement
    | IF LPAREN condition RPAREN statement ELSE statement
```

Example:

```c
if (x > 10) {
    print x;
} else {
    print 0;
}
```

## 7. While Loop

```text
while_statement
    → WHILE LPAREN condition RPAREN statement
```

Example:

```c
while (x < 10) {
    x++;
}
```

## 8. For Loop

```text
for_statement
    → FOR LPAREN for_init SEMICOLON condition SEMICOLON for_update RPAREN statement
```

### For Initialization

```text
for_init
    → ID ASSIGN expression
    | declaration_no_semicolon
    | ε
```

### Declaration Without Semicolon

```text
declaration_no_semicolon
    → data_type ID
    | data_type ID ASSIGN expression
```

### For Update

```text
for_update
    → ID INCREMENT
    | ID DECREMENT
    | ID ASSIGN expression
    | ε
```

Example:

```c
for (int i = 0; i < 10; i++) {
    print i;
}
```

## 9. Print Statement

```text
print_statement
    → PRINT expression SEMICOLON
```

Example:

```c
print x;
print 100;
```

## 10. Return Statement

```text
return_statement
    → RETURN expression SEMICOLON
```

Example:

```c
return result;
```

## 11. Block and Nested Block

```text
block
    → LBRACE statement_list RBRACE
```

A block can contain multiple statements and other nested blocks.

Example:

```c
{
    int x = 10;

    {
        int y = 20;
        print y;
    }

    print x;
}
```

## 12. Condition

```text
condition
    → expression
```

Conditions use the expression grammar, including relational and logical operators.

## 13. Expression Grammar

### Primary Expressions

```text
expression
    → INTEGER
    | FLOAT_NUM
    | STRING
    | TRUE
    | FALSE
    | ID
    | LPAREN expression RPAREN
```

### Arithmetic Expressions

```text
expression
    → expression PLUS expression
    | expression MINUS expression
    | expression MULTIPLY expression
    | expression DIVIDE expression
    | expression MODULO expression
```

### Relational Expressions

```text
expression
    → expression GREATER expression
    | expression LESS expression
    | expression GREATER_EQUAL expression
    | expression LESS_EQUAL expression
    | expression EQUAL expression
    | expression NOT_EQUAL expression
```

### Logical Expressions

```text
expression
    → expression AND expression
    | expression OR expression
    | NOT expression
```

### Unary Expressions

```text
expression
    → MINUS expression
```

## 14. Operator Precedence and Associativity

The parser defines operator precedence using Bison declarations.

From lowest to highest precedence:

| Precedence | Operators | Associativity |
|---|---|---|
| 1 | `||` | Left |
| 2 | `&&` | Left |
| 3 | `==`, `!=` | Left |
| 4 | `>`, `<`, `>=`, `<=` | Left |
| 5 | `+`, `-` | Left |
| 6 | `*`, `/`, `%` | Left |
| 7 | `!` | Right |
| 8 | Unary `-` | Right |

The parser also uses `LOWER_THAN_ELSE` and `ELSE` precedence declarations to resolve the dangling-else ambiguity.

## 15. Syntax Error Recovery

The parser implements basic syntax error recovery using the Bison `error` token.

```text
statement_list
    → statement_list error SEMICOLON
```

When a syntax error occurs, the parser reports the error with its line number, skips the invalid statement until a semicolon is found, and attempts to continue parsing subsequent statements.

## 16. Conclusion

The formal grammar defines the syntax of the programming language supported by our compiler. It includes variable declarations, assignments, conditional statements, loops, nested blocks, print statements, return statements, and arithmetic, relational, and logical expressions.

The grammar is implemented using GNU Bison and is integrated with the Abstract Syntax Tree (AST) module to support further semantic analysis.