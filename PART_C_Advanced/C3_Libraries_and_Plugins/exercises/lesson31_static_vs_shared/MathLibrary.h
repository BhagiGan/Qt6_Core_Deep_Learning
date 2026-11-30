#ifndef MATHLIBRARY_EXERCISE_H
#define MATHLIBRARY_EXERCISE_H

// Note for Build B (SHARED on Windows/MSVC):
// Exporting symbols across a DLL boundary requires __declspec(dllexport) when building the DLL
// and __declspec(dllimport) when consuming it (or CMake's GenerateExportHeader / Qt's Q_DECL_EXPORT).
class MathLibrary {
public:
    static int add(int a, int b);
};

#endif
