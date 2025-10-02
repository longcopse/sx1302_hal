#ifndef PF_THREAD_WRAP_H
#define PF_THREAD_WRAP_H

#include <pthread.h>

#ifndef THREAD_STACK_SIZE
#define THREAD_STACK_SIZE (2 * 1024 * 1024) /* 2 MiB */
#endif

static inline int pf_create_thread(pthread_t *thr,
                                   void *(*fn)(void *),
                                   void *arg)
{
    pthread_attr_t attr;
    int rc = pthread_attr_init(&attr);
    if (rc) return rc;
    rc = pthread_attr_setstacksize(&attr, THREAD_STACK_SIZE);
    if (rc) { pthread_attr_destroy(&attr); return rc; }
    rc = pthread_create(thr, &attr, fn, arg);
    pthread_attr_destroy(&attr);
    return rc;
}

/* Redirect all pthread_create calls that follow this include */
#undef pthread_create
#define pthread_create(thr, attr, fn, arg) pf_create_thread((thr), (fn), (arg))

#endif /* PF_THREAD_WRAP_H */
