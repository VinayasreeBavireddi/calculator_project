#include <stdio.h>
#include <string.h>
#include "calculator.h"
int main()
{
    char expr[1000];
    while(1)
    {
        printf("\nEnter Expression (q to quit): ");
        if(fgets(expr, sizeof(expr), stdin) == NULL)
            break;
        if(expr[strlen(expr) - 1] == '\n')
        {
            expr[strlen(expr) - 1] = '\0';
        }
        if(strcmp(expr, "q") == 0 ||
           strcmp(expr, "Q") == 0)
        {
            break;
        }

        if(!validateExpression(expr))
        {
            printf("Invalid Expression\n");
            continue;
        }
        printf("Result = %.2lf\n", evaluate(expr));
    }
    return 0;
}
