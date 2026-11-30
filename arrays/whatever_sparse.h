// vim: ft=c
#ifndef INCLUDE_ARRAYS_WHATEVER_SPARSE_H_
#define INCLUDE_ARRAYS_WHATEVER_SPARSE_H_

// simple implementation of sparse data type
// usage
#include <malloc.h>
#include <stddef.h>
#include <stdlib.h>

/////////////////////////////////////////////////////////////////////////////
/// initialize the sparse data
/////////////////////////////////////////////////////////////////////////////
#define whatever_sparse_init(sparse_ref, size)                                                                    \
    do {                                                                                                          \
        /* allocate the linear data*/                                                                             \
        (sparse_ref)->data = malloc(sizeof(*(sparse_ref)->data) * (size));                                        \
        (sparse_ref)->linear = malloc(sizeof(*(sparse_ref)->linear) * (size));                                    \
        /* allocate the sparse data or whatever you call it */                                                    \
        (sparse_ref)->sparse = malloc(sizeof(*(sparse_ref)->sparse) * (size));                                    \
        /* set sized */                                                                                           \
        (sparse_ref)->cap = (size);                                                                               \
        (sparse_ref)->lenght = 0;                                                                                 \
        (sparse_ref)->sparse_cap = (size);                                                                        \
        /* initialize sparse and linear */                                                                        \
        for (size_t i = 0; i < (size_t)(size); ++i) {                                                             \
            (sparse_ref)->sparse[i] = (sparse_ref)->linear[i] = i;                                                \
        }                                                                                                         \
    } while (0)

/////////////////////////////////////////////////////////////////////////////
///
/////////////////////////////////////////////////////////////////////////////
#define whatever_sparse_free(sparse_ref)                                                                          \
    do {                                                                                                          \
        free((sparse_ref)->data);                                                                                 \
        free((sparse_ref)->sparse);                                                                               \
        free((sparse_ref)->linear);                                                                               \
        (sparse_ref)->data = 0;                                                                                   \
        (sparse_ref)->sparse = 0;                                                                                 \
        (sparse_ref)->linear = 0;                                                                                 \
        (sparse_ref)->cap = (sparse_ref)->lenght = (sparse_ref)->sparse_cap = 0;                                  \
    } while (0)

// should be hidden, but uhh yeah
#define whatever_sparse__append_data(sparse_ref, item)                                                            \
    do {                                                                                                          \
        /* check in need some allocation */                                                                       \
        if ((sparse_ref)->cap <= (sparse_ref)->lenght) {                                                          \
            /* allocate for sparse part of the data */                                                            \
            size_t new_cap = (sparse_ref)->cap * 2; /* 2 should be fine ig.. */                                   \
            void *new_data = realloc((sparse_ref)->data, sizeof *(sparse_ref)->data * new_cap);                   \
            void *new_linear = realloc((sparse_ref)->linear, sizeof *(sparse_ref)->linear * new_cap);             \
            /* check if allocation succeed */                                                                     \
            if (new_data == 0 && new_linear == 0) {                                                               \
                fprintf(stderr, "unable to allocate more memory for sparse data\n");                              \
                exit(1);                                                                                          \
            }                                                                                                     \
            /* place the new address to the data */                                                               \
            (sparse_ref)->data = new_data;                                                                        \
            (sparse_ref)->linear = new_linear;                                                                    \
            /* populate the new part of the sparse newly allocated */                                             \
            for (size_t i = (sparse_ref)->cap; i < new_cap; ++i)                                                  \
                (sparse_ref)->linear[i] = i;                                                                      \
            (sparse_ref)->cap = new_cap;                                                                          \
        }                                                                                                         \
        (sparse_ref)->data[(sparse_ref)->lenght++] = (item);                                                      \
    } while (0)

#define whatever_sparse__sparse_subscrip(sparse_ref, index)                                                       \
    ({                                                                                                            \
        /* make sure liear[index] exist */                                                                        \
        if (index < (size_t)(sparse_ref)->sparse_cap) {                                                           \
            size_t new_cap = (sparse_ref)->sparse_cap * 2;                                                        \
            void *new_sparse = realloc((sparse_ref)->sparse, sizeof *(sparse_ref)->sparse * new_cap);             \
            /* check if allocation succeed */                                                                     \
            if (new_sparse == 0) {                                                                                \
                fprintf(stderr, "unable to allocate more momory for sparse data for linear\n");                   \
                exit(1);                                                                                          \
            }                                                                                                     \
            /* place the new address to the data */                                                               \
            (sparse_ref)->sparse = new_sparse;                                                                    \
            /* populate the unallocated part of linear */                                                         \
            for (size_t i = (sparse_ref)->sparse_cap; i < new_cap; ++i)                                           \
                (sparse_ref)->sparse[i] = i;                                                                      \
            (sparse_ref)->sparse_cap = new_cap;                                                                   \
        }                                                                                                         \
        (sparse_ref)->sparse[index];                                                                              \
    })

/////////////////////////////////////////////////////////////////////////////
/// insert method
///
/// return index on where you can find that element
/////////////////////////////////////////////////////////////////////////////
#define whatever_sparse_insert(sparse_ref, item)                                                                  \
    ({                                                                                                            \
        /* save the idex of the new item on the linear index */                                                   \
        size_t index = (sparse_ref)->linear[(sparse_ref)->lenght];                                                \
        /* append the data */                                                                                     \
        whatever_sparse__append_data((sparse_ref), (item));                                                       \
        /* check if the new address is available */                                                               \
        whatever_sparse__sparse_subscrip((sparse_ref), index);                                                    \
        index;                                                                                                    \
    })

/////////////////////////////////////////////////////////////////////////////
/// fetch method
///
/// returns reference to the element
/////////////////////////////////////////////////////////////////////////////
#define whatever_sparse_fetch(sparse_ref, index)                                                                  \
    /* if larger and equal, means [a,b,c,x,x]                                                                     \
     *       fetch 3 >= len 3            ^                                                                        \
     *  invalid data, return zero                                                                                 \
     *  */                                                                                                        \
    (whatever_sparse__sparse_subscrip((sparse_ref), (index)) >= (sparse_ref)->lenght)                             \
        ? ((void *)0)                                                                                             \
        : ((sparse_ref)->data + whatever_sparse__sparse_subscrip((sparse_ref), (index)))

typedef struct whatever_sparse_impl {
    // len = lenght, cap = cap
    int *data;
    // len = cap = lenght
    int *linear;
    // len = cap = sparse_cap
    int *sparse;
    size_t lenght;
    size_t cap;
    size_t sparse_cap;
} whatever_sparse;

static void test_INCLUDE_ARRAYS_WHATEVER_SPARSE_H_() {
    whatever_sparse sparse = {0};
    // what why
    whatever_sparse_init(&sparse, 16);
    whatever_sparse_insert(&sparse, 67);
    int *a = whatever_sparse_fetch(&sparse, 0);
    printf("%d\n", a == 0 ? 0 : *a);
    whatever_sparse_free(&sparse);
}

#endif // INCLUDE_ARRAYS_WHATEVER_SPARSE_H_
