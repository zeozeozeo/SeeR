/************************************************************************
 SeeR a C-scripting library v 0.95a 
 http://przemekp.prv.pl/seer/        dev@przemekp.prv.pl
             
 File:exscrcow.sc
 Desc:example of script type: how to easly communicate between scripts
      the COW script

 Copyright (c) 1998-99,2002, Przemyslaw Podsiadly
 All rights reserved.
 See seer.h for license information.
************************************************************************/

#title "The Cow"
#author "Przemyslaw Podsiadly 1999"

import int printf(char *,...);

//Only moo,eat and rush are used in CowScript in exscript.sc, but
//we can also export other things, like init.
export init;
export moo;
export eat;
export rush;
export die;

char *name="cow";

void init(char *_name)
{name=_name;
 printf("Cow %s is born\n",name);
}

void moo()
{printf("%s moos.\n",name);
}

void eat()
{printf("%s is eating grass. Tasty!\n",name);
}

void rush()
{printf("%s is rushing home.\n",name);
}

void die()
{printf("%s is killed by a group of wolves.\n",name);
}