// vim: ft=c
/*
 * slot map, a map where we map indx to a item like a array but
 * the index is stable and unchanging, and we have the ability to
 * mark a index to be dead
 *
 * this map works by having 3 container type, ID, Index, Data
 * where:
 *     Index - or data index stores the element index to be used
 *     ID    - stores the data index of the element
 *     Data  - stores the actual data
 *
 *
 * here's a diagram describing the relation of Index and Data
 * the Index is maped with a Data where 0th element is maped
 * on 3 and "dasfd" corespondingly on Index and Data
 * structure
 *    IDX ID* Data*
 *    0    3  "dasfd"
 *    1    0  "lodass"
 *    2    1  "omnhy"
 *    3    2  STALE
 *            ^ this means its allocated but not occupied
 *
 *    IDX Data Index*(interface to fetch Data)
 *    0       1
 *    1       2
 *    2       3
 *    3       0
 *
 *  on get we do this
 *  raw index -> Index[i] -> Data[Index[i]] -> output
 *
 *  on pushing data
 *  Data[length(Data)-1] = new data
 *  ID[length(Data)-1] -> output
 *
 *  on removing data
 *  raw index -> mark removed Data[i] # or could be just to decrement the
 * Data.length raw index -> swap (Data[i], Data[length(Data)-1]) raw index ->
 * swap (ID[i], ID[length(Data)-1])
 *
 *
 * source "The magic container" by Pezzza's Work (YT)
 *
 *
 * */

#ifndef INCLUDE_MAP_SLOTMAP_H_
#define INCLUDE_MAP_SLOTMAP_H_

#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define AND &&
#define OR ||
#define NOT !
typedef unsigned char BOOL;
#define TRUE (bool)(1)
#define FALSE (bool)(0)

#ifndef slotmap_key_t
#define slotmap_key_t uint32_t
#endif

#ifndef MAP_INIT_SIZE
#define MAP_INIT_SIZE 16
#endif

#define DEBUG

#ifdef DEBUG
#undef DEBUG
#define DEBUG if (1)
#else
#define DEBUG if (0)
#endif

typedef struct slotmap_header_impl {
    // used to fetch the data using raw index, data[index[i]]
    slotmap_key_t *index;
    // used to fetch the index of the data, index[i] <-> data[i]
    slotmap_key_t *id;
    // count of Indexes, used aslo as capacity
    size_t index_len;
    // count of all elements
    uint32_t data_len;
    // capacity, used also as capacity of id
    uint32_t data_capacity;
} slotmap_header;

#define _to_slotmap_header(slot_ref) (((slotmap_header *)(slot_ref)) - 1)

/////////////////////////////////////////////////////////////////////////////
/// initialize a slot map, PLEASE USE SlotMap_free TO FREE AND NOT LEAK STUFF
///
/// param:
/// slot_ref  - reference to the map object
/// size      - initial size
/////////////////////////////////////////////////////////////////////////////
#define slotmap_init(slot_ref, size)                                                                              \
    do {                                                                                                          \
        DEBUG printf("performing init...\n");                                                                     \
        if ((slot_ref) != NULL) {                                                                                 \
            fprintf(stderr, "attempt to double initialize\n");                                                    \
            exit(-1);                                                                                             \
        }                                                                                                         \
                                                                                                                  \
        slotmap_header *header = malloc(sizeof(*header) + sizeof(*(slot_ref)) * size);                            \
        header->id = malloc(sizeof(*header->id) * size);                                                          \
        header->data_len = 0;                                                                                     \
        header->data_capacity = size;                                                                             \
                                                                                                                  \
        header->index = malloc(sizeof(*header->index) * size);                                                    \
        header->index_len = size;                                                                                 \
        /* setting default value to the id and index */                                                           \
        for (size_t i = 0; i < size; i++) {                                                                       \
            header->index[i] = i;                                                                                 \
            header->id[i] = i;                                                                                    \
        }                                                                                                         \
        (slot_ref) = (void *)(header + 1);                                                                        \
    } while (0)

/////////////////////////////////////////////////////////////////////////////
/// free the SLotMap data and its members then zerro the slotmap reference
/////////////////////////////////////////////////////////////////////////////
#define slotmap_free(slot_ref)                                                                                    \
    do {                                                                                                          \
        DEBUG printf("performing free...\n");                                                                     \
        assert(slot_ref != 0 && "double free");                                                                   \
        slotmap_header *header = _to_slotmap_header((slot_ref));                                                  \
        free(header->index);                                                                                      \
        free(header->id);                                                                                         \
        free(header);                                                                                             \
        (slot_ref) = NULL;                                                                                        \
    } while (0)

/////////////////////////////////////////////////////////////////////////////
///
/////////////////////////////////////////////////////////////////////////////

static void test_ajnoafnanafljjanflan() {
    int *int_slot = 0;
    slotmap_init(int_slot, 15);


    slotmap_free(int_slot);
}

#undef AND
#undef OR
#undef NOT
#undef MAP_INIT_SIZE
#undef TRUE
#undef FALSE
#undef DEBUG

#endif // INCLUDE_MAP_SLOTMAP_H_
