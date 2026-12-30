#include <stdio.h>
#define NOMINMAX
#include <windows.h>
#include <stddef.h>
#include <stdint.h>

#define SIZE(T) do { T pair[2]; printf(#T " = %zu\n", (size_t)((uintptr_t)&pair[1] - (uintptr_t)&pair[0])); } while (0)

#define STEP(T) do { \
    T pair[2] = {1, 0}, *ptr = &pair[0]; \
    printf(#T ": %p %g", (void*)ptr, (double)*ptr); \
    ptr++; \
    printf(" -> %p %g (+%zu байт)", (void*)ptr, (double)*ptr, sizeof *ptr); \
    ptr--; \
    printf(" -> %p %g\n", (void*)ptr, (double)*ptr); \
} while (0)

void bytes(const void *x, size_t n)
{
    const unsigned char *p = x;
    for (size_t i = 0; i < n; i++) printf("%02X ", p[i]);
    puts("");
}

int main(void)
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    float pi = 3.14159f, *p1 = &pi, *p2 = &pi;
    float a[10] = {1.1f,2.2f,3.3f,4.4f,5.5f,6.6f,7.7f,8.8f,9.9f,11};
    float *p = a;
    int x = 12345;
    float y = 12345;
    double z = 12345;
    unsigned short one = 1;

    puts("1. Размеры указателей в байтах");
    printf("char* %zu, int* %zu, double* %zu\n", sizeof(char*), sizeof(int*), sizeof(double*));
    puts("2. Оба указателя хранят адрес одной переменной");
    printf("p1 %p %g, p2 %p %g\n", (void*)p1, *p1, (void*)p2, *p2);
    puts("3. Шаг указателя равен размеру элемента");
    STEP(int);
    STEP(double);
    STEP(char);
    STEP(long double);
    STEP(unsigned short);
    STEP(_Bool);

    puts("4. Адреса a, &a[0], &a");
    printf("%p %p %p\n", (void*)a, (void*)&a[0], (void*)&a);
    p++;
    printf("%p %g\n", (void*)p, *p);
    p += 4;
    printf("%p %g\n", (void*)p, *p);
    p -= 2;
    printf("%p %g\n", (void*)p, *p);
    puts("Через один элемент");
    for (p = a; p < a+10; p += 2) printf("%g ", *p);
    puts("");
    puts("В обратном порядке");
    for (p = a+10; p > a; ) printf("%g ", *--p);
    puts("");

    puts("5. Порядок байтов и представление числа 12345");
    puts(*(unsigned char*)&one ? "little-endian" : "big-endian");
    printf("int: "); bytes(&x, sizeof x);
    printf("float: "); bytes(&y, sizeof y);
    printf("double: "); bytes(&z, sizeof z);

    puts("Размеры типов по разности адресов, байт");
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
