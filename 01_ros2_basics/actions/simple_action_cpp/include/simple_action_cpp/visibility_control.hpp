#ifndef SIMPLE_ACTION_CPP__VISIBILITY_CONTROL_HPP_
#define SIMPLE_ACTION_CPP__VISIBILITY_CONTROL_HPP_

#ifdef __cplusplus
extern "C"
{
#endif

// This logic was borrowed (then namespaced) from the examples on the gcc wiki:
//     https://gcc.gnu.org/wiki/Visibility

#if defined _WIN32 || defined __CYGWIN__
  #ifdef __GNUC__
    #define SIMPLE_ACTION_CPP_EXPORT __attribute__ ((dllexport))
    #define SIMPLE_ACTION_CPP_IMPORT __attribute__ ((dllimport))
  #else
    #define SIMPLE_ACTION_CPP_EXPORT __declspec(dllexport)
    #define SIMPLE_ACTION_CPP_IMPORT __declspec(dllimport)
  #endif
  #ifdef SIMPLE_ACTION_CPP_BUILDING_DLL
    #define SIMPLE_ACTION_CPP_PUBLIC ACTION_TUTORIAL_CPP_EXPORT
  #else
    #define SIMPLE_ACTION_CPP_PUBLIC ACTION_TUTORIAL_CPP_IMPORT
  #endif
  #define SIMPLE_ACTION_CPP_PUBLIC_TYPE ACTION_TUTORIAL_CPP_PUBLIC
  #define SIMPLE_ACTION_CPP_LOCAL
#else
  #define SIMPLE_ACTION_CPP_EXPORT __attribute__ ((visibility("default")))
  #define SIMPLE_ACTION_CPP_IMPORT
  #if __GNUC__ >= 4
    #define SIMPLE_ACTION_CPP_PUBLIC __attribute__ ((visibility("default")))
    #define SIMPLE_ACTION_CPP_LOCAL  __attribute__ ((visibility("hidden")))
  #else
    #define SIMPLE_ACTION_CPP_PUBLIC
    #define SIMPLE_ACTION_CPP_LOCAL
  #endif
  #define SIMPLE_ACTION_CPP_PUBLIC_TYPE
#endif

#ifdef __cplusplus
}
#endif

#endif  // SIMPLE_ACTION_CPP__VISIBILITY_CONTROL_HPP_