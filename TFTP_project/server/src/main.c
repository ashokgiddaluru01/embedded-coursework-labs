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
#include <stdlib.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

//#define SERVER_IP "127.0.0.1"
#define SERVER_IP "192.168.121.21"
#define SERVER_PORT 5000
#define SERVER_BUFF_SIZE 512


typedef struct _Data
{
    // char opcode 
    char buf[ SERVER_BUFF_SIZE ] ;
    int bytes ;
    int iter ;
}Data ;

Data serv_data ; 
char opcode ;
struct sockaddr_in serv_addr ;
struct sockaddr_in cli_addr ;
int serv_data_size ; // struct of data 
int cli_info_size ; // struct of ip and host 
int sock_fd ;
int file_fd ;

void connect_fun( void );
void get_fun( void );
void put_fun();

int main( ) 	// server 
{
    if( (sock_fd = socket( AF_INET , SOCK_DGRAM , 0 )) < 0 )
    {
	perror("socket");
	return 1 ;
    }	

    serv_addr.sin_family = AF_INET ;
    serv_addr.sin_addr.s_addr = inet_addr( SERVER_IP ) ;
    serv_addr.sin_port = htons( SERVER_PORT ) ;

    if( bind( sock_fd , ( struct sockaddr * ) &serv_addr , sizeof( serv_addr ))  < 0 )
    {
	perror( "bind" );
	return 1 ;
    }

    cli_info_size = sizeof( cli_addr ) ;  
    serv_data_size = sizeof( serv_data ) ; 

    printf("Server with ip : %s and port %d is waiting for connection\n",SERVER_IP,SERVER_PORT);

    while( 1 ) 
    {
	if( recvfrom( sock_fd , &opcode , 1 , 0 , ( struct sockaddr * ) &cli_addr ,  &cli_info_size ) < 1 ) 
	{
	    perror( "recvfrom" );
	    return 1 ;
	}

	switch( opcode ) 
	{
	    case 1 : 
		connect_fun();
		break ;
	    case 2 :
		get_fun() ; 
		break ; 
	    case 3 :
		put_fun();
		break ;
	}
    }	
}

void connect_fun()
{
    printf("client has connected with ip : %s and %d\n",inet_ntoa(cli_addr.sin_addr),ntohs(cli_addr.sin_port));
    strcpy( serv_data.buf , "connected successfully\n" );
    if( sendto( sock_fd , serv_data.buf , strlen( serv_data.buf ) + 1 , 0 , ( struct sockaddr * ) &cli_addr  , cli_info_size ) < 1 ) 
    {
	perror( "sendto" );
	return ;
    }
}

void get_fun()
{
    printf("client wants to upload a file\n");
    char file_name[30] = { 0 } ;
    
    /*
    strcpy( serv_data.buf , "Enter the file_name : " );

    if( sendto( sock_fd , serv_data.buf , strlen( serv_data.buf ) + 1 , 0 , ( struct sockaddr * ) &cli_addr  , cli_info_size ) < 1 ) 
    {
	perror( "sendto" );
	return ;
    }
    */

    if( recvfrom( sock_fd , file_name , sizeof( file_name ) , 0 , ( struct sockaddr * ) &cli_addr ,  &cli_info_size ) < 1 ) 
    {
	perror( "recvfrom" );
	return ;
    }

    if( (  file_fd = creat( file_name , 0644 ) ) == -1 )
    {
	perror("creat");
	opcode = 0 ; 
    } 

    opcode = 1 ;


    if( sendto( sock_fd , &opcode , 1 , 0 , ( struct sockaddr * ) &cli_addr ,  cli_info_size ) < 1 ) 
    {
	perror( "sendto" );
	return ;
    }

    if( opcode == 0 )
    {
	return ;
    }

    // to not terminate the loop in first iteration , if recvfrom fail in first iteration
    serv_data.bytes = 1 ;

    do
    {
	if( recvfrom( sock_fd , &serv_data , serv_data_size , 0 , ( struct sockaddr * ) &cli_addr , &cli_info_size ) != -1 )
	{
	    opcode = 1; 
	    write( file_fd , serv_data.buf , serv_data.bytes ) ;
	}
	else 
	    opcode = 0 ; 

	if( sendto( sock_fd , &opcode , 1 , 0 , ( struct sockaddr * ) &cli_addr ,  cli_info_size ) < 1 ) 
	{
	    perror( "sendto" );
	    return ;
	}


    }while( serv_data.bytes > 0 ) ; 

    printf("File recived successfully\n");

}


void put_fun() 
{ 
    printf("client wants to download a file\n");
    char file_name[30] = { 0 } ;

    strcpy( serv_data.buf , "Enter the file name : ");

 if( sendto( sock_fd , serv_data.buf , strlen( serv_data.buf ) + 1  , 0 , ( struct sockaddr * ) &cli_addr , cli_info_size ) < 1 ) 
    {
	perror("sendto");
	return ; 
    }    

 // recieve file name
    if( recvfrom( sock_fd , file_name , sizeof( file_name ) , 0 , ( struct sockaddr * ) &cli_addr ,  &cli_info_size ) < 1 ) 
    {
	perror( "recvfrom" );
	return ;
    }

    if( ( file_fd = open( file_name , O_RDONLY ) ) < 0 )
    {
	printf("File not existed\n");
	opcode = 0 ;
    }
    else
	opcode = 1 ; 


 if( sendto( sock_fd , &opcode , 1 , 0 , ( struct sockaddr * ) &cli_addr , cli_info_size ) < 1 ) 
    {
	perror("sendto");
	return ; 
    }    

 if( recvfrom( sock_fd , &opcode , 1 , 0 , ( struct sockaddr * ) &cli_addr , &cli_info_size ) < 1 ) 
    {
	perror("revfrom");
	return ; 
    }    

 // if file not establish in client

 if( opcode == 0 )
 {
     return ; 
 }

    int ret , i = 0 ;  
    char ch = 0 ;  

    do
    {
	    serv_data.bytes = read( file_fd , serv_data.buf , SERVER_BUFF_SIZE );

	++(serv_data.iter) ; 

	sendto( sock_fd , &serv_data , serv_data_size , 0 , ( struct sockaddr * )  &cli_addr , cli_info_size ) ;
	recvfrom( sock_fd , &opcode , 1 , 0 , ( struct sockaddr * ) &cli_addr , &cli_info_size ) ;
	while( opcode == 0 )
	{
	    sendto( sock_fd , &serv_data , serv_data_size , 0 , ( struct sockaddr * )  &cli_addr , cli_info_size ) ;
	    recvfrom( sock_fd , &opcode , 1 , 0 , ( struct sockaddr * ) &cli_addr , &cli_info_size ) ;
	}

    }while( serv_data.bytes == 512 ) ;

    printf("File successfully sent\n");

}






