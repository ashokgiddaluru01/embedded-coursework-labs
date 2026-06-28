#include <stdio.h>
#include <string.h>
#include "s2html_event.h"
#include <ctype.h>

#define SIZE_OF_SYMBOLS (sizeof(symbols))
#define SIZE_OF_OPERATORS (sizeof(operators))
#define WORD_BUFF_SIZE	100

/********** Internal states and event of parser **********/
typedef enum
{
    PSTATE_IDLE,
    PSTATE_PREPROCESSOR_DIRECTIVE,
    PSTATE_SUB_PREPROCESSOR_MAIN,
    PSTATE_SUB_PREPROCESSOR_RESERVE_KEYWORD,
    PSTATE_SUB_PREPROCESSOR_ASCII_CHAR,
    PSTATE_HEADER_FILE,
    PSTATE_RESERVE_KEYWORD,
    PSTATE_NUMERIC_CONSTANT,
    PSTATE_STRING,
    PSTATE_SINGLE_LINE_COMMENT,
    PSTATE_MULTI_LINE_COMMENT,
    PSTATE_ASCII_CHAR ,
    PSTATE_REGULAR_EXP 
}pstate_e;

typedef enum 
{
    char_ch = 100 ,
    num_ch , 
    special_ch  ,
    nop_ch 
}Ch_type ;

/********** global variables **********/

/* parser state variable */
static pstate_e state = PSTATE_IDLE;

/* sub state is used only in preprocessor state */
static pstate_e state_sub = PSTATE_SUB_PREPROCESSOR_MAIN;

/* event variable to store event and related properties */
static pevent_t pevent_data;
static int event_data_idx=0;

static char word[WORD_BUFF_SIZE];
static int word_idx=0;


static char* res_kwords_data[] = {"const", "volatile", "extern", "auto", "register",
    "static", "signed", "unsigned", "short", "long", 
    "double", "char", "int", "float", "struct", "FILE" , 
    "union", "enum", "void", "typedef", NULL
};

static char* res_kwords_non_data[] = {"goto", "return", "continue", "break", 
    "if", "else", "for", "while", "do",  
    "switch", "case", "default","sizeof", NULL 
};

static char operators[] = {'/', '+', '*', '-', '%', '=', '<', '>', '~', '&', ',', '!', '^', '|'};
static char symbols[] = {'(', ')', '{', '[', ':'};

/********** state handlers **********/
pevent_t * pstate_idle_handler(FILE *fd, int ch);
pevent_t * pstate_single_line_comment_handler(FILE *fd, int ch);
pevent_t * pstate_multi_line_comment_handler(FILE *fd, int ch);
pevent_t * pstate_numeric_constant_handler(FILE *fd, int ch);
pevent_t * pstate_string_handler(FILE *fd, int ch);
pevent_t * pstate_header_file_handler(FILE *fd, int ch);
pevent_t * pstate_ascii_char_handler(FILE *fd, int ch);
pevent_t * pstate_reserve_keyword_handler(FILE *fd, int ch);
pevent_t * pstate_preprocessor_directive_handler(FILE *fd, int ch);
pevent_t * pstate_regular_exp(FILE *fd, int ch);

/********** Utility functions **********/

/* function to check if given word is reserved key word */
static int is_reserved_keyword(char *word)
{   
    int idx = 0;

    /* search for data type reserved keyword */
    while(*res_kwords_data[idx])
    {
	if(strcmp(res_kwords_data[idx++], word) == 0)
	    return RES_KEYWORD_DATA;
    }

    idx = 0; // reset index
    /* search for non data type reserved key word */
    while(*res_kwords_non_data[idx])
    {
	if(strcmp(res_kwords_non_data[idx++], word) == 0)
	    return RES_KEYWORD_NON_DATA;
    }

    return 0; // word did not match, return false
}

/* function to check symbols */
static int is_symbol(char c)
{
    int idx;
    for(idx = 0; idx < SIZE_OF_SYMBOLS; idx++)
    {
	if(symbols[idx] == c)
	    return 1;
    }

    return 0;
}

/* function to check operator */
static int is_operator(char c)
{
    int idx;
    for(idx = 0; idx < SIZE_OF_OPERATORS; idx++)
    {
	if(operators[idx] == c)
	    return 1;
    }

    return 0;
}

/* to set parser event */
static void set_parser_event(pstate_e s, pevent_e e)
{
    pevent_data.data[event_data_idx] = '\0';
    pevent_data.length = event_data_idx;
    event_data_idx = 0;
    state = s;
    pevent_data.type = e;
}


/************ Event functions **********/

/* This function parses the source file and generate 
 * event based on parsed characters and string
 */
pevent_t *get_parser_event(FILE *fd)
{
    int ch, pre_ch;
    pevent_t *evptr = NULL;
    /* Read char by char */
    while( ( ch = fgetc( fd )) !=EOF )
    {
#ifdef DEBUG
	//	putchar(ch);
#endif
	switch(state)
	{
	    case PSTATE_IDLE :
		if((evptr = pstate_idle_handler(fd, ch)) != NULL)
		    return evptr;
		break;
	    case PSTATE_SINGLE_LINE_COMMENT :
		if((evptr = pstate_single_line_comment_handler(fd, ch)) != NULL)
		    return evptr;
		break;
	    case PSTATE_MULTI_LINE_COMMENT :
		if((evptr = pstate_multi_line_comment_handler(fd, ch)) != NULL)
		    return evptr;
		break;
	    case PSTATE_PREPROCESSOR_DIRECTIVE :
		if((evptr = pstate_preprocessor_directive_handler(fd, ch)) != NULL)
		    return evptr;
		break;
	    case PSTATE_RESERVE_KEYWORD :
		if((evptr = pstate_reserve_keyword_handler(fd, ch)) != NULL)
		    return evptr;
		break;
	    case PSTATE_NUMERIC_CONSTANT :
		if((evptr = pstate_numeric_constant_handler(fd, ch)) != NULL)
		    return evptr;
		break;
	    case PSTATE_STRING :
		if((evptr = pstate_string_handler(fd, ch)) != NULL)
		    return evptr;
		break;
	    case PSTATE_HEADER_FILE :
		if((evptr = pstate_header_file_handler(fd, ch)) != NULL)
		    return evptr;
		break;
	    case PSTATE_ASCII_CHAR :
		if((evptr = pstate_ascii_char_handler(fd, ch)) != NULL)
		    return evptr;
		break;
	    case PSTATE_REGULAR_EXP :
		if((evptr = pstate_regular_exp(fd, ch)) != NULL)
		    return evptr;
		break;
	    default : 
		printf("unknown state\n");
		state = PSTATE_IDLE;
		break;
	}
    }

    /* end of file is reached, move back to idle state and set EOF event */
    set_parser_event(PSTATE_IDLE, PEVENT_EOF);

    return &pevent_data; // return final event
}


/********** IDLE state Handler **********
 * Idle state handler identifies
 ****************************************/

pevent_t * pstate_idle_handler(FILE *fd, int ch)
{
    int pre_ch;
    switch(ch)
    {
	case '\'' : // begining of ASCII char 
	    fseek( fd , -1 , SEEK_CUR ) ;
	    state = PSTATE_ASCII_CHAR ;
	    break;
	case '/' :
	    pre_ch = ch;
	    if((ch = fgetc(fd)) == '*') // multi line comment
	    {
		if(event_data_idx) // we have regular exp in buffer first process that
		{
		    fseek(fd, -2L, SEEK_CUR); // unget chars
		    set_parser_event(PSTATE_IDLE, PEVENT_REGULAR_EXP);
		    return &pevent_data;
		}
		else //	multi line comment begin 
		{
#ifdef DEBUG	
		    printf("Multi line comment Begin : /*\n");
#endif
		    state = PSTATE_MULTI_LINE_COMMENT;
		    pevent_data.data[event_data_idx++] = pre_ch;
		    pevent_data.data[event_data_idx++] = ch;
		}
	    }
	    else if(ch == '/') // single line comment
	    {
		if(event_data_idx) // we have regular exp in buffer first process that
		{
		    fseek(fd, -2L, SEEK_CUR); // unget chars
		    set_parser_event(PSTATE_IDLE, PEVENT_REGULAR_EXP);
		    return &pevent_data;
		}
		else //	single line comment begin
		{
#ifdef DEBUG	
		    printf("Single line comment Begin : //\n");
#endif
		    state = PSTATE_SINGLE_LINE_COMMENT;
		    pevent_data.data[event_data_idx++] = pre_ch;
		    pevent_data.data[event_data_idx++] = ch;
		}
	    }
	    else // it is regular exp
	    {
		fseek(fd, -2L, SEEK_CUR); // unget chars
		state = PSTATE_REGULAR_EXP ; 
	    }
	    break;
	case '#' : 
	    fseek( fd , -1 , SEEK_CUR ) ;
	    state = PSTATE_PREPROCESSOR_DIRECTIVE ;
	    break;
	case '\"' :
	    fseek( fd , -1 , SEEK_CUR ) ;
	    state = PSTATE_STRING;
	    break;
	case '0' ... '9' : // detect numeric constant
	    fseek( fd , -1 , SEEK_CUR ) ;
	    state = PSTATE_NUMERIC_CONSTANT ;
	    break;
	case 'a' ... 'z' : // could be reserved key word
	case 'A' ... 'Z' :
	case '_' :
	    fseek( fd , -1 , SEEK_CUR ) ;
	    state = PSTATE_RESERVE_KEYWORD ; 
	    break ; 
	default : // Assuming common text starts by default.
	    fseek( fd , -1 , SEEK_CUR ) ;
	    state = PSTATE_REGULAR_EXP ;
	    break;
    }
    return NULL;
}

pevent_t * pstate_preprocessor_directive_handler(FILE *fd, int ch)
{
    if( ch == '#' )
    {
	pevent_data.data[event_data_idx++] = ch;

	while( ( ch = fgetc( fd ) ) != '\n' && ch != '\t' && ch != ' ' && ch != EOF)
	    pevent_data.data[event_data_idx++] = ch;

	pevent_data.data[event_data_idx++] = '\0' ;
	fseek( fd , -1 , SEEK_CUR );

	char * buf[] = { "#include" , "#define" , "#endif" , "#if" , "#ifdef" , "#else" , NULL } ;

	if( strcmp( buf[0] , pevent_data.data ) == 0 )
	{
	    set_parser_event(PSTATE_PREPROCESSOR_DIRECTIVE , PEVENT_PREPROCESSOR_DIRECTIVE );
	    return &pevent_data;
	}

	int i = 1 ; 
	while( buf[i] != NULL )
	{
	    if( strcmp( buf[i] , pevent_data.data ) == 0 )
	    {
		if( ch != '\n' )
		{
		    event_data_idx-- ;		    

		    while( ( ch = fgetc( fd ) ) != '\n' )
			pevent_data.data[event_data_idx++] = ch;

		}
		set_parser_event(PSTATE_IDLE, PEVENT_PREPROCESSOR_DIRECTIVE );
		return &pevent_data;
	    }
	    i++ ;
	}	
	event_data_idx-- ;		    
	set_parser_event(PSTATE_IDLE, PEVENT_REGULAR_EXP );
	return &pevent_data;
    }
    if( ch == '<' || ch == '\"' )
    {
	fseek( fd , -1 , SEEK_CUR ) ;
	state = PSTATE_HEADER_FILE ;
    }
    else if( ch == ' ' || ch == '\t' )
    {
	pevent_data.data[event_data_idx++] = ch  ;
	while( ( ch = fgetc( fd ) ) == '\n' || ch == ' ' || ch == '\t' || ch == EOF )
	    pevent_data.data[event_data_idx++] = ch  ;


	fseek( fd , -1 , SEEK_CUR ) ;
	if( ch == '<' || ch == '\"' )
	{
	    set_parser_event( PSTATE_HEADER_FILE , PEVENT_REGULAR_EXP );
	    return &pevent_data;
	}
	else
	{
	    fseek( fd , -1 , SEEK_CUR ) ;
	    set_parser_event(PSTATE_IDLE, PEVENT_REGULAR_EXP );
	    return &pevent_data;
	}
    }
    else
    {
	fseek( fd , -1 , SEEK_CUR ) ;
	state = PSTATE_IDLE ;
    }

    return NULL ;

}

pevent_t * pstate_header_file_handler(FILE *fd, int ch)
{

    if( ch == '\"' )
    {
	pevent_data.data[event_data_idx++] = ch  ;
	while( ( ch = fgetc( fd ) ) != EOF  )
	{
	    if( ch == '\n' || ch == '\"' || ch == '\t' || ch == ' ' )
		break ;
	    pevent_data.data[event_data_idx++] = ch  ;
	}

	if( ch == '\"' )
	{
	    pevent_data.data[event_data_idx++] = ch  ;

	    pevent_data.property = USER_HEADER_FILE ;
	    set_parser_event(PSTATE_IDLE, PEVENT_HEADER_FILE );
	    return &pevent_data;
	}
	else
	{
	    pevent_data.data[event_data_idx++] = ch  ;
	    set_parser_event(PSTATE_IDLE, PEVENT_REGULAR_EXP );
	    return &pevent_data;
	}
    }
    else
    {
	pevent_data.data[event_data_idx++] = '&'  ;
	pevent_data.data[event_data_idx++] = 'l'  ;
	pevent_data.data[event_data_idx++] = 't'  ;
	pevent_data.data[event_data_idx++] = ';'  ;
	while( ( ch = fgetc( fd ) ) != EOF  )
	{
	    if( ch  == '\n' || ch == '>' || ch == '\t' || ch == ' ' )
		break ;

	    pevent_data.data[event_data_idx++] = ch  ;
	}


	if( ch == '>' )
	{
	    pevent_data.data[event_data_idx++] = '&'  ;
	    pevent_data.data[event_data_idx++] = 'g'  ;
	    pevent_data.data[event_data_idx++] = 't'  ;
	    pevent_data.data[event_data_idx++] = ';'  ;
	    pevent_data.property = STD_HEADER_FILE ;
	    set_parser_event(PSTATE_IDLE, PEVENT_HEADER_FILE );
	    return &pevent_data;
	}
	else
	{
	    pevent_data.data[event_data_idx++] = ch  ;
	    set_parser_event(PSTATE_IDLE, PEVENT_REGULAR_EXP );
	    return &pevent_data;
	}
    }
    return NULL ;

    /* write a switch case here to store header file name
     * return event data at the end of event
     * else return NULL
     */
}
pevent_t * pstate_reserve_keyword_handler(FILE *fd, int ch)
{
    pevent_data.data[event_data_idx++] = ch;

    while( ( ch = fgetc( fd ) ) != EOF   )
    {
	if( isalnum( ch ) || ch == '_' )
	    pevent_data.data[event_data_idx++] = ch;
	else
	{
	    fseek( fd , -1 , SEEK_CUR ) ;
	    break ;
	}
    }

    pevent_data.data[event_data_idx++] = 0 ;
    event_data_idx-- ;

    int i = 0 ;
    while( res_kwords_data[i] != NULL ) 
    {
	if( strcmp( res_kwords_data[i] , pevent_data.data ) == 0  )
	{

	    pevent_data.property = RES_KEYWORD_DATA ;
	    set_parser_event(PSTATE_IDLE, PEVENT_RESERVE_KEYWORD );
	    return &pevent_data;
	}

	i++ ;
    }

    i = 0 ;
    while( res_kwords_non_data[i] != NULL ) 
    {
	if( strcmp( res_kwords_non_data[i] , pevent_data.data ) == 0  )
	{

	    pevent_data.property = RES_KEYWORD_NON_DATA ;
	    set_parser_event(PSTATE_IDLE, PEVENT_RESERVE_KEYWORD );
	    return &pevent_data;
	}

	i++ ;
    }
    set_parser_event(PSTATE_IDLE, PEVENT_REGULAR_EXP );
    return &pevent_data;

    /* write a switch case here to store words
     * return event data at the end of event
     * else return NULL
     */
}

Ch_type check_ch( char ch ) 
{
    if( isalpha( ch ) || ch == '_' )
	return char_ch ;
    else if( isdigit( ch ) ) 
	return num_ch ;
    else if( ( ch >= 33 && ch <= 47 ) || ( ch >= 58 && ch <= 64 ) || ( ch >= 91 && ch <= 96 ) || ( ch >= 123 && ch <= 126 ) )
	return special_ch ;
    else
	return nop_ch ;
}

pevent_t * pstate_numeric_constant_handler(FILE *fd, int ch)
{
    pevent_data.data[event_data_idx++] = ch;

    char alph_count = 0 ;
    char float_point = 0 ;

    while( ( ch = fgetc( fd ) ) != EOF )
    {

	if( check_ch( ch ) == char_ch ) 
	    alph_count++ ;

	if( check_ch( ch ) == special_ch )
	{
	    if( ch != '.' )
	    {
		fseek( fd , -1 , SEEK_CUR );
		pevent_data.data[event_data_idx++] = 0 ;
		event_data_idx-- ;
		break ;
	    }
	    else
		float_point++ ;
	}

	if( ch == '\n' || ch == '\t' || ch == ' ' )
	{
	    fseek( fd , -1 , SEEK_CUR );
	    pevent_data.data[event_data_idx++] = 0 ;
	    event_data_idx-- ;
	    break ;
	}

	pevent_data.data[event_data_idx++] = ch ;
    }	

    // validating
    if( alph_count == 0 && float_point == 0 )  
    {
	if ( pevent_data.data[0] == '0' )
	{
	    int i = 1 ;
	    while( ( ch = pevent_data.data[i] ) != 0 )
	    {
		if( !( ch >= '0' && ch <= '7' ) )
		{
		    set_parser_event(PSTATE_IDLE, PEVENT_REGULAR_EXP );
		    return &pevent_data;
		}
		i++ ;
	    }
	    if( pevent_data.data[1] != '0' )
	    {
		set_parser_event(PSTATE_IDLE, PEVENT_NUMERIC_CONSTANT );
		return &pevent_data;
	    }
	    else
	    {
		set_parser_event(PSTATE_IDLE, PEVENT_REGULAR_EXP );
		return &pevent_data;
	    }
	}
	else if( pevent_data.data[0] == '0' && pevent_data.data[1] == 0 )
	{
	    set_parser_event(PSTATE_IDLE, PEVENT_REGULAR_EXP );
	    return &pevent_data;
	}
	else    
	{
	    set_parser_event(PSTATE_IDLE, PEVENT_NUMERIC_CONSTANT );
	    return &pevent_data;
	}
    }
    else if( alph_count == 0 && float_point == 1 )
    {
	set_parser_event(PSTATE_IDLE, PEVENT_NUMERIC_CONSTANT );
	return &pevent_data;
    }
    else if( alph_count == 1 && float_point == 1 )
    {
	int i = 0 ;
	char ch1 , ch2 ;
	while( ( ch1 = pevent_data.data[i] ) != 0 )
	{
	    ch2 = ch1 ;
	    i++ ;
	}
	if( ch2 == 'f' || ch2 == 'F'  )
	{
	    set_parser_event(PSTATE_IDLE, PEVENT_NUMERIC_CONSTANT );
	    return &pevent_data;
	}
	else
	{
	    set_parser_event(PSTATE_IDLE, PEVENT_REGULAR_EXP );
	    return &pevent_data;
	}
    }
    else if( float_point == 0 && pevent_data.data[0] == '0' )
    {
	int i ;
	if( pevent_data.data[1] == 'b' )
	{
	    i = 2 ;
	    while( ( ch = pevent_data.data[i] ) != 0 ) 
	    {
		if( ! (ch == '0' || ch == '1') ) 
		{
		    set_parser_event(PSTATE_IDLE, PEVENT_REGULAR_EXP );
		    return &pevent_data;
		}
		i++ ;
	    }
	    set_parser_event(PSTATE_IDLE, PEVENT_NUMERIC_CONSTANT );
	    return &pevent_data;
	}
	else if( pevent_data.data[1] == 'x' )
	{
	    i = 2 ;
	    while( ( ch = pevent_data.data[i] ) != 0 )
	    {
		if( !( ( ch >= 'A' && ch <= 'F' ) || ( ch >= 'a' && ch <= 'f' ) || ( ch >= '0' && ch <= '9' ) ) )
		{
		    set_parser_event(PSTATE_IDLE, PEVENT_REGULAR_EXP );
		    return &pevent_data;
		}
		i++ ;
	    }

	    if( pevent_data.data[2] != '0' )
	    {
		set_parser_event(PSTATE_IDLE, PEVENT_NUMERIC_CONSTANT );
		return &pevent_data;
	    }
	    else
	    {
		set_parser_event(PSTATE_IDLE, PEVENT_REGULAR_EXP );
		return &pevent_data;
	    }
	}
    }	
    else
    {
	set_parser_event(PSTATE_IDLE, PEVENT_REGULAR_EXP );
	return &pevent_data;
    }


    /* write a switch case here to store digits
     * return event data at the end of event
     * else return NULL
     */
}
pevent_t * pstate_string_handler(FILE *fd, int ch)
{
    pevent_data.data[event_data_idx++]=ch;

    while ( (ch = fgetc( fd ) ) != EOF )
    {
	if( ch == '\"' || ch == '\n' )
	{
	    if( ch == '\n' || pevent_data.data[event_data_idx -1 ] != '\\'  )
		break ;
	}
	if( ch == '<' )
	{
	    pevent_data.data[event_data_idx++] = '&'  ;
	    pevent_data.data[event_data_idx++] = 'l'  ;
	    pevent_data.data[event_data_idx++] = 't'  ;
	    pevent_data.data[event_data_idx++] = ';'  ;
	}
	else if ( ch == '>' )
	{
	    pevent_data.data[event_data_idx++] = '&'  ;
	    pevent_data.data[event_data_idx++] = 'g'  ;
	    pevent_data.data[event_data_idx++] = 't'  ;
	    pevent_data.data[event_data_idx++] = ';'  ;
	}
	else
	    pevent_data.data[event_data_idx++] = ch;
    }

    if( ch == '\n' )
	fseek( fd , -1 , SEEK_CUR ) ;
    else if( ch == '\"' )
	pevent_data.data[event_data_idx++]=ch;

    set_parser_event(PSTATE_IDLE, PEVENT_STRING);
    return &pevent_data;
}

pevent_t * pstate_single_line_comment_handler(FILE *fd, int ch)
{
    int pre_ch;
    switch(ch)
    {
	case '\n' : /* single line comment ends here */
#ifdef DEBUG	
	    printf("\nSingle line comment end\n");
#endif
	    pre_ch = ch;
	    pevent_data.data[event_data_idx++] = ch;
	    set_parser_event(PSTATE_IDLE, PEVENT_SINGLE_LINE_COMMENT);
	    return &pevent_data;
	default :  // collect single line comment chars
	    if( ch == '<' )
	    {
		pevent_data.data[event_data_idx++] = '&'  ;
		pevent_data.data[event_data_idx++] = 'l'  ;
		pevent_data.data[event_data_idx++] = 't'  ;
		pevent_data.data[event_data_idx++] = ';'  ;
	    }
	    else if ( ch == '>' )
	    {
		pevent_data.data[event_data_idx++] = '&'  ;
		pevent_data.data[event_data_idx++] = 'g'  ;
		pevent_data.data[event_data_idx++] = 't'  ;
		pevent_data.data[event_data_idx++] = ';'  ;
	    }
	    else
		pevent_data.data[event_data_idx++] = ch;
	    break;
    }

    return NULL;
}

pevent_t * pstate_multi_line_comment_handler(FILE *fd, int ch)
{
    int pre_ch;
    switch(ch)
    {
	case '*' : /* comment might end here */
	    pre_ch = ch;
	    pevent_data.data[event_data_idx++] = ch;
	    if((ch = fgetc(fd)) == '/')
	    {
#ifdef DEBUG	
		printf("\nMulti line comment End : */\n");
#endif
		pre_ch = ch;
		pevent_data.data[event_data_idx++] = ch;
		set_parser_event(PSTATE_IDLE, PEVENT_MULTI_LINE_COMMENT);
		return &pevent_data;
	    }
	    else // multi line comment string still continued
	    {
		pevent_data.data[event_data_idx++] = ch;
	    }
	    break;
	case '/' :
	    /* go back by two steps and read previous char */
	    fseek(fd, -2L, SEEK_CUR); // move two steps back
	    pre_ch = fgetc(fd); // read a char
	    fgetc(fd); // to come back to current offset

	    pevent_data.data[event_data_idx++] = ch;
	    if(pre_ch == '*')
	    {
		set_parser_event(PSTATE_IDLE, PEVENT_MULTI_LINE_COMMENT);
		return &pevent_data;
	    }
	    break;
	default :  // collect multi-line comment chars
	    if( ch == '<' )
	    {
		pevent_data.data[event_data_idx++] = '&'  ;
		pevent_data.data[event_data_idx++] = 'l'  ;
		pevent_data.data[event_data_idx++] = 't'  ;
		pevent_data.data[event_data_idx++] = ';'  ;
	    }
	    else if ( ch == '>' )
	    {
		pevent_data.data[event_data_idx++] = '&'  ;
		pevent_data.data[event_data_idx++] = 'g'  ;
		pevent_data.data[event_data_idx++] = 't'  ;
		pevent_data.data[event_data_idx++] = ';'  ;
	    }
	    else
		pevent_data.data[event_data_idx++] = ch;
	    break;
    }

    return NULL;
}

pevent_t * pstate_ascii_char_handler(FILE *fd, int ch)
{
    pevent_data.data[event_data_idx++] = ch;
    pevent_data.data[event_data_idx++] = fgetc( fd );

    if( pevent_data.data[1] == '\'' )
    {
	set_parser_event(PSTATE_IDLE, PEVENT_REGULAR_EXP );
	return &pevent_data;
    }
    else if( pevent_data.data[1] == '\\' )
    {
	int i = 3 ;
	while( ( ch = fgetc( fd ) ) != EOF  )
	{
	    if( ch == '\n' || ch == '\t' || ch == ' ' || ch == '\'' )
		break ;

	    if( ch == '<' )
	    {
		pevent_data.data[event_data_idx++] = '&'  ;
		pevent_data.data[event_data_idx++] = 'l'  ;
		pevent_data.data[event_data_idx++] = 't'  ;
		pevent_data.data[event_data_idx++] = ';'  ;
	    }
	    else if ( ch == '>' )
	    {
		pevent_data.data[event_data_idx++] = '&'  ;
		pevent_data.data[event_data_idx++] = 'g'  ;
		pevent_data.data[event_data_idx++] = 't'  ;
		pevent_data.data[event_data_idx++] = ';'  ;
	    }
	    else
		pevent_data.data[event_data_idx++] = ch;
	}
	if( ch != '\'' )
	    fseek( fd , -1 , SEEK_CUR );
	else
	    pevent_data.data[event_data_idx++] = ch  ;

	if( pevent_data.data[3] != '\'' )
	{
	    set_parser_event(PSTATE_IDLE, PEVENT_REGULAR_EXP );
	    return &pevent_data;
	}
	else
	{
	    set_parser_event(PSTATE_IDLE, PEVENT_ASCII_CHAR );
	    return &pevent_data;
	}
    }
    else
    {
	int i = 3 ;
	char lt_gt_flag = 0 ;
	while( ( ch = fgetc( fd ) ) != EOF )
	{ 
	    if( ch == '\n' || ch == '\t' || ch == ' ' || ch == '\'' )
		break ;

	    if( ch == '<' )
	    {
		pevent_data.data[event_data_idx++] = '&'  ;
		pevent_data.data[event_data_idx++] = 'l'  ;
		pevent_data.data[event_data_idx++] = 't'  ;
		pevent_data.data[event_data_idx++] = ';'  ;
		lt_gt_flag = 1 ;
	    }
	    else if ( ch == '>' )
	    {
		pevent_data.data[event_data_idx++] = '&'  ;
		pevent_data.data[event_data_idx++] = 'g'  ;
		pevent_data.data[event_data_idx++] = 't'  ;
		pevent_data.data[event_data_idx++] = ';'  ;
		lt_gt_flag = 1 ;
	    }
	    else
		pevent_data.data[event_data_idx++] = ch;
	}
	if( ch != '\'' )
	    fseek( fd , -1 , SEEK_CUR );
	else
	    pevent_data.data[event_data_idx++] = ch  ;


	if( lt_gt_flag == 1 ) 
	{
	    if( pevent_data.data[5] == '\'' )
	    {
		set_parser_event(PSTATE_IDLE, PEVENT_ASCII_CHAR );
		return &pevent_data;
	    }
	    else
	    {
		set_parser_event(PSTATE_IDLE, PEVENT_REGULAR_EXP );
		return &pevent_data;
	    }

	}



	if( pevent_data.data[2] == '\'' )
	{
	    set_parser_event(PSTATE_IDLE, PEVENT_ASCII_CHAR );
	    return &pevent_data;
	}
	else
	{
	    set_parser_event(PSTATE_IDLE, PEVENT_REGULAR_EXP );
	    return &pevent_data;
	}
    }
}

pevent_t * pstate_regular_exp(FILE *fd, int ch)
{
    if( ch == '<' )
    {
	pevent_data.data[event_data_idx++] = '&'  ;
	pevent_data.data[event_data_idx++] = 'l'  ;
	pevent_data.data[event_data_idx++] = 't'  ;
	pevent_data.data[event_data_idx++] = ';'  ;
    }
    else if ( ch == '>' )
    {
	pevent_data.data[event_data_idx++] = '&'  ;
	pevent_data.data[event_data_idx++] = 'g'  ;
	pevent_data.data[event_data_idx++] = 't'  ;
	pevent_data.data[event_data_idx++] = ';'  ;
    }

    pevent_data.data[event_data_idx++] = ch ;
    set_parser_event(PSTATE_IDLE, PEVENT_REGULAR_EXP );
    return &pevent_data;

}


/**** End of file ****/








