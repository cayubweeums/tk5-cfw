#include <stdio.h>
int __android_log_print(int p, const char *t, const char *f, ...) {
  (void)p; (void)t; (void)f; return 0;
}
int __android_log_write(int p, const char *t, const char *msg) {
  (void)p; (void)t; (void)msg; return 0;
}
