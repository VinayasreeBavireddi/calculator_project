#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include "calculator.h"

#define MAX 1000

static double values[MAX];
static char ops[MAX];

static int vtop = -1;
static int otop = -1;

static int isOperator(char ch)
{
    return ch=='+' || ch=='-' ||
           ch=='*' || ch=='/' ||
           ch=='%';
}

static int precedence(char op)
{
    if(op=='+' || op=='-')
        return 1;

    if(op=='*' || op=='/' || op=='%')
        return 2;

    return 0;
}

static double applyOperation(double a,double b,char op)
{
    switch(op)
    {
        case '+': return a+b;
        case '-': return a-b;
        case '*': return a*b;

        case '/':
            if(b==0)
            {
                printf("Division by zero\n");
                exit(1);
            }
            return a/b;

        case '%':
            if(b==0)
            {
                printf("Modulo by zero\n");
                exit(1);
            }
            return fmod(a,b);
    }

    return 0;
}

static void performOperation()
{
    double b = values[vtop--];
    double a = values[vtop--];

    char op = ops[otop--];

    values[++vtop] = applyOperation(a,b,op);
}

int validateExpression(char *expr)
{
    int bracketCount = 0;
    int len = strlen(expr);

    while(len>0 &&
         (expr[len-1]=='\n' || expr[len-1]==' '))
    {
        len--;
    }

    if(len==0)
        return 0;

    for(int i=0;i<len;i++)
    {
        if(expr[i]=='(')
            bracketCount++;

        else if(expr[i]==')')
        {
            bracketCount--;

            if(bracketCount<0)
                return 0;
        }

        if(isOperator(expr[i]))
        {
            int j=i+1;

            while(expr[j]==' ')
                j++;

            if(isOperator(expr[j]))
                return 0;
        }
    }

    if(bracketCount!=0)
        return 0;

    return 1;
}

double evaluate(char *expr)
{
    vtop = -1;
    otop = -1;

    int i=0;

    while(expr[i]!='\0')
    {
        if(isspace(expr[i]))
        {
            i++;
            continue;
        }

        if(expr[i]=='(')
        {
            ops[++otop]='(';
            i++;
        }
        else if(isdigit(expr[i]) || expr[i]=='.')
        {
            char num[50];
            int j=0;

            while(isdigit(expr[i]) || expr[i]=='.')
            {
                num[j++] = expr[i++];
            }

            num[j]='\0';

            values[++vtop]=atof(num);
        }
        else if(expr[i]==')')
        {
            while(otop>=0 && ops[otop]!='(')
            {
                performOperation();
            }

            otop--;
            i++;
        }
        else if(isOperator(expr[i]))
        {
            while(otop>=0 &&
                  ops[otop]!='(' &&
                  precedence(ops[otop]) >= precedence(expr[i]))
            {
                performOperation();
            }

            ops[++otop]=expr[i];
            i++;
        }
    }

    while(otop>=0)
    {
        performOperation();
    }

    return values[vtop];
}
