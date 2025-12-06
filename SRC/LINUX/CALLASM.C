/************************************************************************
 SeeR a C-scripting library v 0.95a
 http://przemekp.prv.pl/seer/        dev@przemekp.prv.pl

 File:callasm.c for Linux
 Desc:calls functions with parameters in void* params and size count
      returning int or double.

 Copyright (c) 1998-99,2002, Przemyslaw Podsiadly
 All rights reserved.
 See seer.h for license information.

[99.10.17]
Split of callasm for each compiler
[99.08.27]
Implementing functions returning struct....
---VC:switch(sizeof(struct))
1 via al,2 via ax,4 via eax,8 via eax:edx, else :push adr
---DJGPP:switch(sizeof(struct))
4 via eax, else :push adr
---SeeR:4 always push adr,
so:
push params...
push this
push return_adr
call

[99.04.02]
Dedicated versions for
          GCC on intel,MS Visual C
Portable version for others (limited to 12*4 bytes long arguments)

DJGPP:Don't use `-fomit-frame-pointer' while compiling it !!!


Problems (after reading GCC info on function passing - gcc:Interface):
1.Returning struct and union: 1, 2, 4, or 8 bytes - returned normally,
other - a pointer to dest is passed (other compilers may do it also for
1-8 long structs, RISC other than GCC).
2. On some machines, the first few arguments are passed in registers; in
others, all are passed on the stack [ibidem].
    -=>hope "portable" is OK in that metter (at least with Sparc)
3. On some machines (particularly the Sparc), certain types of arguments
are passed "by invisible reference".  This means that the value is
stored in memory, and the address of the memory location is passed to
the subroutine [ibidem].
    -=>so SPARC may need a dedicated callasm implementation. More - it should
       know the argument types. Where from? Script should give this info.
       How? How to avoid this? Maybe disallow passing those "certain types".
************************************************************************/
#define INTERNAL_FILE
#include <seer.h>
#include "../internal.h"

//**************** Intel GCC version **************
static int callfunc(void *func,void *params,int count)
{
   int ret;

   if (count%4) //error
    ;
   if (!count)
    {
   asm (
      "  call *%%edi ; "
   : "=&a" (ret)                       /* return value in eax */
   : "D" (func)                        /* function in edi */
   : "memory"                          /* assume everything is clobbered */
   );
    }
    else
    {
    asm (
      "  subl %2,%%esp ; "
      "  movl %2,%%ecx ; "
      "  shrl $2,%%ecx ; "
      "  jcxz endl1 ; "
      "  loop1: "
      "  movl (%%esi),%%eax ; "
      "  movl %%eax,(%%esp) ; "
      "  addl $4,%%esp ; "
      "  addl $4,%%esi ; "
      "  loop loop1 ; "
      "  subl %2,%%esp ; "
      "  endl1: "
      "  call *%%edi ; "
      "  addl %2,%%esp  "
   : "=&a" (ret)                       /* return value in eax */
   : "D" (func),                       /* function in edi */
     "d" (count),                      /* count in edx */
     "S" (params)                      /* params in esi */
   : "memory"                          /* assume everything is clobbered */
   );
   }

   return ret;
}

static int callmember(void *func,void *params,int count)
{//here it is fun - same as callfunc -
 //this is normally the first parameter
 return callfunc(func,params,count);
}

static double callfunc_d(void *func,void *params,int count)
{
//   if (count%4) //error apeared
//    ;
   if (!count)
    {
   asm (
      "  call *%%edi ; "
//      "  popl %%esi;"
//      "  popl %%edi;"
      "  fstpl -8(%%ebp);"
//      "  fstpl (dret);"
      "  leave;"
      "  ret ; "
//      "  fstpl -8(%%ebp);"
   :
   : "D" (func)                        /* function in edi */
   : "memory"                          /* assume everything is clobbered */
   );
    }
    else
    {
    asm (
      "  subl %1,%%esp ; "
      "  movl %1,%%ecx ; "
      "  shrl $2,%%ecx ; "
      "  jcxz endl2 ; "
      "  loop2: "
      "  movl (%%esi),%%eax ; "
      "  movl %%eax,(%%esp) ; "
      "  addl $4,%%esp ; "
      "  addl $4,%%esi ; "
      "  loop loop2 ; "
      "  subl %1,%%esp ; "
      "  endl2: "
      "  call *%%edi ; "
      "  addl %1,%%esp;  "
//      "  popl %%esi;"
//      "  popl %%edi;"
//      "  fstpl -8(%%ebp);"
//      "  fstpl (dret);"
//      "  movl %%ebp,%%esp;"
//      "  popl %%ebp;"

      "  leave;"
      "  ret; "
   :
   : "D" (func),                       /* function in edi */
     "d" (count),                      /* count in edx */
     "S" (params)                      /* params in esi */
   : "memory"                     /* assume everything is clobbered */
   );
   }
//  printf("LONG=%f\n",dret);fflush(stdout);
  return 0;//dret;//ret was earlier, it's only to disable a warning
}

static double callmember_d(void *func,void *params,int count)
{//here it is also fun - same as callmember !
 return callfunc_d(func,params,count);
}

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
