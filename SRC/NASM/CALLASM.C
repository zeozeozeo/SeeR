/************************************************************************
 SeeR a C-scripting library v 0.95a
 http://przemekp.prv.pl/seer/        dev@przemekp.prv.pl

 File:callasm.c for Nasm
 Desc:dispatchers only

 Copyright (c) 1998-99,2002, Przemyslaw Podsiadly
 All rights reserved.
 See seer.h for license information.
************************************************************************/
#define INTERNAL_FILE
#include <seer.h>
#include "../internal.h"

//**************** NASM version **************
extern int callfunc(void *func,void *params,int count);
extern int callmember(void *func,void *params,int count);
extern double callfunc_d(void *func,void *params,int count);
extern double callmember_d(void *func,void *params,int count);

void scStandardDispatcher
        (int *result,void *function,int *params,int paramcount,unsigned int options)
{deb0("Dispatcher ");
 if ((options&scDispatch_Struct))
 {deb0("struct ");
 }

 if (!(options&scDispatch_Member))
 {//not a class-member!
        if (!(options&scDispatch_Double))
        {deb0("int ");
        *result=callfunc(
                   function,
                   params,
                   paramcount);
        }
        else
        {
         deb0("double ");debflush();
         (*((double *)result))=callfunc_d(
                   function,
                   params,
                   paramcount);
         deb0("Done.\n");debflush();
        }
 }
 else
 {//a class-member!
        if (!(options&scDispatch_Double))
        {
        *result=callmember(
                   function,
                   params,
                   paramcount);
        }
        else
        {
        (*((double *)result))=callmember_d(
                   function,
                   params,
                   paramcount);
        }
 }
}
