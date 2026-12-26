/*
 * Copyright (c) 2022-2026 plc-user
 *
 * It is NOT allowed to use this software or any of the
 * associated files as sample data for the purposes of
 * building machine learning models.
 *
 * Permission is hereby granted, free of charge, to any person
 * obtaining a copy of this software and associated documentation
 * files (the "Software"), to deal in the Software without
 * restriction, including without limitation the rights to use,
 * copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the
 * Software is furnished to do so, subject to the following
 * conditions:
 *
 * The above copyright notice and this permission notice shall be
 * included in all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
 * EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES
 * OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND
 * NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT
 * HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY,
 * WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
 * FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR
 * OTHER DEALINGS IN THE SOFTWARE.
 */

#ifndef MAIN_H
#define MAIN_H

#include <iostream>     // for IO-Operations
#include <fstream>      // for file-Operations
#include <sstream>      // for String-Streams
#include <cstdint>      // int8_t, ...
#include <string>       // we handle strings here
#include <getopt.h>     // for Commandline-Parameters
#include <filesystem>   // for exe-filename
#include <algorithm>    // for std::transform
#include <list>         // for list of UUIDs
// project-includes
#include "inc/pugixml/pugixml.hpp"
#include "inc/helpers.h"
#include "inc/elements.h"

// =============================================================================
// global variables
// =============================================================================

const std::string sVersion = "v0.5.7beta5";

// the element-file to process:
static std::string ElementFile       ;
static std::string SVGFile           = "SampleFile.svg";
static std::string ElementFileScaled = "SampleFile.SCALED.elmt";

// we need a "Pugi-Node":
static pugi::xml_node node;

// some Bits for control
static bool xIsElmtFile         = false;
static bool xIsDirFile          = false;
static bool xPrintHelp          = false;
static bool xReadFromStdIn      = false;
static bool xPrintToStdOut      = false;
static bool xCreateSVG          = false;
static bool xCreateELMT         = true;
static bool xStopWithError      = false;
static bool xScaleElement       = true;
static bool xMoveElement        = false;
static bool xRemoveAllTerminals = false;
static bool xOverwriteOriginal  = false;
static bool xFlipHor            = false;
static bool xFlipVert           = false;
static bool xRotate90           = false;
static bool xOnlyCleanMeta      = false;
static bool xFixFonts           = false;
static bool xOnlyFixFonts       = false;
static bool xOptimizeArcs       = false;

// to find out, if we need to renew UUIDs for "dynamic_text" or "terminal":
static std::list <std::string> lsUUIDsDynTexts;
static std::list <std::string> lsUUIDsTerminals;
static bool xTerminalsUUIDsUnique = true;
static bool xDynTextsUUIDsUnique = true;

// max. Number of decimals:
static size_t decimals = 2;    // number of decimals for floating-point values
static double MinLineLength = 0.025;  //

static double scaleX = 1.0;
static double scaleY = 1.0;

static double moveX = 0.0;
static double moveY = 0.0;

static size_t uiFontsReplaced = 0;    // number of fonts that were replaced to QET-internal

//
// --- function-prototypes -----------------------------------------------------
//
int parseCommandline(int argc, char *argv[]);
void PrintHelp(const std::string &s, const std::string &v);
bool CheckUUIDs(void);
void ProcessDirFile(pugi::xml_node);
void ProcessElement(pugi::xml_node);
std::string ToSVG(pugi::xml_node);

// the possible Commandlineparameters:
static const char cOptions[] = "f:hioF:x:y:X:Y:d:";

static struct option long_options[]={
    {"file",required_argument,nullptr,'f'},
    {"help",no_argument,nullptr,'h'},
    {"stdin",no_argument,nullptr,'i'},
    {"stdout",no_argument,nullptr,'o'},
    {"factor",required_argument,nullptr,'F'},
    {"factorx",required_argument,nullptr,'x'},
    {"factory",required_argument,nullptr,'y'},
    {"movex",required_argument,nullptr,'X'},
    {"movey",required_argument,nullptr,'Y'},
    {"decimals",required_argument,nullptr,'d'},
    {"RemoveAllTerminals",no_argument,nullptr,1000}, // "long-opt" only!!!
    {"FlipHorizontal",no_argument,nullptr,1001}, // "long-opt" only!!!
    {"FlipVertical",no_argument,nullptr,1002},   // "long-opt" only!!!
    {"OverwriteOriginal",no_argument,nullptr,1003},  // "long-opt" only!!!
    {"toSVG",no_argument,nullptr,1004},  // "long-opt" only!!!
    {"Rot90",no_argument,nullptr,1005},  // "long-opt" only!!!
    {"OnlyCleanMeta",no_argument,nullptr,1006},  // "long-opt" only!!!
    {"FixFonts",no_argument,nullptr,1007},  // "long-opt" only!!!
    {"OnlyFixFonts",no_argument,nullptr,1008},  // "long-opt" only!!!
    {"OptimizeArcs",no_argument,nullptr,1009},  // "long-opt" only!!!
    {0,0,0,0}
  };





/******************************************************************************/
int parseCommandline(int argc, char *argv[]) {
    int c;
    int option_index = 0;
    std::string sTmp;
    while ((c=getopt_long(argc,argv,cOptions,long_options,&option_index))!=-1) {
        if (_DEBUG_) std::cerr << "long-opt-name: " << long_options[option_index].name << std::endl;
        switch(c) {
            case 0:
                if (long_options[option_index].flag != 0){
                    if (_DEBUG_)
                        std::cerr << "(long_options[option_index].flag != 0)\n";
                    break;
                }
            case 1000:
                if (std::string(long_options[option_index].name) == "RemoveAllTerminals"){
                    if (_DEBUG_)
                        std::cerr << "Remove all terminals from Element!\n";
                    xRemoveAllTerminals = true;
                }
                break;
            case 1001:
                if (std::string(long_options[option_index].name) == "FlipHorizontal"){
                    if (_DEBUG_)
                        std::cerr << "Flip Element horizontally!\n";
                    xFlipHor = true;
                }
                break;
            case 1002:
                if (std::string(long_options[option_index].name) == "FlipVertical"){
                    if (_DEBUG_)
                        std::cerr << "Flip Element vertically!\n";
                    xFlipVert = true;
                }
                break;
            case 1003:
                if (std::string(long_options[option_index].name) == "OverwriteOriginal"){
                    if (_DEBUG_)
                        std::cerr << "Overwrite original file with scaled data!\n";
                    xOverwriteOriginal = true;
                }
                break;
            case 1004:
                if (std::string(long_options[option_index].name) == "toSVG"){
                    if (_DEBUG_)
                        std::cerr << "create SVG-data from Element-File\n";
                    xCreateSVG  = true;
                    xCreateELMT = false; // entoder-weder ... Beides gibt's nicht!
                }
                break;
            case 1005:
                if (std::string(long_options[option_index].name) == "Rot90"){
                    if (_DEBUG_)
                        std::cerr << "rotate element clockwise by 90 degree\n";
                    xRotate90 = true;
                }
                break;
            case 1006:
                if (std::string(long_options[option_index].name) == "OnlyCleanMeta"){
                    if (_DEBUG_)
                        std::cerr << "NO scaling or moving - sort names and delete empty information-nodes\n";
                    xOnlyCleanMeta = true;
                    xCreateSVG     = false; // SVG hat diese Daten nicht!
                    xCreateELMT    = true;
                }
                break;
            case 1007:
                if (std::string(long_options[option_index].name) == "FixFonts"){
                    if (_DEBUG_)
                        std::cerr << "replace fonts not delivered by QET by included fonts\n";
                    xFixFonts = true;
                }
                break;
            case 1008:
                if (std::string(long_options[option_index].name) == "OnlyFixFonts"){
                    if (_DEBUG_)
                        std::cerr << "ONLY replace fonts not delivered by QET by included fonts\n";
                    xOnlyFixFonts = true;
                }
                break;
            case 1009:
                if (std::string(long_options[option_index].name) == "OptimizeArcs"){
                    if (_DEBUG_)
                        std::cerr << "Overlapping arcs will be combined\n";
                    xOptimizeArcs = true;
                }
                break;
            case 'd':
                sTmp = std::string(optarg);
                CheckForDoubleString(sTmp);
                if ((sTmp == "WontWork") || (stod(std::string(sTmp)) < 0.0)) {
                    std::cerr << "could not convert \"" << optarg << "\" to valid number!" << std::endl;
                    xStopWithError = true;
                } else {
                    decimals = size_t(std::floor(stod(std::string(optarg))));
                    if (decimals > 6) {
                        decimals = 6;
                        std::cerr << "limited decimals to 6\n";
                    }
                    if (_DEBUG_)
                        std::cerr << "set number of decimals to " << decimals << "\n";
                    MinLineLength = 1.5;
                    for (uint8_t i=0; i < decimals; i++) { MinLineLength /= 10.0; }
                }
                break;
            case 'i':
                if (_DEBUG_)
                    std::cerr << "Read from STDIN\n";
                xReadFromStdIn = true;
                xPrintToStdOut = true;
                break;
            case 'o':
                if (_DEBUG_)
                    std::cerr << "Output to STDOUT\n";
                xPrintToStdOut = true;
                break;
            case 'h':
                if (_DEBUG_)
                    std::cerr << "Help wanted...\n";
                xPrintHelp = true;
                break;
            case 'f':
                if (_DEBUG_)
                    std::cerr << "use filename \"" << optarg << "\"\n";
                ElementFile = std::string(optarg);
                break;
            case 'F':
                xScaleElement = true;
                sTmp = std::string(optarg);
                CheckForDoubleString(sTmp);
                if (sTmp == "WontWork"){
                    std::cerr << "could not convert \"" << optarg << "\" to float!" << std::endl;
                    xStopWithError = true;
                } else {
                    if (_DEBUG_) std::cerr << "Factor: " << sTmp << std::endl;
                    scaleX = stod(sTmp);
                    scaleY = scaleX;
                    if (scaleX < 0.01) {
                        std::cerr << "scaling-factor negative or too small: " << sTmp << std::endl;
                        xStopWithError = true;
                    }
                }
                break;
            case 'x':
                xScaleElement = true;
                sTmp = std::string(optarg);
                CheckForDoubleString(sTmp);
                if (sTmp == "WontWork"){
                    std::cerr << "could not convert \"" << optarg << "\" to float!" << std::endl;
                    xStopWithError = true;
                } else {
                    if (_DEBUG_) std::cerr << "FactorX: " << sTmp << std::endl;
                    scaleX = stod(sTmp);
                    if (scaleX < 0.01) {
                        std::cerr << "scaling-factor negative or too small: " << sTmp << std::endl;
                        xStopWithError = true;
                    }
                }
                break;
            case 'y':
                xScaleElement = true;
                sTmp = std::string(optarg);
                CheckForDoubleString(sTmp);
                if (sTmp == "WontWork"){
                    std::cerr << "could not convert \"" << optarg << "\" to float!" << std::endl;
                    xStopWithError = true;
                } else {
                    if (_DEBUG_) std::cerr << "FactorY: " << sTmp << std::endl;
                    scaleY = stod(sTmp);
                    if (scaleY < 0.01) {
                        std::cerr << "scaling-factor negative or too small: " << sTmp << std::endl;
                        xStopWithError = true;
                    }
                }
                break;
            case 'X':
                xMoveElement = true;
                sTmp = std::string(optarg);
                CheckForDoubleString(sTmp);
                if (sTmp == "WontWork"){
                    std::cerr << "could not convert \"" << optarg << "\" to float!" << std::endl;
                    xStopWithError = true;
                } else {
                    if (_DEBUG_) std::cerr << "MoveX: " << sTmp << std::endl;
                    moveX = stod(sTmp);
                    if (std::abs(moveX) < 0.01) {
                        std::cerr << "delta-value too small: " << sTmp << std::endl;
                        xStopWithError = true;
                    }
                }
                break;
            case 'Y':
                xMoveElement = true;
                sTmp = std::string(optarg);
                CheckForDoubleString(sTmp);
                if (sTmp == "WontWork"){
                    std::cerr << "could not convert \"" << optarg << "\" to float!" << std::endl;
                    xStopWithError = true;
                } else {
                    if (_DEBUG_) std::cerr << "MoveY: " << sTmp << std::endl;
                    moveY = stod(sTmp);
                    if (std::abs(moveY) < 0.01) {
                        std::cerr << "delta-value too small: " << sTmp << std::endl;
                        xStopWithError = true;
                    }
                }
                break;
            case '?':
                std::cerr << " * * * there were non-handled option(s)!"<< std::endl;
                xStopWithError = true;
                break;
        }
    }

    if (_DEBUG_) std::cerr << "optind=" << optind << "; argc="<<argc << std::endl;
    // are there "non-option-Arguments"?
    int iDiff = argc - optind;
    if (optind < argc) {
        if (_DEBUG_) std::cerr << "non-option ARGV-elements:" << std::endl;
        while (optind < argc) {
            if (_DEBUG_) std::cerr << optind << ": " << argv[optind] << std::endl;
            optind++;
        }
        if (_DEBUG_) std::cerr << std::endl;
    }
    // return number of non-option-arguments:
    return iDiff;
}
/******************************************************************************/


/******************************************************************************/
void PrintHelp(const std::string &s, const std::string &v){
    std::stringstream ss;
    ss << std::filesystem::path(s).filename().stem();  // without extension
    std::string sExeName = ss.str();
    std::cout << std::endl
    << sExeName << " version " << v << " needs arguments!" << std::endl
    << "\n"
    << "usage:" << std::endl
    << sExeName << "  [options]  FILENAME\n"
    << "\n"
    << "   -i | --stdin     input-data is read from stdin, a given filename is  \n"
    << "                    ignored and scaled element will be written to stdout\n"
    << "   -o | --stdout    output will be written to stdout                    \n"
    << "   -F VALUE         or                                                  \n"
    << "   --factor VALUE   factor for both directions (x, y, rx, height, ...)  \n"
    << "   -x VALUE         or                                                  \n"
    << "   --factorx VALUE  factor for x-values (x, rx, width, ...)             \n"
    << "   -y VALUE         or                                                  \n"
    << "   --factory VALUE  factor for y-values (y, ry, height, ...)            \n"
    << "   -X VALUE         or                                                  \n"
    << "   --movex VALUE    move in x-direction after scaling                   \n"
    << "   -Y VALUE         or                                                  \n"
    << "   --movey VALUE    move in y-direction after scaling                   \n"
    << "   -f FILENAME      or                                                  \n"
    << "   --file FILENAME  the file that will be used                          \n"
    << "   -d VALUE         or                                                  \n"
    << "   --decimals VALUE number of decimals for float-values in output       \n"
    << "   -h | --help      show this help                                      \n"
    << "\n"
    << "  there are also some \"long-opt\"-only options:                        \n"
    << "\n"
    << "  \"--toSVG\"              creates data for a Scalable-Vector-Graphic   \n"
    << "                         instead of a QElectroTech-element              \n"
    << "  \"--RemoveAllTerminals\" removes all terminals from the element       \n"
    << "                         (useful for front-views or \"thumbnails\")     \n"
    << "  \"--FlipHorizontal\"     flips all graphical elements horizontally    \n"
    << "                         (useful during creation of elements)           \n"
    << "  \"--FlipVertical\"       flips all graphical elements vertically      \n"
    << "                         (useful during creation of elements)           \n"
    << "  \"--Rot90\"              rotate element clockwise by 90 degree        \n"
    << "                         (useful during creation of elements)           \n"
    << "  \"--OptimizeArcs\"       Overlapping and adjacent arcs are combined.  \n"
    << "                         360° arcs are converted to ellipses.           \n"
    << "  \"--FixFonts\"           replace every font that is not delivered     \n"
    << "                         by QElectroTech by one of Liberation Sans,     \n"
    << "                         Liberation Serif or Liberation Mono            \n"
    << "  \"--OnlyFixFonts\"       NO scaling or moving - only replace fonts    \n"
    << "                         that are not delivered by QElectroTech by one  \n"
    << "                         of Liberation Sans, -Serif or -Mono. Use with  \n"
    << "                         \"--OverwriteOriginal\" to not create a new file. \n"
    << "  \"--OnlyCleanMeta\"      NO scaling or moving - sort names and        \n"
    << "                         delete empty elementInformation                \n"
    << "  \"--OverwriteOriginal\"  the original file is replaced by scaled one  \n"
    << "                         (CAUTION: Be careful with this option!)        \n"
    << "\n"
    << "As always with free software: Use it at your own risk!                \n\n";
}
/******************************************************************************/




/******************************************************************************/
bool CheckUUIDs(void) {
    uint64_t u64DynTextsOrg = lsUUIDsDynTexts.size();
    lsUUIDsDynTexts.sort();
    lsUUIDsDynTexts.unique();
    xDynTextsUUIDsUnique = (lsUUIDsDynTexts.size() == u64DynTextsOrg);
    if (xDynTextsUUIDsUnique == false) {
        std::cerr << " * * UUIDs of dynamic_texts are not unique: Create new ones! * *\n";
    }
    uint64_t u64TerminalsOrg = lsUUIDsTerminals.size();
    lsUUIDsTerminals.sort();
    lsUUIDsTerminals.unique();
    xTerminalsUUIDsUnique = (lsUUIDsTerminals.size() == u64TerminalsOrg);
    if (xTerminalsUUIDsUnique == false) {
        std::cerr << " * * UUIDs of terminals are not unique: Create new ones! * *\n";
    }
    return (xDynTextsUUIDsUnique && xTerminalsUUIDsUnique);
}
/******************************************************************************/



/******************************************************************************/
void ProcessDirFile(pugi::xml_node doc) {
    NamesList Namen;
    Namen.ReadFromPugiNode(doc.child("qet-directory").child("names"));
    Namen.WriteToPugiNode(doc.child("qet-directory").child("names"));
    //
}
/******************************************************************************/



/******************************************************************************/
void ProcessOnlyFontsOfElement(pugi::xml_node doc) {
    // alle Nodes durchgehen, aber nur Text-Nodes bearbeiten – wir starten also bei Node "description":
    pugi::xml_node node = doc.child("definition").child("description").first_child();
    for (; node; node = node.next_sibling()) {
        if ((std::string(node.name())) == "text") {
            ElmtText text;
            text.ReadFromPugiNode(node);
            if (text.CheckFont() == false) {
                uiFontsReplaced++;
                text.WriteToPugiNode(node, decimals);
            }
        }
        if ((std::string(node.name())) == "dynamic_text") {
            ElmtDynText dyntext;
            dyntext.ReadFromPugiNode(node);
            if (dyntext.CheckFont() == false) {
                uiFontsReplaced++;
                dyntext.WriteToPugiNode(node, decimals);
            }
        }
    }
    if (uiFontsReplaced > 0) // die UUID des Elements muss erneuert werden:
        doc.child("definition").child("uuid").attribute("uuid").set_value(("{" + CreateUUID(false) + "}"));
}
/******************************************************************************/



/******************************************************************************/
void ProcessElement(pugi::xml_node doc) {
    RectMinMax ElmtMinMax; // for Re-Calc of DefinitionLine!

    // create or renew element's uuid:
    if (!(doc.child("definition").child("uuid"))) {
        if (_DEBUG_) std::cerr << "Erstelle Element-UUID!\n" ;
        doc.child("definition").prepend_child("uuid");
        doc.child("definition").child("uuid").append_attribute("uuid").set_value(("{" + CreateUUID(false) + "}"));
    } else {
        if (xOnlyCleanMeta == false) {
            // wenn bei bestehenden Elementen nur die Texte sortiert werden, keine neue UUID: "Es ändert sich ja nix!"
            if (_DEBUG_) std::cerr << "Aktualisiere vorhandene Element-UUID!\n" ;
            doc.child("definition").child("uuid").attribute("uuid").set_value(("{" + CreateUUID(false) + "}"));
        }
    }
    // wenn die Anschlüsse alle weg sollen...
    if (xRemoveAllTerminals==true) {
        if (_DEBUG_) std::cerr << "change \"link_type\" to \"thumbnail\"" << std::endl;
        doc.child("definition").attribute("link_type").set_value("thumbnail");
        while(doc.child("definition").child("description").remove_child("terminal"));
        }
    // wir lesen die Bauteil-Namen, um nach Sprache zu sortieren
    NamesList Namen;
    Namen.ReadFromPugiNode(doc.child("definition").child("names"));
    Namen.WriteToPugiNode(doc.child("definition").child("names"));
    // Gibt es eine leere Liste "kindInformations"? ---> löschen!
    if (  doc.child("definition").child("kindInformations") &&
        !(doc.child("definition").child("kindInformations").child("kindInformation"))) {
        std::cerr << "no \"kindInformations\" --> remove node\n";
        doc.child("definition").remove_child("kindInformations");
    }
    // wir lesen die Bauteil-Informationen, um nach Namen zu sortieren
    ElementInfo EiList;
    EiList.ReadFromPugiNode(doc.child("definition").child("elementInformations"));
    EiList.WriteToPugiNode(doc.child("definition").child("elementInformations"));
    // ein wenig Werbung in eigener Sache: Programmnamen hinzufügen:
    AuthorInfo AInfo;
    AInfo.UpdatePugiNode(doc.child("definition").child("informations"));
    // in einer Schleife die Elemente bearbeiten - wir starten hier:
    pugi::xml_node node = doc.child("definition").child("description").first_child();
    // ... in a loop all parts
    if (xOnlyCleanMeta == false)
        for (; node; node = node.next_sibling()) {
        if ((std::string(node.name())) == "rect") {
            ElmtRect rect;
            rect.Clear();
            rect.ReadFromPugiNode(node);
            if (xFlipHor)  rect.Flip();
            if (xFlipVert) rect.Mirror();
            if (xRotate90) rect.Rot90();
            rect.Scale(scaleX, scaleY);
            if (xMoveElement) rect.Move(moveX, moveY);
            rect.WriteToPugiNode(node, decimals);
            ElmtMinMax.addx(rect.GetX());
            ElmtMinMax.addx(rect.GetX()+rect.GetWidth());
            ElmtMinMax.addy(rect.GetY());
            ElmtMinMax.addy(rect.GetY()+rect.GetHeight());
        }
        if ((std::string(node.name())) == "arc") {
            ElmtArc arc;
            arc.Clear();
            arc.ReadFromPugiNode(node);
            if (xFlipHor)  arc.Flip();
            if (xFlipVert) arc.Mirror();
            if (xRotate90) arc.Rot90();
            arc.Scale(scaleX, scaleY);
            if (xMoveElement) arc.Move(moveX, moveY);
            arc.Normalize();
            arc.WriteToPugiNode(node, decimals);
            ElmtMinMax.addx(arc.GetMinX());
            ElmtMinMax.addx(arc.GetMaxX());
            ElmtMinMax.addy(arc.GetMinY());
            ElmtMinMax.addy(arc.GetMaxY());
        }
        if (((std::string(node.name())) == "ellipse") || ((std::string(node.name())) == "circle")) {
            ElmtEllipse elli;
            elli.Clear();
            elli.ReadFromPugiNode(node);
            if (xFlipHor)  elli.Flip();
            if (xFlipVert) elli.Mirror();
            if (xRotate90) elli.Rot90();
            elli.Scale(scaleX, scaleY);
            if (xMoveElement) elli.Move(moveX, moveY);
            elli.WriteToPugiNode(node, decimals);
            ElmtMinMax.addx(elli.GetX());
            ElmtMinMax.addx(elli.GetX()+elli.GetWidth());
            ElmtMinMax.addy(elli.GetY());
            ElmtMinMax.addy(elli.GetY()+elli.GetHeight());
        }
        if ((std::string(node.name())) == "text") {
            ElmtText text;
            text.ReadFromPugiNode(node);
            if (xFlipHor)  text.Flip();
            if (xFlipVert) text.Mirror();
            if (xRotate90) text.Rot90();
            text.Scale(scaleX, scaleY);
            if (xMoveElement) text.Move(moveX, moveY);
            text.WriteToPugiNode(node, decimals);
            if ((xFixFonts) && (text.CheckFont() == false)) { uiFontsReplaced++; }
            if (!((text.GetText().empty()) || (text.GetText() == "_"))) {
                ElmtMinMax.addx(text.GetX()-text.GetSize());
                ElmtMinMax.addx(text.GetX()+text.GetSize());
                ElmtMinMax.addy(text.GetY()-text.GetSize());
                ElmtMinMax.addy(text.GetY()+text.GetSize());
            }
        }
        if ((std::string(node.name())) == "terminal") {
            ElmtTerminal term;
            term.ReadFromPugiNode(node);
            if (xFlipHor)  term.Flip();
            if (xFlipVert) term.Mirror();
            if (xRotate90) term.Rot90();
            term.Scale(scaleX, scaleY);
            if (xMoveElement) term.Move(moveX, moveY);
            term.WriteToPugiNode(node); // no decimals for terminals
            if (node.attribute("uuid")) {
                lsUUIDsTerminals.push_back(node.attribute("uuid").as_string());
            }
            ElmtMinMax.addx(term.GetX()-5);
            ElmtMinMax.addx(term.GetX()+5);
            ElmtMinMax.addy(term.GetY()+5);
            ElmtMinMax.addy(term.GetY()-5);
        }
        if ((std::string(node.name())) == "input") {
            ElmtInput input;
            input.ConvertToDynText(node);
        }
        if ((std::string(node.name())) == "dynamic_text") {
            ElmtDynText dyntext;
            dyntext.ReadFromPugiNode(node);
            if (xFlipHor)  dyntext.Flip();
            if (xFlipVert) dyntext.Mirror();
            if (xRotate90) dyntext.Rot90();
            dyntext.Scale(scaleX, scaleY);
            if (xMoveElement) dyntext.Move(moveX, moveY);
            dyntext.WriteToPugiNode(node, decimals);
            if (node.attribute("uuid")) {
                lsUUIDsDynTexts.push_back(node.attribute("uuid").as_string());
            }
            if ((xFixFonts) && (dyntext.CheckFont() == false)) { uiFontsReplaced++; }
            if (!((dyntext.GetText().empty()) || (dyntext.GetText() == "_"))) {
                ElmtMinMax.addx(dyntext.GetX()-dyntext.GetSize());
                ElmtMinMax.addx(dyntext.GetX()+dyntext.GetSize());
                ElmtMinMax.addy(dyntext.GetY()-dyntext.GetSize());
                ElmtMinMax.addy(dyntext.GetY()+dyntext.GetSize());
            }
        }
        if ((std::string(node.name())) == "line") {
            ElmtLine line;
            if (line.ReadFromPugiNode(node) == true) {
                if (xFlipHor)  line.Flip();
                if (xFlipVert) line.Mirror();
                if (xRotate90) line.Rot90();
                line.Scale(scaleX, scaleY);
                if (xMoveElement) line.Move(moveX, moveY);
                line.CleanUp(node, MinLineLength);
                line.WriteToPugiNode(node, decimals);
                if (line.CheckIndex(node.name()) == true) {
                    ElmtMinMax.addx(line.GetMinX());
                    ElmtMinMax.addx(line.GetMaxX());
                    ElmtMinMax.addy(line.GetMinY());
                    ElmtMinMax.addy(line.GetMaxY());
                } else { node.set_name("LINE_NodeToDelete"); }
            } else {
                // Invalid line will be ignored and deleted later!
                node.set_name("LINE_NodeToDelete");
            }
        }
        if ((std::string(node.name())) == "polygon") {
            ElmtPolygon poly;
            if (poly.ReadFromPugiNode(node) == true) {
                if (xFlipHor)  poly.Flip();
                if (xFlipVert) poly.Mirror();
                if (xRotate90) poly.Rot90();
                poly.Scale(scaleX, scaleY);
                if (xMoveElement) poly.Move(moveX, moveY);
                poly.CleanUp(node, MinLineLength);
                poly.WriteToPugiNode(node, decimals);
                if (poly.CheckIndex(node.name()) == true) {
                    ElmtMinMax.addx(poly.GetMinX());
                    ElmtMinMax.addx(poly.GetMaxX());
                    ElmtMinMax.addy(poly.GetMinY());
                    ElmtMinMax.addy(poly.GetMaxY());
                } else { node.set_name("POLYGON_NodeToDelete"); }
            } else {
                // Invalid polygon will be ignored and deleted later!
                node.set_name("POLYGON_NodeToDelete");
            }
        }
    }
    // Cleanup the QET-Element by removing invalid parts:
    while(doc.child("definition").child("description").remove_child("LINE_NodeToDelete"));
    while(doc.child("definition").child("description").remove_child("POLYGON_NodeToDelete"));
    // die UUIDs prüfen, ob sie denn wirklich "unique" sind:
    if (CheckUUIDs() == false) {
        // in einer Schleife die UUIDs der Elemente bearbeiten:
        node = doc.child("definition").child("description").first_child();
        for (; node; node = node.next_sibling())
        {
            if (((std::string(node.name())) == "terminal") && (xTerminalsUUIDsUnique == false)) {
                std::string uuid = "{" + CreateUUID(false) + "}";
                node.attribute("uuid").set_value(uuid);
            }
            if (((std::string(node.name())) == "dynamic_text") && (xDynTextsUUIDsUnique == false)) {
                std::string uuid = "{" + CreateUUID(false) + "}";
                node.attribute("uuid").set_value(uuid);
            }
        }
    }
    // die Listen der UUIDs werden nicht mehr benötigt: leeren!
    lsUUIDsDynTexts.clear();
    lsUUIDsTerminals.clear();
    // die definitionLine muss angepasst werden, wenn grafische Elemente verändert werden:
    if (xOnlyCleanMeta == false) {
        DefinitionLine defline;
        defline.ReadFromPugiNode(doc.child("definition"));
        defline.ReCalc(ElmtMinMax);
        defline.WriteToPugiNode(doc.child("definition"));
    }
}
/******************************************************************************/



/******************************************************************************/
std::string ToSVG(pugi::xml_node node) {
    std::string s;
    s += "<svg xmlns=\"http://www.w3.org/2000/svg\"\n";
    s += "     xmlns:xlink=\"http://www.w3.org/1999/xlink\"\n";
    node = node.child("definition");
    // in der DefinitionLine stehen die Abmessungen drin:
    DefinitionLine DefLine;
    DefLine.ReadFromPugiNode(node);
    // Daten für Abmessungen aus Definition-Line:
    s += "     width=\"" + FormatValue(DefLine.GetWidth(), 3);
    s += "\" height=\"" + FormatValue(DefLine.GetHeight(), 3) + "\">\n";
    // hier die Definition von "terminal", falls im Element vorhanden:
    if (node.child("description").child("terminal")) {
        s += "  <defs>\n";
        s += "    <g id=\"terminal\" stroke-width=\"1\" stroke-linecap=\"square\">\n";
        s += "      <line x1=\"0\" y1=\"0\" x2=\"0\" y2=\"4\" stroke=\"#0000FF\" />\n";
        s += "      <line x1=\"0\" y1=\"1\" x2=\"0\" y2=\"4\" stroke=\"#FF0000\" />\n";
        s += "    </g>\n";
        s += "  </defs>\n";
    }
    // dann weiter mit der Gruppierung der Elemente inklusive Verschiebung mit Daten aus Definition-Line:
    // da drin auch die allgemeingültige Anweisung für "stroke-linecap=(butt|round|square)" bei QET: square
    s += "  <g transform=\"translate(" + std::to_string(DefLine.Gethotspot_x());
    s += "," + std::to_string(DefLine.Gethotspot_y()) + ")\" stroke-linecap=\"square\">\n";
    // Hier nun die Schleife für die grafischen Elemente
    // edit the graphical elements of the QET-Element:
    node = node.child("description").first_child();
    // ... in a loop
    for (; node; node = node.next_sibling())
    {   //std::cout << ".";
        if ((std::string(node.name())) == "rect") {
            ElmtRect rect;
            rect.Clear();
            rect.ReadFromPugiNode(node);
            s += "    "; s += rect.AsSVGstring(decimals); s += "\n";
        }
        if ((std::string(node.name())) == "text") {
            ElmtText text;
            text.Clear();
            text.ReadFromPugiNode(node);
            s += "    "; s += text.AsSVGstring(decimals); s += "\n";
        }
        if ((std::string(node.name())) == "dynamic_text") {
            ElmtDynText dyntext;
            dyntext.Clear();
            dyntext.ReadFromPugiNode(node);
            s += "    "; s += dyntext.AsSVGstring(decimals); s += "\n";
        }
        if (((std::string(node.name())) == "ellipse") || ((std::string(node.name())) == "circle")) {
            ElmtEllipse elli;
            elli.Clear();
            elli.ReadFromPugiNode(node);
            s += "    "; s += elli.AsSVGstring(decimals); s += "\n";
        }
        if ((std::string(node.name())) == "terminal") {
            ElmtTerminal term;
            term.Clear();
            term.ReadFromPugiNode(node);
            s += "    "; s += term.AsSVGstring(decimals); s += "\n";
        }
        if ((std::string(node.name())) == "arc") {
            ElmtArc arc;
            arc.Clear();
            arc.ReadFromPugiNode(node);
            s += "    "; s += arc.AsSVGstring(decimals); s += "\n";
        }
        if ((std::string(node.name())) == "polygon") {
            ElmtPolygon pol;
            pol.Clear();
            if (pol.ReadFromPugiNode(node) == true) {
                s += "    "; s += pol.AsSVGstring(decimals); s += "\n";
            } else {
                s += "    INVALID Polygon in Element-File\n";
            }
        }
        if ((std::string(node.name())) == "line") {
            ElmtLine lin;
            lin.Clear();
            if (lin.ReadFromPugiNode(node) == true) {
                s += "    "; s += lin.AsSVGstring(decimals); s += "\n";
            } else {
                s += "    INVALID Line in Element-File\n";
            }
        }
    }
    // und nun noch die letzten schließenden Tags:
    s += "  </g>\n  Your Browser does not support inline SVG!\n</svg>";
    // FERTIG!
    return s;
}
/******************************************************************************/



/******************************************************************************/
void ReplaceSubStrings(std::string& s){
    // replace some substrings so that xml looks the same as with Qxml...
    struct ErsatzText {
        std::string sOld;
        std::string sNew;
    };
    std::vector<ErsatzText> vsReplacements {
            {{" />\n"},{"/>\n"}},
            {{"<text/>"},{"<text></text>"}},
    };
    for (const ErsatzText &t: vsReplacements) {
        //if (t.sOld.length()>4) std::cerr << "Texte: " << t.sOld << " | " << t.sNew << "\n";
        while (s.find(t.sOld) != std::string::npos) {
            s.replace(s.find(t.sOld), t.sOld.size(), t.sNew);
        }
    }
}
/******************************************************************************/

#endif  //#ifndef MAIN_H
