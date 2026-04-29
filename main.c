#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma warning(disable:4996)
#define MAX 100

typedef struct {
    int coef;   
    int exp;    
} Term;

typedef struct {
    Term terms[MAX];
    int size;
} Polynomial;

void inputPoly(Polynomial* p)
{
    char str[500];
    int i = 0;

    p->size = 0;

    scanf("%s", str);

    while (str[i] != '\0')
    {
        int coef = 0, exp = 0;

        
        while (str[i] >= '0' && str[i] <= '9')
        {
            coef = coef * 10 + (str[i] - '0');
            i++;
        }

        i += 2;

        while (str[i] >= '0' && str[i] <= '9')
        {
            exp = exp * 10 + (str[i] - '0');
            i++;
        }

        p->terms[p->size].coef = coef;
        p->terms[p->size].exp = exp;
        p->size++;

        if (str[i] == '+')
            i++;
    }
}

Polynomial multiply(Polynomial a, Polynomial b)
{
    Polynomial result;
    result.size = 0;

    int coefSum[MAX] = { 0 };

    for (int i = 0; i < a.size; i++)
    {
        for (int j = 0; j < b.size; j++)
        {
            int newCoef =
                a.terms[i].coef *
                b.terms[j].coef;

            int newExp =
                a.terms[i].exp +
                b.terms[j].exp;

            coefSum[newExp] += newCoef;
        }
    }

    for (int i = MAX - 1; i >= 0; i--)
    {
        if (coefSum[i] != 0)
        {
            result.terms[result.size].coef = coefSum[i];
            result.terms[result.size].exp = i;
            result.size++;
        }
    }

    return result;
}

void printPoly(Polynomial p)
{
    for (int i = 0; i < p.size; i++)
    {
        printf("%dX^%d",
            p.terms[i].coef,
            p.terms[i].exp);

        if (i < p.size - 1)
            printf("+");
    }

    printf("\n");
}

int main()
{
    Polynomial A, B, C;

    printf("첫 번째 다항식 입력:");
    inputPoly(&A);

    printf("\n두 번째 다항식 입력:");
    inputPoly(&B);

    C = multiply(A, B);

    printf("\n곱셈 결과:");
    printPoly(C);

    return 0;
}