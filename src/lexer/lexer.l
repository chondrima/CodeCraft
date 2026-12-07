%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "parser.tab.h"
%}

%option noyywrap
%option yylineno

ID_PATTERN       [a-zA-Z_][a-zA-Z0-9_]*
INTEGER_PATTERN  [0-9]+
FLOAT_PATTERN    [0-9]+"."[0-9]+

%%

"int"       { return INT; }
"float"     { return FLOAT; }
"bool"      { return BOOL; }

"if"        { return IF; }
"else"      { return ELSE; }
"while"     { return WHILE; }
"for"       { return FOR; }
"return"    { return RETURN; }
"print"     { return PRINT; }

"true"      { return TRUE; }
"false"     { return FALSE; }
\"[^\"\n]*\" {
    yylval.str = strdup(yytext);
    return STRING;
}

{FLOAT_PATTERN} {
    yylval.str = strdup(yytext);
    return FLOAT_NUM;
}

{INTEGER_PATTERN} {
    yylval.str = strdup(yytext);
    return INTEGER;
}

"++"        { return INCREMENT; }
"--"        { return DECREMENT; }

{ID_PATTERN} {
    yylval.str = strdup(yytext);
    return ID;
}

"=="        { return EQUAL; }
"!="        { return NOT_EQUAL; }
">="        { return GREATER_EQUAL; }
"<="        { return LESS_EQUAL; }

"+"         { return PLUS; }
"-"         { return MINUS; }
"*"         { return MULTIPLY; }
"/"         { return DIVIDE; }
"%"         { return MODULO; }

"="         { return ASSIGN; }
">"         { return GREATER; }
"<"         { return LESS; }

"&&"        { return AND; }
"||"        { return OR; }
"!"         { return NOT; }

"{"         { return LBRACE; }
"}"         { return RBRACE; }
"("         { return LPAREN; }
")"         { return RPAREN; }
";"         { return SEMICOLON; }

"//".*      { }
"/*"([^*]|\*+[^*/])*\*+"/" { }

[ \t\r\n]+  { }

. {
    fprintf(stderr,
        "Lexical Error: Invalid token '%s' at line %d\n",
        yytext, yylineno);
    return INVALID;
}

%%