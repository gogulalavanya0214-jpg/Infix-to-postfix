#include <stdio.h>
#include <ctype.h>

char arr[100];
int pos = -1;

void insert(char symbol)
{
    pos++;
    arr[pos] = symbol;
}

char removeTop()
{
    char symbol = arr[pos];
    pos--;
    return symbol;
}

int checkEmpty()
{
    if(pos == -1)
        return 1;
    else
        return 0;
}

int getPriority(char symbol)
{
    if(symbol == '*' || symbol == '/')
        return 2;
    else if(symbol == '+' || symbol == '-')
        return 1;
    else
        return 0;
}

void convert(char expression[], char result[])
{
    int index, count = 0;
    char symbol;

    for(index = 0; expression[index] != '\0'; index++)
    {
        symbol = expression[index];

        if(isalnum((unsigned char)symbol))
        {
            result[count] = symbol;
            count++;
        }
        else if(symbol == '(')
        {
            insert(symbol);
        }
        else if(symbol == ')')
        {
            while(!checkEmpty() && arr[pos] != '(')
            {
                result[count] = removeTop();
                count++;
            }

            if(!checkEmpty())
                removeTop();
        }
        else
        {
            while(!checkEmpty() &&
                  arr[pos] != '(' &&
                  getPriority(arr[pos]) >= getPriority(symbol))
            {
                result[count] = removeTop();
                count++;
            }

            insert(symbol);
        }
    }

    while(!checkEmpty())
    {
        result[count] = removeTop();
        count++;
    }

    result[count] = '\0';
}

int main()
{
    char expression[100];
    char result[100];

    printf("Enter infix expression: ");
    scanf("%99s", expression);

    convert(expression, result);

    printf("Postfix expression: %s\n", result);

    return 0;
}
