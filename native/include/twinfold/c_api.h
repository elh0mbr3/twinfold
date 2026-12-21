#pragma once

#if defined(_WIN32)
#   if defined(TWINFOLD_BUILDING_DLL)
#       define TF_API __declspec(dllexport)
#   else
#       define TF_API __declspec(dllimport)
#   endif
#else
#   define TF_API __attribute__((visibility("default")))
#endif

#ifdef __cplusplus
extern "C" {
#endif

TF_API const char *tf_version(void);

#ifdef __cplusplus
}
#endif