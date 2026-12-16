/* Android bionic LIBC-versioned forwarder → real glibc libc.so.6 */
#define _GNU_SOURCE
#include <dlfcn.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

static void *real;

static void *R(void) {
  if (!real) {
    real = dlopen("libc.so.6", RTLD_NOW | RTLD_GLOBAL);
    if (!real) abort();
  }
  return real;
}

static void *sym(const char *n) {
  void *p = dlsym(R(), n);
  if (!p) {
    fprintf(stderr, "shim missing %s: %s\n", n, dlerror());
    abort();
  }
  return p;
}

void *malloc(size_t n) {
  static void *(*f)(size_t);
  if (!f) f = (void *(*)(size_t))sym("malloc");
  return f(n);
}
void free(void *p) {
  static void (*f)(void *);
  if (!f) f = (void (*)(void *))sym("free");
  f(p);
}
void *memcpy(void *d, const void *s, size_t n) {
  static void *(*f)(void *, const void *, size_t);
  if (!f) f = (void *(*)(void *, const void *, size_t))sym("memcpy");
  return f(d, s, n);
}
void *memset(void *d, int c, size_t n) {
  static void *(*f)(void *, int, size_t);
  if (!f) f = (void *(*)(void *, int, size_t))sym("memset");
  return f(d, c, n);
}
int memcmp(const void *a, const void *b, size_t n) {
  static int (*f)(const void *, const void *, size_t);
  if (!f) f = (int (*)(const void *, const void *, size_t))sym("memcmp");
  return f(a, b, n);
}
int rand(void) {
  static int (*f)(void);
  if (!f) f = (int (*)(void))sym("rand");
  return f();
}
void __stack_chk_fail(void) {
  static void (*f)(void);
  if (!f) f = (void (*)(void))dlsym(R(), "__stack_chk_fail");
  if (f) f();
  abort();
}
size_t __strlen_chk(const char *s, size_t n) {
  (void)n;
  static size_t (*f)(const char *);
  if (!f) f = (size_t (*)(const char *))sym("strlen");
  return f(s);
}
int __cxa_atexit(void (*func)(void *), void *arg, void *dso) {
  static int (*f)(void (*)(void *), void *, void *);
  if (!f) f = (int (*)(void (*)(void *), void *, void *))dlsym(R(), "__cxa_atexit");
  if (f) return f(func, arg, dso);
  (void)func; (void)arg; (void)dso;
  return 0;
}
void __cxa_finalize(void *dso) {
  static void (*f)(void *);
  if (!f) f = (void (*)(void *))dlsym(R(), "__cxa_finalize");
  if (f) f(dso);
}
