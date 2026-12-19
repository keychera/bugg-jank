#ifdef _WIN32
  #define EXPORT __declspec(dllexport)
#else
  #define EXPORT
#endif

#ifdef __cplusplus
extern "C" {
#endif

EXPORT int use_itoa();

#ifdef __cplusplus
}
#endif