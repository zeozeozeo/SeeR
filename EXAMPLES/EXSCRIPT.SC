/************************************************************************
 SeeR a C-scripting library v 0.95a 
 http://przemekp.prv.pl/seer/        dev@przemekp.prv.pl
             
 File:exscript.sc
 Desc:example of script type: how to easly communicate between scripts

 Copyright (c) 1998-99,2002, Przemyslaw Podsiadly
 All rights reserved.
 See seer.h for license information.
************************************************************************/

#title "ExScript"
#author "Przemyslaw Podsiadly 1999"

import int printf(char *,...);

//The SCRIPT stuff:
script CowScript{
 void moo();
 void eat();
 void rush();
};

import bool createCow(CowScript &s,char *name,char *typeOf=typeof(CowScript));
import void killCow(CowScript &s);

script DogScript{
 void bark();
 void guard();
 void sleep();
};

import bool createDog(CowScript &s,char *name,char *typeOf=typeof(DogScript));
import void killDog(CowScript &s);

export main;

int main()
{
 CowScript cow[3];
 DogScript dog;

 //create instances
 if (!createCow(cow[0],"Mucka")) return 1;
 if (!createCow(cow[1],"Ducka")) return 1;
 if (!createCow(cow[2],"Lucka")) return 1;
 if (!createDog(dog,"Willy")) return 1;
 
 //interact with them
 cow[0].moo();
 cow[1].eat();
 cow[2].moo();
 dog.bark();
 dog.guard();
 cow[2].eat();
 cow[0].rush();
 dog.bark();
 cow[0].eat();
 dog.sleep();
 cow[0].rush();
 cow[1].moo();
 cow[2].rush();
 cow[1].rush();
 
 //now free all instances
 killCow(cow[0]);
 killCow(cow[1]);
 killCow(cow[2]);
 killDog(dog);
 
 return 0;
}