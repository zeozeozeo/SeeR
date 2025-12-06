/************************************************************************
 SeeR a C-scripting library v 0.95a
 http://przemekp.prv.pl/seer/        dev@przemekp.prv.pl

 File:vcpudeco.h for MS Visual C++
 Desc:fixed arythmetics, included from vcpudeco.c

 Copyright (c) 1998-99,2002, Przemyslaw Podsiadly
 All rights reserved.
 See seer.h for license information.
************************************************************************/

#define __INLINE__      __inline

__INLINE__ int fixedmul(int x,int y)
{int64 d=x;
 d*=y;
 d>>=16;
 return (int)d;
}

__INLINE__ int fixeddiv(int x,int y)
{int64 d=x;
 d<<=16;
 if (y) d/=y;
 return (int)d;
}

