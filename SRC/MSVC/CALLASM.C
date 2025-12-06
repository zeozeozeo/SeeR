/************************************************************************
 SeeR a C-scripting library v 0.95a 
 http://przemekp.prv.pl/seer/        dev@przemekp.prv.pl
             
 File:callasm.c for Microsoft Visual C++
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

int _msvc_regEDX;
//**************** MS Visual C++ 5 version **************


int callfunc(void *func,void *params,int count)
{
   int reti;

   if (count%4) //error
    ;
   if (!count)
    {
           __asm {
                   call func
                   mov reti,eax
           }
    }
    else
    {
      __asm {
        sub esp,count
        mov esi,params
        mov ecx,count
        shr ecx,2
        jcxz endl1
                }
    loop1:
      __asm {
        mov eax,[esi]
        mov [esp],eax
        add esp,4
        add esi,4
        loop loop1
        sub esp,count
        }
    endl1:
      __asm {
        call func
        mov reti,eax
        mov [_msvc_regEDX],edx
        add esp,count
        }
   }

   return reti;
}

int callmember(void *func,void *params,int count)
{
   int reti;

   if (count%4) //error
    ;
   if (!count) //impossible
    {
           __asm {
                   call func
                   mov reti,eax
           }
    }
    else
    {
      __asm {
        sub esp,count
        mov esi,params
        mov ecx,count
        shr ecx,2

        mov edx,[esi] //copy 'this' to edx
        add esi,4
        dec ecx
        sub count,4
        jcxz endl1m
                }
    loop1m:
      __asm {
        mov eax,[esi]
        mov [esp],eax
        add esp,4
        add esi,4
        loop loop1m
        sub esp,count
        }
    endl1m:
      __asm {
        mov ecx,edx     //'this' should be in ecx
        call func
        mov reti,eax
        mov [_msvc_regEDX],edx
        add esp,count
        }
   }

   return reti;
}

double callfunc_d(void *func,void *params,int count)
{double retd;
//   if (count%4) //error apeared
//    ;
   if (!count)
    {//pop edi,esi,ebx, fld laduje - fsv
   __asm {
        call func
                fst retd
                ;pop ebx
        ;pop esi
        ;pop edi
        ;leave
        ;ret
     }
    }
    else
    {
    __asm {
        mov esi,params
        sub esp,count
        mov ecx,count
        shr ecx,2
        jcxz endl2
        }
        loop2:
    __asm {
        mov eax,[esi]
        mov [esp],eax
        add esp,4
        add esi,4
        loop loop2
        sub esp,count
        }
        endl2:
    __asm {
        call func
        add esp,count
        fst retd
        ;pop ebx
        ;pop esi
        ;pop edi
        ;leave
        ;ret
        }
   }

  return retd;//ret was earlier, it's only to disable a warning
}

double callmember_d(void *func,void *params,int count)
{double retd;
//   if (count%4) //error apeared
//    ;
   if (!count)//also imposible
    {//pop edi,esi,ebx, fld laduje - fsv
   __asm {
        call func
                fst retd
     }
    }
    else
    {
    __asm {
        mov esi,params
        sub esp,count
        mov ecx,count
        shr ecx,2

        mov edx,[esi] //copy 'this' to edx
        add esi,4
        dec ecx
        sub count,4
        jcxz endl2m
        }
        loop2m:
    __asm {
        mov eax,[esi]
        mov [esp],eax
        add esp,4
        add esi,4
        loop loop2m
        sub esp,count
        }
        endl2m:
    __asm {
        mov ecx,edx     //'this' should be in ecx
        call func
        add esp,count
        fst retd
        }
   }

  return retd;
}

void scStandardDispatcher
        (int *result,void *function,int *params,int paramcount,unsigned int options)
{deb0("Dispatcher ");
 if ((options&scDispatch_Struct))
 {deb0("struct ");
  //TODO:test
  //ignore int*result (points to a0)
  switch((options&scDispatch_Struct)>>22)
  {
    {case 2://1 byte struct
     case 3://2 bytes struct
     case 4://4 bytes struct
           result=(int*)*(params++);
           paramcount-=4;
           break;
     case 5://8 bytes struct
           //options|=scDispatch_Double;
           result=(int*)*(params++);
           paramcount-=4;
           break;
     default:;//nothing to do
    }
  }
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
 if ((options&scDispatch_Struct)&&((options&scDispatch_Struct)>>22)==5)//8byte struct
 {
         *(result+1)=_msvc_regEDX;
 }
}

