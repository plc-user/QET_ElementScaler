#!/bin/bash

# create sub-directories
mkdir -p obj/inc/pugixml

# delete old files:
rm obj/inc/pugixml/*.o  &> /dev/null
rm obj/inc/*.o          &> /dev/null
rm obj/*.o              &> /dev/null
rm QET_ElementScaler    &> /dev/null

echo ""
echo ""
echo ""
echo "--------------------------------------------------------------------------------"

Compiler="g++"
CompileOptions="-Wall -Wpedantic -std=c++20 -O2"

LinkOptions="-s"

# compile
$Compiler $CompileOptions -c inc/pugixml/pugixml.cpp -o obj/inc/pugixml/pugixml.o
$Compiler $CompileOptions -c inc/arc-merge.cpp       -o obj/inc/arc-merge.o
$Compiler $CompileOptions -c inc/helpers.cpp         -o obj/inc/helpers.o
$Compiler $CompileOptions -c inc/elements.cpp        -o obj/inc/elements.o
$Compiler $CompileOptions -c main.cpp                -o obj/main.o

# link:
$Compiler -o QET_ElementScaler \
             obj/inc/pugixml/pugixml.o \
             obj/inc/arc-merge.o \
             obj/inc/helpers.o \
             obj/inc/elements.o \
             obj/main.o  \
           $LinkOptions

# delete object-files and -dir again:
rm -r obj &> /dev/null

echo "--------------------------------------------------------------------------------"
echo ""
echo ""
echo ""
