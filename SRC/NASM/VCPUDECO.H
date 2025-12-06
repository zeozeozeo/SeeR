/************************************************************************
 SeeR a C-scripting library v 0.95a
 http://przemekp.prv.pl/seer/        dev@przemekp.prv.pl

 File:vcpudeco.h for Nasm
 Desc:fixed arythmetics, included from vcpudeco.c

 Copyright (c) 1998-99,2002, Przemyslaw Podsiadly
 All rights reserved.
 See seer.h for license information.
************************************************************************/
#include <errno.h>
//are in fixed.asm
#define __INLINE__ inline

int __fixedmul(int x, int y, int *errno);
int __fixeddiv(int x, int y, int *errno);

__INLINE__ int fixedmul(int x,int y)
{
 return __fixedmul(x,y,&errno);
}

__INLINE__ int fixeddiv(int x,int y)
{
 return __fixeddiv(x,y,&errno);
}
