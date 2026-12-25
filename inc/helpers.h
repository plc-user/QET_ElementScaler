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

#ifndef HELPERS_H
#define HELPERS_H

#include <iostream>     // for IO-Operations
#include <cstdint>      // int8_t, ...
#include <cmath>        // round, ...
#include <algorithm>    // all_of, ...

// für die Terminal-Größe:
#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#define VC_EXTRALEAN
#include <windows.h>
#elif defined(__linux__) || defined(__APPLE__)
#include <sys/ioctl.h>
#endif // Windows/Linux

#define _DEBUG_ 0


//
// --- function-prototype for formatted double-to-string -----------------------
//
std::string FormatValue(const double, const size_t);



//
// --- function-prototypes for UUID-validation ---------------------------------
//
enum class UUIDFormat {
    PLAIN,      // Ohne Klammern: 12345678-9abc-def0-1234-56789abcdef0
    BRACED,     // Mit Klammern: {12345678-9abc-def0-1234-56789abcdef0}
    INVALID     // Ungültiges Format
};
struct UUIDValidationResult {
    UUIDFormat format;
    std::string uuid;  // Die extrahierte UUID ohne Klammern
};
// Funktion zur Validierung einer UUID
// autoGenerate: Falls true, wird eine ungültige UUID durch eine neue zufällige UUID ersetzt
UUIDValidationResult validateUUID(const std::string& input, bool autoGenerate = false);
//UUIDValidationResult validateUUID(const std::string& input);
//
// --- END - function-prototypes for UUID-validation ---------------------------
//



//
// --- function-prototype for UUID-calculation ---------------------------------
//
const std::string CreateUUID(bool UpCase=false);

//
// --- function-prototype for removing leading zeros ---------------------------
//
// wie der Name sagt: von Strings, die Zahlen darstellen,
// werden unnütze führende Nullen entfernt. Es wird direkt
// der String bearbeitet (Übergabe als Referenz)
void RemoveLeadingZeros(std::string& s);


//
// --- function-prototype for converting text to text with HTML-entities -------
//
std::string TextToEntity(const std::string& s);


//
// --- replace all occurences of substring in string ---------------------------
//
void replaceAll(      std::string& str,   // in-place - replacement!
                const std::string& from,  // search this substring
                const std::string& to);   // replace by this one


//
// --- does the string contain a double- or int-value? -------------------------
//
void CheckForDoubleString(std::string& s);


//
// --- determine the geometry of the terminal ----------------------------------
//
void get_terminal_size(size_t&, size_t&);
size_t get_terminal_height(void);
size_t get_terminal_width(void);


//
// --- returns a string of "length" characters around "position" ---------------
//
std::string ReadPieceOfFile(const std::string file, size_t pos, const size_t length);


//
// --- "trim" remove leading and trailing whitespace from a std::string --------
//
std::string trim(const std::string& source);


//
// --- check if font is a "QET"-font – if not, replace by Liberation-font ------
//
bool IsQetFont(std::string &font);



//
// check if a string contains only digits
//
inline bool IsDigits(const std::string& str)
{
    return all_of(str.begin(), str.end(), ::isdigit);
}



//
// --- Wert auf das nächste Vielfache von 0.5f runden --------------------------
//
inline double roundTo05(const double value)
{
    return std::round(value * 2.0f) / 2.0f;
}



//
// Funktionen, die vorher auch schon da waren
//

//
// eine allgemeingültige Funktion für "int2hex" und "float2hex":
//
template <typename T>
const std::string toHex(const T inVal, const bool upCase=false, const bool withPrefix=false)
// beim Aufruf muss (!) der Datentyp angegeben werden:
// toHex<int32_t>(Int32Val)
{
    static const char tab[] = "0123456789abcdef";
    static const char TAB[] = "0123456789ABCDEF";
    uint64_t val = 0;
    // hier die Unterscheidung je nach Eingabe-Datentyp:
    if      (std::is_same<T, float>::value)  {
                  const uint32_t *fval = (uint32_t*)(&inVal);
                  val = *fval;
                  }
    else if (std::is_same<T, double>::value) {
                  const uint64_t *fval = (uint64_t*)(&inVal);
                  val = *fval;
                  }
    else
        switch (sizeof(inVal)){
            case 1: val = (uint64_t)((uint8_t)  inVal);
                    break;
            case 2: val = (uint64_t)((uint16_t) inVal);
                    break;
            case 4: val = (uint64_t)((uint32_t) inVal);
                    break;
            case 8: val =           ((uint64_t) inVal);
                    break;
            default: return "";
        }
    // ab hier wird der Wert in HEX ausgegeben:
    std::string s;
    for (int8_t i=(2*sizeof(inVal)-1); i>=0; i--) {
        if (upCase == true)
            { s += TAB[(val >> (4*i)) & static_cast<uint16_t>(0x0f)]; }
        else
            { s += tab[(val >> (4*i)) & static_cast<uint16_t>(0x0f)]; }
        }
    return (withPrefix ? "0x" : "") + s;
}

//
// mal muss man Winkel in Radiant, mal in Grad (Degree) angeben:
//

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif
//
// ab C++20 gibt es "std::numbers::pi" in #include <numbers>
//

template<class T>
inline T toRad(T d)
{
    return static_cast<T>((d * M_PI) / 180.0);
}

template<class T>
inline T toDeg(T r)
{
    return static_cast<T>((r / M_PI) * 180.0);
}


#endif  //#ifndef HELPERS_H
