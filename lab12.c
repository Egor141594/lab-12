#include <stdio.h>
#include <stddef.h>
#include <stdint.h>

#define SIZE(T) do { T pair[2]; printf(#T " = %zu\n", (size_t)((uintptr_t)&pair[1] - (uintptr_t)&pair[0])); } while (0)

#define STEP(T) do { \
    T pair[2] = {1, 0}, *ptr = &pair[0]; \
    printf(#T ": %ptr %g", (void*)ptr, (double)*ptr); \
    ptr++; \
    printf(" -> %ptr %g (+%zu bytes)", (void*)ptr, (double)*ptr, sizeof *ptr); \
    ptr--; \
    printf(" -> %ptr %g\n", (void*)ptr, (double)*ptr); \
} while (0)

void bytes(const void *x, size_t n)
{
    const unsigned char *p = x;
    for (size_t i = 0; i < n; i++) printf("%02X ", p[i]);
    puts("");
}

int main(void)
{
    float pi = 3.14159f, *p1 = &pi, *p2 = &pi;
    float a[10] = {1.1f,2.2f,3.3f,4.4f,5.5f,6.6f,7.7f,8.8f,9.9f,11};
    float *p = a;
    int x = 12345;
    float y = 12345;
    double z = 12345;
    unsigned short one = 1;

    printf("char* %zu, int* %zu, double* %zu\n", sizeof(char*), sizeof(int*), sizeof(double*));
    printf("p1 %p %g, p2 %p %g\n", (void*)p1, *p1, (void*)p2, *p2);
    STEP(int);
    STEP(double);
    STEP(char);
    STEP(long double);
    STEP(unsigned short);
    STEP(_Bool);

    printf("%p %p %p\n", (void*)a, (void*)&a[0], (void*)&a);
    p++;
    printf("%p %g\n", (void*)p, *p);
    p += 4;
    printf("%p %g\n", (void*)p, *p);
    p -= 2;
    printf("%p %g\n", (void*)p, *p);
    for (p = a; p < a+10; p += 2) printf("%g ", *p);
    puts("");
    for (p = a+10; p > a; ) printf("%g ", *--p);
    puts("");

    puts(*(unsigned char*)&one ? "little-endian" : "big-endian");
    printf("int: "); bytes(&x, sizeof x);
    printf("float: "); bytes(&y, sizeof y);
    printf("double: "); bytes(&z, sizeof z);

    SIZE(char);
    SIZE(short int);
    SIZE(unsigned short int);
    SIZE(int);
    SIZE(unsigned char);
    SIZE(wchar_t);
    SIZE(long long int);
    SIZE(size_t);
    SIZE(float);
    SIZE(double);
    SIZE(signed int);
    SIZE(long double);
    return 0;
}
