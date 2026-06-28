#ifndef COMMON_H
#define COMMON_H

#include <string.h>
#include <stdio_ext.h>

extern FILE * fptr ;

typedef struct _contact
{
char name[15] ;
char phone[11] ;
char email[20] ;
char location[10] ;
}Contact ;



typedef enum
{
	e_success,
	e_failure 
}Status ;


//// main file 

	// to add a contact
	void add_contact() ;
 
	// to edit a contact
	void edit_contact();

	// to search a contact
	void search_contact();

	// to delete a contact 
	void delete_contact();

	// to display all contacts
	void display_all();

//// add contact 

	// validation
	Status insert_validation( Contact *c1 );

	// to search for the details existed or not before save it 
	Status exact_search( Contact *c1  );
	
	//to insert contact in sorted order we need where in insert in that order 
	int insert_position( char * name ) ;
	
	// to insert contact into file in a sort manner 
	void insert_contact( int position , int length , char * buf );

	// to increment contact count 
	void contact_count_inc();

//// common functions

	// rearrange the data in file as per updated data , returns the position
	void rearrange ( int position , int dif , const char * work );
	
/////// edit 

	// to read edit info
	Status read_edit_info( Contact * c1 , Contact * c2 );

	int insert_position_edit( char * name ) ;

//// search

	// to search by name 
	void search_name() ;
	
	// to search by number
	void search_number() ;

	// to search by email 
	void search_email() ;

	// to search by name 
	void search_location() ;


/////  display

	// extract a conttact 
	 Status extract( Contact * c );
		 
	 // print a contact
	void print_contact( Contact * c ) ;


//////  delete contact
	// to decrement contact count 
	void contact_count_dec();








#endif
