#include <cs50.h>
#include <stdio.h>

void ask_user(void);
void math_check(void);
void brand_check(void);

long number = 0;
long numberb4check = 0;
int digit_times_two = 0;
int total_sum = 0;

int main(void)
{
    ask_user();
}

void math_check(void)
{
    do
    {
        // adds to the sum the last digit
        total_sum += number % 10;
        // removes the last digit
        number = number / 10;
        // multiplies by 2 the second to last digit
        digit_times_two = number % 10 * 2;
        // checks if the second to last digit times 2 is one or two digits
        if (digit_times_two > 9)
        {
            // takes the last digit and adds it, then removes it to add the first digit
            total_sum += digit_times_two % 10;
            digit_times_two = digit_times_two / 10;
            total_sum += digit_times_two;
        }
        else
        {
            total_sum += digit_times_two;
        }
        // removes the second to last digit
        number = number / 10;
    }
    while (number > 0);

    if (total_sum % 10 == 0)
    {
        brand_check();
    }
    else
    {
        printf("The number is INVALID\n");
    }
}

void brand_check(void)
{
    // count digits
    long n = numberb4check;
    int digits = 0;
    while (n > 0)
    {
        digits++;
        n /= 10;
    }
    long first_two = numberb4check;
    // check firt two digits
    while (first_two >= 100)
    {
        first_two /= 10;
    }
    // check for brand
    if (digits == 15 && (first_two == 34 || first_two == 37))
    {
        printf("The card is VALID and the brand is AMEX\n");
    }
    else if (digits == 16 && (first_two >= 51 && first_two <= 55))
    {
        printf("The card is VALID and the brand is MASTERCARD\n");
    }
    else if ((digits == 13 || digits == 16) && (first_two >= 40 && first_two <= 49))
    {
        printf("The card is VALID and the brand is VISA\n");
    }
    else
    {
        printf("The number is INVALID\n");
    }
}

void ask_user(void)
{
    numberb4check = get_long("Input a credit card number: ");
    if (numberb4check <= 0)
    {
        printf("The number is INVALID\n");
    }
    else
    {
        number = numberb4check;
        math_check();
    }
}
