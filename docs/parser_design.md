# Parser Design

## 1. Introduction

The parser is the second phase of the compiler. It receives tokens from the lexical analyzer and checks whether the source program follows the grammar rules of the programming language.

In this project, the parser is implemented using **Bison**. It analyzes the token sequence, detects syntax errors, and constructs an Abstract Syntax Tree (AST).

## 2. Parser Implementation

The parser is implemented in the file:

`src/parser/parser.y`

Bison is used to generate the parser source files:

- `parser.tab.c`
- `parser.tab.h`

The generated parser works together with the Flex-generated lexer.

## 3. Supported Grammar

The parser supports the following language constructs:

| Construct | Description |
|---|---|
| Variable declaration | Declaring `int`, `float`, and `bool` variables |
| Assignment | Assigning values to variables |
| Arithmetic expressions | Addition, subtraction, multiplication, division, modulo |
| Relational expressions | Comparing two expressions |
| Logical expressions | Logical AND, OR, and NOT |
| Print | Displaying an expression |
| If | Conditional execution |
| If-Else | Conditional execution with an alternative branch |
| While | Repeated execution |
| For | Loop with initialization, condition, and update |
| Return | Returning an expression |
| Nested blocks | Grouping statements using braces |

## 4. Grammar Structure

The parser uses grammar rules to define valid program structures.

The following simplified grammar represents the main structure:

```text
program
    : statement_list
    ;

statement_list
    : statement_list statement
    | statement
    | empty
    ;

statement
    : declaration
    | assignment
    | if_statement
    | while_statement
    | for_statement
    | print_statement
    | return_statement
    | block
    ;
```

### 4.1 Variable Declaration

```text
declaration
    : data_type IDENTIFIER ';'
    | data_type IDENTIFIER '=' expression ';'
    ;
```

Supported data types:

```text
int
float
bool
```

### 4.2 Assignment

```text
assignment
    : IDENTIFIER '=' expression ';'
    | IDENTIFIER '++' ';'
    | IDENTIFIER '--' ';'
    ;
```

### 4.3 Conditional Statements

The parser supports both `if` and `if-else` statements.

```text
if_statement
    : IF '(' condition ')' statement
    | IF '(' condition ')' statement ELSE statement
    ;
```

### 4.4 Loop Statements

While loop:

```text
while_statement
    : WHILE '(' condition ')' statement
    ;
```

For loop:

```text
for_statement
    : FOR '(' for_init ';' condition ';' for_update ')' statement
    ;
```

### 4.5 Print Statement

```text
print_statement
    : PRINT expression ';'
    ;
```

### 4.6 Nested Blocks

```text
block
    : '{' statement_list '}'
    ;
```

Nested blocks allow multiple statements to be grouped together.

## 5. Expression Parsing

The parser supports arithmetic, relational, equality, and logical expressions.

Examples:

```c
x + 10
a * b
x > 5
x == y
a && b
x || y
!flag
```

Parentheses can also be used to control expression grouping.

## 6. Operator Precedence and Associativity

Operator precedence determines which operators are evaluated first when an expression contains multiple operators.

The parser defines precedence using Bison declarations:

| Precedence | Operators | Associativity |
|---|---|---|
| Lowest | `||` | Left |
|  | `&&` | Left |
|  | `==`, `!=` | Left |
|  | `>`, `<`, `>=`, `<=` | Left |
|  | `+`, `-` | Left |
|  | `*`, `/`, `%` | Left |
|  | `!` | Right |
| Highest | Unary `-` | Right |

These declarations help Bison resolve expression parsing conflicts.

## 7. Dangling Else Resolution

The parser uses precedence declarations to associate an `else` clause with the nearest unmatched `if`.

The following declarations are used:

```bison
%nonassoc LOWER_THAN_ELSE
%nonassoc ELSE
```

The `if` production without `else` uses:

```bison
%prec LOWER_THAN_ELSE
```

This resolves the dangling-else ambiguity.

## 8. Syntax Error Handling and Recovery

The parser uses the Bison `yyerror()` function to report syntax errors.

Example:

```c
void yyerror(const char *s)
{
    fprintf(stderr,
        "Syntax Error at line %d: %s\n",
        yylineno, s);
}
```

The parser also uses an error recovery production:

```bison
statement_list error SEMICOLON
```

When a syntax error occurs, the parser attempts to recover at the next semicolon and continue parsing subsequent statements.

Example invalid input:

```c
int x = 10
int y = 20;
print x;
```

The first declaration is missing a semicolon. The parser reports a syntax error and attempts to continue processing the remaining statements.

## 9. Abstract Syntax Tree Integration

The parser constructs an Abstract Syntax Tree (AST) using functions provided by the AST module.

The AST represents the structure of the source program without retaining unnecessary syntactic details.

After successful parsing, the AST is passed to the semantic analyzer.

## 10. Testing

The parser was tested with valid and invalid source programs.

### Test 1: Valid Program

Input:

```c
int x = 10;
int y = 20;
print x + y;
```

Expected result:

The parser should accept the program and generate its AST without syntax errors.

### Test 2: Syntax Error

Input:

```c
int x = 10
int y = 20;
print x;
```

Expected result:

The parser should report a syntax error caused by the missing semicolon and attempt error recovery.

### Test 3: Error Recovery

Input:

```c
int a = 10;
int b = ;
int c = 30;
print c;
```

Expected result:

The parser should report the invalid declaration of `b`, recover at the semicolon, and continue processing the declaration of `c` and the print statement.

## 11. Conclusion

The syntax analyzer was implemented successfully using Bison. It supports variable declarations, assignments, expressions, conditional statements, loops, print statements, return statements, and nested blocks.

The parser also provides syntax error reporting, basic error recovery, operator precedence handling, and AST integration.
