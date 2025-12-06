/************************************************************************
 SeeR a C-scripting library v 0.95a 
 http://przemekp.prv.pl/seer/        dev@przemekp.prv.pl
             
 File:excpp.sc
 Desc:script with C++ example: interaction between C++ and Script

 Copyright (c) 1998-99,2002, Przemyslaw Podsiadly
 All rights reserved.
 See seer.h for license information.
************************************************************************/

#include theHeader
#title "ExCPP"
#author "Przemyslaw Podsiadly 1999"

char *my_name;

void On_Talk(NPC *with)
{
 if (with->get_sex()==MAN)
 {
//      printf("Greetings, gentleman %s.\n",with->get_name());
// or with string:
      printf("%s",string("Greetings, gentleman ")+with->get_name()+".\n");

 }
 else   //I hope there is no other sex...
 {
        printf("It's really a pleasure to meet you, lady %s.\n",with->get_name());
 }
 printf("Please, look around. I've plenty of wares you may find interesting..\n");
}

void Init(char *name)
{
 my_name=name;
 printf("I'm ALIVE!! My name is %s\n",name);
}

