# Lexer Design

## 1. Introduction

The lexical analyzer, also known as the lexer, is the first phase of the compiler. Its main responsibility is to read the source code character by character and convert it into meaningful tokens.

In this project, the lexer is implemented using **Flex**. It recognizes keywords, identifiers, literals, operators, delimiters, and comments. It also detects invalid tokens and reports their line numbers.

## 2. Token Categories

The lexer recognizes the following token categories.

### 2.1 Keywords

Keywords are reserved words with predefined meanings in the programming language.

| Keyword | Description |
|---|---|
| `int` | Integer data type |
| `float` | Floating-point data type |
| `bool` | Boolean data type |
| `if` | Conditional statement |
| `else` | Alternative conditional branch |
| `while` | Loop statement |
| `for` | For loop |
| `return` | Return statement |
| `print` | Output statement |

### 2.2 Identifiers

Identifiers are names used for variables and other program elements.

The lexer uses this regular expression:

```lex
[a-zA-Z_][a-zA-Z0-9_]*
```

Examples:

```c
x
total
student_name
_count
```

An identifier must begin with a letter or underscore. The remaining characters may contain letters, digits, or underscores.

### 2.3 Literals

The lexer recognizes the following literals:

| Literal Type | Examples |
|---|---|
| Integer | `10`, `25`, `100` |
| Float | `3.14`, `10.5` |
| Boolean | `true`, `false` |
| String | `"Hello"`, `"Compiler Testing"` |

Regular expressions used for numeric literals:

```lex
INTEGER_PATTERN  [0-9]+
FLOAT_PATTERN    [0-9]+"."[0-9]+
```

The string literal pattern is:

```lex
\"[^\"\n]*\"
```

### 2.4 Operators

The lexer recognizes these operators:

| Category | Operators |
|---|---|
| Arithmetic | `+`, `-`, `*`, `/`, `%` |
| Relational | `>`, `<`, `>=`, `<=` |
| Equality | `==`, `!=` |
| Logical | `&&`, `||`, `!` |
| Assignment | `=` |
| Increment | `++` |
| Decrement | `--` |

### 2.5 Delimiters

The following delimiters are supported:

| Symbol | Purpose |
|---|---|
| `{` | Opening block |
| `}` | Closing block |
| `(` | Opening parenthesis |
| `)` | Closing parenthesis |
| `;` | Statement terminator |

## 3. Regular Expressions

The lexer uses regular expressions to identify different token patterns.

Important patterns from `lexer.l` include:

```lex
ID_PATTERN       [a-zA-Z_][a-zA-Z0-9_]*
INTEGER_PATTERN  [0-9]+
FLOAT_PATTERN    [0-9]+"."[0-9]+
```

These patterns allow the lexer to recognize identifiers, integer literals, and floating-point literals.

## 4. Token Recognition

The lexer follows these steps:

1. Reads the source program as input.
2. Matches the input characters against defined regular-expression rules.
3. Identifies the corresponding token.
4. Returns the token to the Bison parser.
5. Ignores whitespace and comments.
6. Reports invalid characters when no valid rule matches.

For example, consider:

```c
int x = 10;
print x;
```

The lexer identifies the following tokens:

| Source Text | Token Category |
|---|---|
| `int` | Keyword |
| `x` | Identifier |
| `=` | Assignment operator |
| `10` | Integer literal |
| `;` | Delimiter |
| `print` | Keyword |
| `x` | Identifier |
| `;` | Delimiter |

## 5. Comment and Whitespace Handling

The lexer ignores whitespace, including spaces, tabs, and newline characters.

It also ignores single-line and block comments.

Examples:

```c
// This is a single-line comment

/* This is a
   block comment */
```

Comments are not passed to the parser as tokens.

## 6. Lexical Error Handling

The lexer detects invalid characters that do not match any recognized token pattern.

The invalid-token rule in `lexer.l` reports the invalid text and its line number:

```c
fprintf(stderr,
    "Lexical Error: Invalid token '%s' at line %d\n",
    yytext, yylineno);

return INVALID;
```

For example, the following source code contains an invalid character:

```c
int x = 10;
int z = @;
print x;
```

Expected lexical error message:

```text
Lexical Error: Invalid token '@' at line 2
```

The lexer returns the `INVALID` token so that the parser can handle the invalid input.

## 7. Line Number Tracking

The lexer uses the following Flex option:

```lex
%option yylineno
```

This enables automatic line number tracking.

When a lexical error occurs, the current line number is included in the error message. This helps identify the location of invalid characters in the source program.

## 8. Testing

The lexer was tested using valid and invalid source programs.

### Test 1: Valid Tokens

Input:

```c
int x = 10;
float y = 3.14;
bool flag = true;
print x;
```

Expected result:

The lexer should recognize the keywords, identifiers, numeric literals, boolean literal, operators, and delimiters without reporting lexical errors.

### Test 2: Invalid Token

Input:

```c
int x = 10;
int z = @;
print x;
```

Expected result:

```text
Lexical Error: Invalid token '@' at line 2
```

The test confirmed that the lexer can detect invalid characters and report their line numbers.

## 9. Conclusion

The lexical analyzer was successfully implemented using Flex. It recognizes the required language tokens, handles comments and whitespace, and detects invalid characters with line number information.

The generated tokens are passed to the Bison parser for syntax analysis.