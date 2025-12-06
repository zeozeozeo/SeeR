/************************************************************************
 SeeR a C-scripting library v 0.95a 
 http://przemekp.prv.pl/seer/        dev@przemekp.prv.pl
             
 File:exhello.sc
 Desc:script example:Hello world!

 Copyright (c) 1998-99,2002, Przemyslaw Podsiadly
 All rights reserved.
 See seer.h for license information.
************************************************************************/

#title "ExHello"
#author "Przemyslaw Podsiadly 1999"

//Yes, we can use both C's /**/ and C++'s // comments.

//here we tell, the master program can call function main
export main;

//here we tell, that we use external function printf...
import int printf(char *,...);

//yes,simple main function (declared above as export)
int main()
{

//we use imported function
 printf("Hello world!\n");

//and exit
 return 0;
}

