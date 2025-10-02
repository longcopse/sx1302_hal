#ifndef THREAD_STACK_HELPER_H
#define THREAD_STACK_HELPER_H

#include <pthread.h>
#include <stddef.h>

#ifndef THREAD_STACK_SIZE
// 2 MiB
#define THREAD_STACK_SIZE (2 * 1024 * 1024)
#endif

static inline int create_thread_with_stack(pthread_t *thr,
                                           void *(*fn)(void *),
                                           void *arg,
                                           size_t stack_size) {
    pthread_attr_t attr;
    int rc = pthread_attr_init(&attr);
    if (rc) return rc;
    rc = pthread_attr_setstacksize(&attr, stack_size);
    if (rc) { pthread_attr_destroy(&attr); return rc; }
    rc = pthread_create(thr, &attr, fn, arg);
    pthread_attr_destroy(&attr);
    return rc;
}

// Drop-in macro so existing calls don't need refactoring
#define pthread_create(thr, attr, fn, arg) \
    create_thread_with_stack((thr), (fn), (arg), THREAD_STACK_SIZE)

#endif
