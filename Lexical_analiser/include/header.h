#ifndef HEADER_H
#define HEADER_H

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

typedef enum 
{
    SUCCESS = 0 ,
    FAILURE = 1 
}Status;

typedef enum 
{
    char_ch = 100 ,
    num_ch , 
    special_ch  ,
    nop_ch 
}Ch_type ;

extern FILE * fptr ;

// static bcz if just global in linker stage it will be treated as redefination and its not allowed

static char word[30] ;
//static char sentence[200] ; 

static char * res_keyword_data[] = { "const" , "volatile" , "extern" , "FILE" , "auto" , "register" , "static" , "signed" , "unsigned" , "short" , "long" , "double" , "char" , "int" , "float" ,"struct" , "union" , "enum" , "void" , "typdef" , NULL } ;
static char * res_keyword_non_data[] = { "goto" , "return" , "continue" , "break", "if" , "else" , "for" , "while" , "do" , "switch" , "case" , "default" , "sizeof" , "NULL" , NULL } ;

//static char * operators[] = { "/" , "+" , "++" , "-" , "--" , "->" , "%" , "==" , "<" , "<=" , "<<" , ">" , ">=" , ">>" , "~" , "&" , "&&" , "," , "!" , "!=" , "^" , "|" , "||" } ;

//static char symbols[] = { '(' , ')' , '{' , '}' , ':' } ;

Status validation( int argc , char ** argv );

Ch_type check_ch( char ch );

void check_num_or_var( char ch ) ;

void check_var_or_keyword( char ch ) ;

void check_special_chars( char ch ) ;

void check_ch33( );

void check_ch34( );

void check_ch35( );

void check_ch38( );

void check_ch39( );

void check_ch42( );

void check_ch43( );

void check_ch45( );

void check_ch47( );

void check_ch60( );

void check_ch61( );

void check_ch62( );

void check_ch124( );

#endif





