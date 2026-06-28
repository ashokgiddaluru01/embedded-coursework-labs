/*
Name : Ashok
Date : 
Description :
Sample input :
Sample output :
 */

#include "header.h"

void check_special_chars( char ch )
{
    word[0] = ch ;

    switch( ch )
    {
	case '!' :
	    check_ch33( ) ;  // no need to pass ch in this ch functions bcz its alread stored in word buf which is a global vairable
	    break ;
	case '"' :
	    check_ch34( ) ;
	    break ;
	case '#' :
	    check_ch35( ) ;
	    break ;
	case '$' :
	    printf("%-20s -> invalid tocken\n------compiler error\n",word);
	    exit( 0 ) ;
	    break ;
	case '%' :
	    printf("%-20c -> operator\n",ch);
	    break ; 
	case '&' : 
	    check_ch38( ) ;
	    break ;
	case '\'' :
	    check_ch39( ) ;
	    break ;
	case '(' :
	    printf("%-20c -> open_braces\n",ch);
	    break ;
	case ')' :
	    printf("%-20c -> close_braces\n",ch);
	    break ;
	case '*' :
	    check_ch42( ); 
	    break ; 
	case '+' :
	    check_ch43( ); 
	    break ;
	case ',' :
	    printf("%-20c -> operator\n",ch);
	    break ;
	case '-' :	// - , -> , -- 
	    check_ch45( );
	    break ;
	case '.' :
	    printf("%-20c -> operator\n",ch);
	    break ;
	case '/' :   //      / ,  /= ,  //
	    check_ch47( );
	    break ;
	case ':' : 
	    printf("%-20c -> end of the label \n",ch);
	    break ;
	case ';' : 
	    printf("%-20c -> end of the statment\n",ch);
	    break ;
	case '<' :
	    check_ch60( );
	    break ;
	case '=' :
	    check_ch61( );
	    break ;
	case '>' :
	    check_ch62( );
	    break ;
	case '?' :
	    printf("%-20c -> operator\n",ch);
	    break ;
	case '@' :
	    printf("%-20s -> invalid tocken\n------compiler error\n",word);
	    exit ( 0 ) ;
	    break ;
	case '[' :
	    printf("%-20c -> open square brackets\n",ch);
	    break ;
	case ']' :
	    printf("%-20c -> close square brackets\n",ch);
	    break ;
	case '^' :
	    printf("%-20c -> operator\n",ch);
	    break ;
	    //	case '_' : // treats as a alpha
	    //	    check_ch95( );
	    //	    break ;
	case '`' :
	    printf("%-20s -> invalid tocken\n------compiler error\n",word);
	    exit ( 0 ) ;
	    break ;
	case '{' :
	    printf("%-20c -> open flower brackets\n",ch);
	    break ;
	case '}' :
	    printf("%-20c -> close flower brackets\n",ch);
	    break ;
	case '|' :
	    check_ch124( );
	    break ;
	case '~' :
	    printf("%-20c -> operator\n",ch);
	    break ;
	default :
	    printf("%-20s -> invalid tocken\n------compiler error\n",word);
	    printf("%-20s -> compiler error\n",word);
	    exit( 0) ;
	    break ;
    }

}

void check_ch33( )
{
    char ch ;
    int i = 1 ;
    while( !feof( fptr ) )
    {
	ch = fgetc( fptr ) ;
	if( check_ch( ch ) != special_ch ) 
	{
	    word[i] = 0 ;
	    fseek( fptr , -1 , SEEK_CUR );
	    break ;
	}
	word[i++] = ch ; 
    }

    if( strcmp( word , "!" ) == 0 || strcmp( word , "!=" ) == 0 )
	printf("%-20s -> operator\n",word);
    else
    {
	printf("%-20s -> invalid tocken\n------compiler error\n",word);
	exit( 0) ;
    }
}

void check_ch34( )
{
    char ch ;
    while( !feof( fptr ) ) 
    {
	ch = fgetc( fptr ) ;
	if( ch == '"' ) 
	    break ;
	else if( ch == '\n' )
	{
	    printf("\n-> this string literal not ended by the end of this line\n-----compiler error\n");
	    exit( 0 ) ;
	}
	putchar( ch ) ;
    }
    printf(" -> string literal\n");
}

void check_ch35( )
{
    char ch ;
    while( !feof( fptr ) )
    {
	ch = fgetc( fptr ) ;
	if( ch == '\n' )
	    break ; 
	//	putchar( ch ) ;
    }
    //   printf(" -> preprocessive line\n");
}

void check_ch38( ) 
{
    char ch ;
    int i = 1 ;
    while( !feof( fptr ) )
    {
	ch = fgetc( fptr ) ;
	if( check_ch( ch ) != special_ch ) 
	{
	    word[i] = 0 ;
	    fseek( fptr , -1 , SEEK_CUR );
	    break ;
	}
	word[i++] = ch ; 
    }

    if( strcmp( word , "&" ) == 0 || strcmp( word , "&&" ) == 0 )
	printf("%-20s -> operator\n",word);
    else
    {
	printf("%-20s -> invalid tocken\n------compiler error\n",word);
	exit( 0) ;
    }
}

void check_ch39( ) 
{
    // '' , 'x' , '\n' , '    
    char ch ;
    word[1] = fgetc( fptr ) ;

    if( word[1] == '\'' )
	printf(" empty  -> character literal( error )\n");
    else if( word[1] == '\\' )
    {
	int i = 3 ;
	while( !feof( fptr ) )
	{
	    ch = fgetc( fptr ) ;
	    if( ch == '\n' || ch == '\t' || ch == ' ' || ch == '\'' )
	    {
		word[i] = 0 ;
		break ;
	    }
	}
	if( word[3] != '\'' )
	{
	    printf("%-20s -> invalid tocken\n------compiler error\n",word);
	    exit( 0) ;
	}
	else
	    printf("%-20c%c -> character literal",word[1],word[2]);
    }
    else
    {
	int i = 3 ;
	while( !feof( fptr ) )
	{
	    ch = fgetc( fptr ) ;
	    if( ch == '\n' || ch == '\t' || ch == ' ' ||  ch == '\'' )
	    {
		word[i] = 0 ;
		// no need fseek here bcz its space of we no need to care about space we can check from next character 
		//		fseek( fptr , -1 , SEEK_CUR );
		break ;
	    }
	}
	if( word[2] == '\'' )
	    printf("%-20c -> character literal",word[1] );
	else
	{
	    printf("%-20s -> invalid tocken\n------compiler error\n",word);
	    exit( 0) ;
	}
    }
}

void check_ch42( )
{
    char ch ;
    int i = 1 ;
    while( !feof( fptr ) )
    {
	ch = fgetc( fptr ) ;
	if( check_ch( ch ) != special_ch ) 
	{
	    word[i] = 0 ;
	    fseek( fptr , -1 , SEEK_CUR );
	    break ;
	}
	word[i++] = ch ; 
    }

    if( strcmp( word , "*" ) == 0 || strcmp( word , "*=" ) == 0  || strcmp( word , "**" ) == 0 )
	printf("%-20s -> operator\n",word);
    else
    {
	printf("%-20s -> invalid tocken\n------compiler error\n",word);
	exit( 0) ;
    }
}

void check_ch43( ) 
{
    char ch ;
    int i = 1 ;
    while( !feof( fptr ) )
    {
	ch = fgetc( fptr ) ;
	if( check_ch( ch ) != special_ch ) 
	{
	    word[i] = 0 ;
	    fseek( fptr , -1 , SEEK_CUR );
	    break ;
	}
	word[i++] = ch ; 
    }

    if( strcmp( word , "+" ) == 0 || strcmp( word , "+=" ) == 0 || strcmp( word , "++" ) == 0 )
	printf("%-20s -> operator\n",word);
    else
    {
	printf("%-20s -> invalid tocken\n------compiler error\n",word);
	exit( 0) ;
    }
}

void check_ch45( )
{
    char ch ;
    int i = 1 ; 
    while( !feof( fptr ) )
    {
	ch = fgetc( fptr ) ;
	if( check_ch( ch ) != special_ch ) 
	{
	    word[i] = 0 ;
	    fseek( fptr , -1 , SEEK_CUR );
	    break ;
	}
	word[i++] = ch ; 
    }

    if( strcmp( word , "-" ) == 0 || strcmp( word , "-=" ) == 0 || strcmp( word , "==" ) == 0 || strcmp( word , "->" ) == 0 )
	printf("%-20s -> operator\n",word);
    else
    {
	printf("%-20s -> invalid tocken\n------compiler error\n",word);
	exit( 0) ;
    }
}

void check_ch47()
{
    char ch ;
    int i = 1 ; 

    while( !feof( fptr ) )	
    {
	ch = fgetc( fptr ) ;
	if( check_ch( ch ) != special_ch )
	{
	    word[i] = 0 ; 
	    fseek( fptr , -1 , SEEK_CUR ) ;
	    break ; 
	}
	word[i++] = ch ;
    }

    if ( strcmp( word , "/" ) == 0  )
	printf("%-20s -> operator\n",word);
    else if ( strcmp( word , "//" ) == 0 )
    {
	while( !feof( fptr ) ) 
	{
	    ch = fgetc( fptr ) ;
	    if( ch == '\n' ) 
		break ;
	    // putchar( ch ) ;
	}
	//	printf(" -> single line comment\n");
    }
    else if ( strcmp( word , "/*" ) == 0 )
    {
	while( !feof( fptr ) ) 
	{
	    ch = fgetc( fptr ) ;
	    if( ch == '*' )	
	    {
		char ch2 ;
		if( ( ch2 = fgetc( fptr ) ) == '/' )	
		    break ;
		//		putchar( ch ) ;
		//		putchar( ch2 );
	    }
	    //	    putchar( ch ) ;
	}
	//	printf(" -> Multi line comment\n");
    }
    else
    {
	printf("%-20s -> invalid tocken\n------compiler error\n",word);
	exit( 0) ;
    }
}

void check_ch60()
{
    char ch ;
    int i = 1 ;
    while( !feof( fptr ) )
    {
	ch = fgetc( fptr ) ;
	if( check_ch( ch ) != special_ch ) 
	{
	    word[i] = 0 ;
	    fseek( fptr , -1 , SEEK_CUR );
	    break ;
	}
	word[i++] = ch ; 
    }

    if( strcmp( word , "<" ) == 0 || strcmp( word , "<=" ) == 0 )
	printf("%-20s -> operator\n",word);
    else
    {
	printf("%-20s -> invalid tocken\n------compiler error\n",word);
	exit( 0) ;
    }
}

void check_ch61()
{
    char ch ;
    int i = 1 ;
    while( !feof( fptr ) )
    {
	ch = fgetc( fptr ) ;
	if( check_ch( ch ) != special_ch ) 
	{
	    word[i] = 0 ;
	    fseek( fptr , -1 , SEEK_CUR );
	    break ;
	}
	word[i++] = ch ; 
    }

    if( strcmp( word , "=" ) == 0 || strcmp( word , "==" ) == 0 )
	printf("%-20s -> operator\n",word);
    else
    {
	printf("%-20s -> invalid tocken\n------compiler error\n",word);
	exit( 0) ;
    }

}


void check_ch62()
{
    char ch ;
    int i = 1 ;
    while( !feof( fptr ) )
    {
	ch = fgetc( fptr ) ;
	if( check_ch( ch ) != special_ch ) 
	{
	    word[i] = 0 ;
	    fseek( fptr , -1 , SEEK_CUR );
	    break ;
	}
	word[i++] = ch ; 
    }

    if( strcmp( word , ">" ) == 0 || strcmp( word , ">=" ) == 0 )
	printf("%-20s -> operator\n",word);
    else
    {
	printf("%-20s -> invalid tocken\n------compiler error\n",word);
	exit( 0) ;
    }
}

void check_ch124()
{
    char ch ;
    int i = 1 ;
    while( !feof( fptr ) )
    {
	ch = fgetc( fptr ) ;
	if( check_ch( ch ) != special_ch ) 
	{
	    word[i] = 0 ;
	    fseek( fptr , -1 , SEEK_CUR );
	    break ;
	}
	word[i++] = ch ; 
    }

    if( strcmp( word , "|" ) == 0 || strcmp( word , "||" ) == 0 )
	printf("%-20s -> operator\n",word);
    else
    {
	printf("%-20s -> invalid tocken\n------compiler error\n",word);
	exit( 0) ;
    }
}









