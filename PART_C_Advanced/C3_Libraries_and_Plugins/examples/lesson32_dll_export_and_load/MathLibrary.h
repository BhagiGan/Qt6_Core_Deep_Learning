#ifndef MATHLIBRARY_H
#define MATHLIBRARY_H

#ifdef _WIN32
    #ifdef MATHLIBRARY_BUILD
        #define MATHLIBRARY_API __declspec(dllexport)
    #else
        #define MATHLIBRARY_API __declspec(dllimport)
    #endif
#else
    #define MATHLIBRARY_API
#endif

extern "C" MATHLIBRARY_API int add(int a, int b);

#endif
