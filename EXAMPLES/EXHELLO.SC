/*
       -= SEER - C-Scripting engine v 0.93a =-
State      : under implementation
Author     : Przemyslaw Podsiadly
             email: ppodsiad@elka.pw.edu.pl
             WWW:   http://home.elka.pw.edu.pl/~ppodsiad/seer
File:exhello.sc
Desc:script example:Hello world!
*/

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

