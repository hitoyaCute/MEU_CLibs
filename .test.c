#include "arrays/whatever_array.h"

// #include "arrays/dynarr.h"
// #include "Map/LinearMap.h"

#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>


typedef struct bigint_impl {
    uint64_t *items;
    uint32_t count;
    uint32_t capacity;
} BigInt;
void bigint_copy(BigInt *a, const BigInt b) {
    assert(a != 0);
    a->count = 0;
    for (uint64_t i = 0; i < b.count; ++i) {
        whatever_array_append(a, b.items[i]);
    }
}


static inline void u64_mul(const uint64_t a,const uint64_t b,uint64_t*restrict u,uint64_t*restrict l){unsigned __int128 x=(unsigned __int128)a*b;*l=(uint64_t)x;*u=(uint64_t)(x>>64);}

void print_bigint(const BigInt a) {
    printf("|");
    for (uint64_t i = 0; i < a.count; ++i) {
        printf("%lu|", a.items[a.count - i - 1]);
    }
    puts("");
}

void bigint_sum(const BigInt a, const BigInt b, BigInt *sum) {
    assert(sum != 0);
    const uint64_t n = a.count < b.count ? a.count : b.count;

    sum->count = 0;
    unsigned int carry = 0;
    for (uint64_t i = 0; i < n; ++i) {
        unsigned long next_carry;
        whatever_array_append(
            sum, __builtin_addcl(a.items[i], b.items[i], carry, &next_carry));
        carry = next_carry;
    }

    if (a.count < b.count) {
        for (uint64_t i = n; i < b.count; ++i) {
            unsigned long next_carry;
            whatever_array_append(
                sum, __builtin_addcl(0, b.items[i], carry, &next_carry));
            carry = next_carry;
        }
    } else if (a.count > b.count) {
        for (uint64_t i = n; i < a.count; ++i) {
            unsigned long next_carry;
            whatever_array_append(
                sum, __builtin_addcl(0, a.items[i], carry, &next_carry));
            carry = next_carry;
        }
    }
    if (carry) whatever_array_append(sum, 1);
}

void bigint_add(BigInt *a, const BigInt b) {
    assert(a != 0);
    const uint64_t n = a->count < b.count ? a->count : b.count;
    unsigned int carry = 0;
    for (uint64_t i = 0; i < n; ++i) {
        unsigned long next_carry;
        a->items[i] =
            __builtin_addcl(a->items[i], b.items[i], carry, &next_carry);
        carry = next_carry;
    }

    if (a->count < b.count) {
        for (uint64_t i = n; i < b.count; ++i) {
            unsigned long next_carry;
            whatever_array_append(
                a, __builtin_addcl(0, b.items[i], carry, &next_carry));
            carry = next_carry;
        }
    }
    if (carry) whatever_array_append(a, 1);
}

// karatsuba multiplication, assuming a and b are never empty
void bigint_karatsubaMultiplication(const BigInt a, const BigInt b, BigInt* product) {
    product->count = 0;
    // 0 * 0 or x * 0 or 0 * x -> 0
    if (a.count == 0 || b.count == 0) {whatever_array_append(product, 0);return;}
    size_t size = a.count > b.count ? a.count: b.count;
    BigInt A, q, C, B;
    /*   12
     * * 34 
     * ----
     * 
     *  A <- 1*3
     *  C <- 2*4
     *  q <- (1+2) * (3+4)
     *  B <- q - A - C
     *
     *  AA00
     *   BB0
     * +  CC
     * -----*/
    if (size == 1) {
        whatever_array_append(product, 0);
        whatever_array_append(product, 0);
        u64_mul(a.items[0], b.items[0], product->items+0, product->items+1);
        return;
    }
    // cut a to 1 and 2
    const int a0_width = a.count/2;
    const int a1_width = a.count-a0_width;
    // cut b to 3 and 4
    const int b0_width = b.count/2;
    const int b1_width = b.count-b0_width;
    
    // A <- 1*3
    bigint_karatsubaMultiplication((BigInt){a.items,a0_width}, (BigInt){a.items+a0_width,a1_width}, &A);

    // C <- 2*4
    bigint_karatsubaMultiplication((BigInt){b.items,a1_width}, (BigInt){b.items+b0_width,b1_width}, &B);

    BigInt q0, q1;
    bigint_sum((BigInt){a.items, a0_width}, (BigInt){a.items+a0_width,a1_width}, &q0); // (1+2)
    bigint_sum((BigInt){b.items, b0_width}, (BigInt){b.items+b0_width,b1_width}, &q1); // (3+4)
    whatever_array_free(&q0); whatever_array_free(&q1); // free
    // q0 * q1
    bigint_karatsubaMultiplication(q0, q1, &q);



    // free the tempotary bigints
    whatever_array_free(&A);
    whatever_array_free(&C);
    whatever_array_free(&q);
    whatever_array_free(&B);
}


void bigint_product(const BigInt a, const BigInt b, BigInt* product) {
    ///  12345
    ///x 67890
    ///  
    ///  12   C = 2*4
    ///  34   A = 1*3, q = (1+2) * (3+4), B = C - q - A
    ///----
    ///AA00
    ///  CC
    /// BB0
}
void bigint_mul(BigInt *a, const BigInt b) {
    BigInt temp;

    whatever_array_free(&temp);
}



void bigint_factorial(uint64_t n, BigInt* output, BigInt* buff) {
    // f(x) = x * f(x-1)
    if (n == 0 || n == 1) {
        output->count = 0;
        whatever_array_append(output, 1);
        return;
    }
}
// √
// 0 = same
// 1 = not same
// 2 = str0 is larger
// 3 = str1 is larger
#define str_cmp(str0, str1) ({                                             \
    const char *view0 = (str0);                                            \
    const char *view1 = (str1);                                            \
    char out = 0;                                                          \
    while (1) {                                                            \
        if ((*view0 != 0) && (*view1 == 0)) {                              \
            out = 2;                                                       \
            break;                                                         \
        } else if ((*view0 == 0) && (*view1 != 0)) {                       \
            out = 3;                                                       \
            break;                                                         \
        } else if ((*view0 != *view1)) {                                   \
            out = 1;                                                       \
            break;                                                         \
        } else if ((*view0 == 0) && (*view1 == 0))                         \
            break;                                                         \
        view0++;                                                           \
        view1++;                                                           \
    }                                                                      \
    out;                                                                   \
})
int main(void) {
    // test dynarr
    // _internal_testing_dynarr_kkzq4x33mqvn3ubpcfm1qhcipys0k5t9szsm9uicr5zdwqtzqd();
    // _internal_testing_LinearMap_kyjh4imfqvni2hc40ftgctvqbgdmop7ghk5whux1rvoddy313u();
    //

    BigInt a = {0};
    BigInt b = {0};
    BigInt c = {0};
    printf("sus\n");
    whatever_array_append(&a, 0);
    whatever_array_append(&b, 1);
    for (int i = 0; i < 255; ++i) {
        print_bigint(a);
        bigint_sum(a, b, &c); // uint64_t c = a + b;
        bigint_copy(&a, b);   // a = b;
        bigint_copy(&b, c);   // b = c;
    }
    a.count = b.count = c.count = 0;
    const char* str = "√1";
    printf("%d\n", str_cmp(str, "√"));
    str = "a1";
    printf("%d\n", str_cmp(str, "a1234"));

    whatever_array_free(&a);
    whatever_array_free(&b);
    whatever_array_free(&c);
    return EXIT_SUCCESS;
}
