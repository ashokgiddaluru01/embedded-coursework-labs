/*
Name : Ashok
Date : 
Description :
Sample input :
Sample output :
 */

#include <stdio.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdio_ext.h>


#define CLIENT_BUFF_SIZE 512

typedef struct _Data 
{
    //   char opcode ;
    //   we cant use malloc here for buf , bcz we send whole buf so it will dereference that address in server and it will go wrong
    //   char * buf ; 
    char buf[CLIENT_BUFF_SIZE] ;
    int bytes ;
    int iter ; 
}Data ;

//// global variables 
Data cli_data ; 
char opcode ;
struct sockaddr_in serv_addr ;
int serv_info_size ;
int cli_data_size ;
int sock_fd ; 
int file_fd ; 
int mode = 1;

void connect_fun();
void put_fun() ;
void get_fun() ;
void file_transfer();

int main( )  // client 
{

    if( (sock_fd = socket( AF_INET , SOCK_DGRAM , 0 ) ) < 0 ) 
    {
	perror( "socket" );
	return 1 ; 
    }


    int opt ; 
    serv_addr.sin_family = AF_INET ;
    serv_info_size = sizeof( serv_addr ) ;
    cli_data_size = sizeof( cli_data ) ;

    while( 1 ) 
    {
	printf("1.connect\n2.put\n3.get\n4.mode\n5.quit\nEnter the option : ");
	scanf("%d",&opt);
	__fpurge( stdin ) ;
	switch( opt )
	{
	    case 1 :
		connect_fun() ;
		break ; 
	    case 2 :  
		put_fun();
		break ;
	    case 3 : 
		get_fun();
		break ; 
	    case 4 :
		do
		{
		    printf("Modes\n1.Normal\n2.Netascii\n3.octal\nEnter the mode : ");
		    scanf("%d",&mode);
		}while( mode < 1 || mode > 3 );
		break ; 
	    case 5 :
		printf("bye\n");
		return 0 ;
	} 
    }

}

void connect_fun()
{
    char server_ip[20] ;
    int port_num ; 

    printf("Enter the server ip : ");
    scanf("%s",server_ip);
    serv_addr.sin_addr.s_addr = inet_addr( server_ip ) ;

    printf("Enter the server port : ");
    scanf("%d",&port_num);
    serv_addr.sin_port = htons( port_num ) ;

    /*
       strcpy( var.buf , "connected successfully\n" ) ; 
       var.bytes = strlen( var.buf ) + 1 ; 
     */
    opcode = 1 ; 


    if( sendto( sock_fd , &opcode , 1 , 0 , ( struct sockaddr * ) &serv_addr , serv_info_size ) < 1 ) 
    {
	perror("sendto");
	return ; 
    }

    if( recvfrom( sock_fd , cli_data.buf , CLIENT_BUFF_SIZE  , 0 , ( struct sockaddr * ) &serv_addr , &serv_info_size ) < 1 )
    {
	perror("recvfrom");
	return ; 
    }
    printf("%s\n",cli_data.buf);
}

void put_fun( )
{
    opcode = 2 ;

    /*
    // sent option 
    if( sendto( sock_fd , &opcode , 1 , 0 , ( struct sockaddr * ) &serv_addr , serv_info_size ) < 1 ) 
    {
	perror("sendto");
	return ; 
    }

    // received enter prompt 
    if( recvfrom( sock_fd , cli_data.buf , CLIENT_BUFF_SIZE , 0 , ( struct sockaddr * ) &serv_addr , &serv_info_size ) < 1 )
    {
	perror("recvfrom");
	return ; 
    }
    printf("%s",cli_data.buf);

    scanf("%s",cli_data.buf);
    */
    printf("Enter the file name : ");
    scanf("%s",cli_data.buf);

    if( ( file_fd = open( cli_data.buf , O_RDONLY ) ) < 0 )
    {
	printf("File not existed\n");
	return ; 
    }

    if( sendto( sock_fd , &opcode , 1 , 0 , ( struct sockaddr * ) &serv_addr , serv_info_size ) < 1 ) 
    {
	perror("sendto");
	return ; 
    }

    // sending file name
    if( sendto( sock_fd , cli_data.buf , CLIENT_BUFF_SIZE , 0 , ( struct sockaddr * ) &serv_addr , serv_info_size ) < 1 ) 
    {
	perror("sendto");
	return ; 
    }

    // reveived file existed acknowledge

    if( recvfrom( sock_fd , &opcode , 1 , 0 , ( struct sockaddr * ) &serv_addr , &serv_info_size ) < 1 ) 
    {
	perror("recvfrom");
	return ; 
    }
    if( opcode == 0 )
    {
	printf("Error in uploading\n");
	return ; 
    }

    file_transfer( ) ;
}

void file_transfer()
{
    /*
       int mode
       printf("Enter the mode of tranfering\n1.normal\n2.netacsii\n3.octal\nEnter the option : ");
       scanf("
     */

    int ret , i = 0 ;  
    char ch = 0 ;  

    do
    {
	    cli_data.bytes = 0 ; 

	if( mode == 1 )  // normal
	{
	    cli_data.bytes = read( file_fd , cli_data.buf , CLIENT_BUFF_SIZE );
	}
	else if( mode == 2 )	// netascii
	{

	    if( ch == '\r' )    // if the 512 position is '\n' then we add '\r' in 512 place and we miss  , so in next iteration we ass \n before extracting next data 
	    {
		cli_data.buf[i++] = '\n' ;
		cli_data.bytes++ ; 
	    }
	    while( (ret = read( file_fd , &ch , 1 )) == 1 && i < 512 ) 
	    {
		if( ch == '\n' )
		{
		    cli_data.buf[i++] = '\r' ;
		    cli_data.bytes++ ; 
		    if( i != 512 )
		    {
			cli_data.buf[i++] = ch ;
			cli_data.bytes++ ; 
		    }
		}
		else
		{
		    cli_data.buf[i++] = ch ;
		    cli_data.bytes++ ; 
		}
	    } 

	    if( cli_data.buf[512] == '\r' )
	    {
		ch = '\r' ;
	    }
	    i = 0 ;  
	}
	else if( mode == 3 ) // octat
	{
	 cli_data.bytes = read( file_fd , cli_data.buf , 1 ) ; 
	}

	++(cli_data.iter) ; 

	sendto( sock_fd , &cli_data , cli_data_size , 0 , ( struct sockaddr * )  &serv_addr , serv_info_size ) ;
	recvfrom( sock_fd , &opcode , 1 , 0 , ( struct sockaddr * ) &serv_addr , &serv_info_size ) ;
	while( opcode == 0 )
	{
	    sendto( sock_fd , &cli_data , cli_data_size , 0 , ( struct sockaddr * )  &serv_addr , serv_info_size ) ;
	    recvfrom( sock_fd , &opcode , 1 , 0 , ( struct sockaddr * ) &serv_addr , &serv_info_size ) ;
	}

    }while( cli_data.bytes > 0 ) ;

    printf("File successfully uploaded\n");
}

void get_fun()
{
    opcode = 3 ;
     

    if( sendto( sock_fd , &opcode , 1 , 0 , ( struct sockaddr * ) &serv_addr , serv_info_size ) < 1 ) 
    {
	perror("sendto");
	return ; 
    }

    // received enter prompt 
    if( recvfrom( sock_fd , cli_data.buf , CLIENT_BUFF_SIZE , 0 , ( struct sockaddr * ) &serv_addr , &serv_info_size ) < 1 )
    {
	perror("recvfrom");
	return ; 
    }
    printf("%s",cli_data.buf);

    scanf("%s",cli_data.buf);

    // sending file name
    if( sendto( sock_fd , cli_data.buf , strlen( cli_data.buf) , 0 , ( struct sockaddr * ) &serv_addr , serv_info_size ) < 1 ) 
    {
	perror("sendto");
	return ; 
    }

    // reveived file existed acknowledge

    if( recvfrom( sock_fd , &opcode , 1 , 0 , ( struct sockaddr * ) &serv_addr , &serv_info_size ) < 1 ) 
    {
	perror("recvfrom");
	return ; 
    }

    if( opcode == 0 )
    {
	printf("File not existed in server\n");
	return ;
    }

 if( (  file_fd = creat( cli_data.buf , 0644 ) ) == -1 )
    {
	perror("creat");
	opcode = 0 ; 
	
    } 

    opcode = 1 ;


    if( sendto( sock_fd , &opcode , 1 , 0 , ( struct sockaddr * ) &serv_addr ,  serv_info_size ) < 1 ) 
    {
	perror( "sendto" );
	return ;
    }

    if( opcode == 0 )
    {
	return ;
    }

do
    {
	if( recvfrom( sock_fd , &cli_data , cli_data_size , 0 , ( struct sockaddr * ) &serv_addr , &serv_info_size ) != -1 )
	{
	    opcode = 1 ; 
	    write( file_fd , cli_data.buf , cli_data.bytes ) ;
	}
	else 
	    opcode = 0 ; 

	if( sendto( sock_fd , &opcode , 1 , 0 , ( struct sockaddr * ) &serv_addr ,  serv_info_size ) < 1 ) 
	{
	    perror( "sendto" );
	    return ;
	}


    }while( cli_data.bytes == 512 ) ; 

    printf("File successfully downloaded\n");
  
}

















