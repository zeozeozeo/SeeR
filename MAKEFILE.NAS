#************************************************************************
# SeeR a C-scripting library v 0.95a 
# http://przemekp.prv.pl/seer/        dev@przemekp.prv.pl
#             
# File:makefile.nas
# Desc:makefile for gcc with nasm
#
# Copyright (c) 1998-99,2002, Przemyslaw Podsiadly
# All rights reserved.
# See seer.h for license information.
#************************************************************************
.PHONY: release debug install uninstall clean intro test done baddjgpp

#define your system
System= DEST_OS=LINUX DEST_CPU=INTEL DEST_CC=GCC DEST_DIR=nasm DEST_NASM=1 DEST_ADD=fixed.o

all:release compiler install done

Make=make --no-print-directory


ifndef DontRebuild
Rebuild=Rebuild=1
else
Rebuild=
endif


clean:intro;echo "Cleaning objs";\
rm objs/*;

uninstall:intro;@echo -n "Cleaning all created files";\
rm objs/*;\
rm bin/*;\
rm lib/*;\
rm examples/*.cs;\
rm examples/*.exe;\
rm examples/*.o;\
echo "."

release:;@echo =-------=======Compiling release library...======---------=;\
$(Make) -fmakefile.all Optimize=1 OBJ_PATH=objs/linux $(Rebuild) $(System)

debug:;@echo =-------=======Compiling debug library...======---------=;\
$(Make) -fmakefile.all Debug=1 Test=1 OBJ_PATH=objs/linux $(Rebuild) $(System)

test:;@echo =-------=======Compiling test library...======---------=;\
$(Make) -fmakefile.all Debug=1 Test=1 OBJ_PATH=objs/linux $(Rebuild) $(System)
#Optimize=1

compiler:;@echo =-------=======Compiling SeeRC...======---------=;\
$(Make) -fmakefile.all Compiler=1 Optimize=1 SeeRC=1 OBJ_PATH=objs/linux $(Rebuild) $(System)

LIBDEST = /usr/lib/libseer.a
INCDEST = /usr/include/seer.h
#DOCDEST = /usr/info/seer.inf someday

install:installing $(LIBDEST) $(INCDEST);@\
echo Done.
$(LIBDEST):lib/libseer.a;@cp lib/libseer.a $(LIBDEST)
$(INCDEST):seer.h;@cp seer.h $(INCDEST)

installing:;@echo Installing SeeR library to $(DJDIR)

intro:;@\
echo "p----------=====Makefile for SeeR=====---------------q";\
echo "| all,release,debug,compiler,install,clean,uninstall |";\
echo "|   default is all(release,compiler and install)     |"
#echo Makefile for Seer>log

done:;@\
echo "          ALL DONE.";\
echo "  SeeR library was successfully compiled and installed.";\
echo " How to use SeeR, see examples in examples directory";\
echo " and read seer.txt and readme.txt";\
echo " Shortly:#include <seer.h> and link with libseer.a";\
echo " Example command line: gcc foobar.c -o foobar.exe -lseer";\
echo "        Have Fun!"
