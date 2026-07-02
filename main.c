#include<stdio.h>
#include<math.h>
#include<string.h>

#define max(a, b) ((a) > (b) ? (a) : (b))
#define DEBUG 0
#define LEN 500

int n;
char n1[LEN+1], n2[LEN+1];
char operator;

//print string aligned to the right with qt_chars characters in total, filling with spaces on the left if necessary
void print_string(char* str, int qtd_chars)
{
    char expression[2*LEN+1];
    sprintf(expression, "%%%ds", qtd_chars);
    printf(expression, str);
}

void print_slashes(char* str1, char* str2, int col_length)
{
    char slashes[2*LEN+1] = "";
    for (int i=0; i<max(strlen(str1), strlen(str2)); i++) {
        strcat(slashes, "-");
    }
    print_string(slashes, col_length);
}

//sum and subtract are trivial even though they are time consuming to implement. we need to take care evaluating from the right to the left and with the alignment.
void sum(char* n1, char* n2)
{
    #if DEBUG
    printf("n1 = %s, n2 = %s\n", n1, n2);
    #endif

    //we evaluate from right to left
    char reversed_res[2*LEN+1] = "";
    int carry = 0;

    int len_1 = strlen(n1);
    int len_2 = strlen(n2);

    int i, j;

    for (i=0; i< max(len_1, len_2); i++) {
        //the digits being added as integer
        int number_1, number_2;

        if (i < len_1) {
            number_1 = n1[len_1 - 1 - i] - '0';
        } else {
            number_1 = 0;
        }

        if (i < len_2) {
            number_2 = n2[len_2 - 1 - i] - '0';
        } else {
            number_2 = 0;
        }

        int sum = number_1 + number_2 + carry;
        carry = sum / 10;

        int digit = sum % 10;
        reversed_res[i] = '0' + digit;
    }

    if (carry > 0) {
        reversed_res[i] = '0' + carry;
    }

    //get the result in the correct order
    char res[2*LEN+1] = "";
    for (i = strlen(reversed_res) - 1, j=0; i >= 0; i--, j++) {
        res[j] = reversed_res[i];
    }
    res[j] = '\0';

    #if DEBUG
    printf("reversed_res = %s\n", reversed_res);
    printf("res = %s\n", res);
    #endif

    //format output data. at first we get the maximum number of characters in the output, which is the maximum between the length of n1, n2 and res. we add one to n2 because of the operator that will be printed before it
    int qty_chars = max(strlen(n1), strlen(n2)+1);
    qty_chars = max(qty_chars, strlen(res));

    print_string(n1, qty_chars);
    printf("\n");
    
    char str2[LEN+2] = "";
    str2[0] = operator;
    str2[1] = '\0';
    strcat(str2, n2);
    print_string(str2, qty_chars);
    printf("\n");

    for (i=0; i<qty_chars; i++) {
        printf("-");
    }
    printf("\n");
    print_string(res, qty_chars);
    printf("\n");
}

void subtract(char* n1, char* n2)
{
    #if DEBUG
    printf("n1 = %s, n2 = %s\n", n1, n2);
    #endif

    char reversed_res[2*LEN+1] = "";
    int carry = 0;

    int len_1 = strlen(n1);
    int len_2 = strlen(n2);

    int i, j;

    for (i=0; i< max(len_1, len_2); i++) {
        int number_1, number_2;
        number_1 = n1[len_1 - 1 - i] - '0';

        if (i < len_2) {
            number_2 = n2[len_2 - 1 - i] - '0';
        } else {
            number_2 = 0;
        }

        int diff = number_1 - carry - number_2;
        if (diff < 0) {
            diff += 10;
            carry = 1;
        } else {
            carry = 0;
        }

        reversed_res[i] = '0' + diff;
    }


    int qty_leading_zeros = 0;
    for (i = strlen(reversed_res) - 1; i >= 0; i--) {
        if (reversed_res[i] == '0') {
            qty_leading_zeros++;
        } else {
            break;
        }
    }

    char res[2*LEN+1] = "";
    for (i = strlen(reversed_res) - 1, j=0; i >= 0; i--, j++) {
        res[j-qty_leading_zeros] = reversed_res[i];
    }
    res[j] = '\0';

    #if DEBUG
    printf("reversed_res = %s\n", reversed_res);
    printf("res = %s\n", res);
    #endif


    int qty_chars = max(strlen(n1), strlen(n2)+1);
    qty_chars = max(qty_chars, strlen(res));

    print_string(n1, qty_chars);
    printf("\n");
    
    char str2[LEN+2] = "";
    str2[0] = operator;
    str2[1] = '\0';
    strcat(str2, n2);
    print_string(str2, qty_chars);
    printf("\n");

    char slaches[2*LEN+1] = "";
    for (i=0; i<max(strlen(res), strlen(str2)); i++) {
        strcat(slaches, "-");
    }
    print_string(slaches, qty_chars);
    printf("\n");
    print_string(res, qty_chars);
    printf("\n");
}

void multiply(char* n1, char* n2)
{
    char buffer[LEN+4][2*LEN+1];

    strcpy(buffer[0], n1);

    buffer[1][0] = operator;
    buffer[1][1] = '\0';
    strcat(buffer[1], n2);

    int qty_rows = 2;
    int i = strlen(n2)-1, j;
    do {
        int carry = 0;
        int n2_digit = n2[i] - '0';

        j = strlen(n1)-1;

        //as we multiply from right to left, rows are calculated reversed
        char reversed_row[2*LEN+1] = "";

        do {
            int n1_digit = n1[j] - '0';
            int product = n1_digit * n2_digit + carry;

            carry = product / 10;
            int digit = product % 10;

            int len = strlen(reversed_row);
            reversed_row[len] = '0' + digit;
            reversed_row[len + 1] = '\0';
            
            j--;
        } while (j >= 0);
        
        if (carry > 0) {
            int len = strlen(reversed_row);
            reversed_row[len] = '0' + carry;
            reversed_row[len + 1] = '\0';
        }

        //get the row in the correct order without the leading zeros but with at least one zero if the row is all zeros
        char row[2*LEN+1] = "";
        int qty_leading_zeros = 0;
        for (j = strlen(reversed_row) - 1; j >= 0; j--) {
            if (reversed_row[j] == '0') {
                qty_leading_zeros++;
            } else {
                break;
            }
        }
        for (j = strlen(reversed_row) - 1; j >= 0; j--) {
            row[strlen(reversed_row) - 1 - j - qty_leading_zeros] = reversed_row[j];
        }

        if (qty_leading_zeros == strlen(reversed_row)) {
            row[0] = '0';
            row[1] = '\0';
        } else {
            row[strlen(reversed_row) - qty_leading_zeros] = '\0';
        }

        //append row to output buffer
        strcpy(buffer[2 + (strlen(n2) - 1 - i)], row);
        i--;
        qty_rows++;
    } while (i >= 0);

    int rows_length[LEN];
    int max_row_length = 0;
    for (i=2; i<qty_rows; i++) {
        rows_length[i] = strlen(buffer[i]);
        max_row_length = max(max_row_length, rows_length[i] + (i-2));
    }

    #if DEBUG
    printf("max_row_length = %d, qty_rows = %d\n", max_row_length, qty_rows);
    #endif

    //now we add the partial products to get the final result

    char reversed_last_row[2*LEN+1] = "";
    int carry = 0;

    //column index. for last rows, we have to translate the columns "to the left" as we do in a regular multiplication in the paper
    for (i=0; i<max_row_length; i++) {
        int sum = carry;
        carry = 0;

        //row index
        for (j=2; j<qty_rows; j++) {
            int index_in_row = strlen(buffer[j]) - 1 - (2-j) - i;
            #if DEBUG
            printf("row %d, column %d, len=%d, index_in_row = %d\n", j, i, strlen(buffer[j]), index_in_row);
            #endif

            if (index_in_row < 0) {
                continue;
            }

            if (index_in_row >= rows_length[j]) {
                continue;
            }

            int digit_to_add = buffer[j][index_in_row] - '0';
            sum += digit_to_add;

            
            #if DEBUG
            printf("adding %d from row %d, column %d\n", digit_to_add, j, index_in_row);
            #endif
        }

        carry = sum / 10;
        int digit = sum % 10;

        //add the digit to last row
        int len = strlen(reversed_last_row);
        reversed_last_row[len] = '0' + digit;
        reversed_last_row[len + 1] = '\0';

        #if DEBUG
        printf("after column %d, sum = %d, carry = %d, digit = %d, reversed_last_row = %s\n", i, sum, carry, digit, reversed_last_row);
        #endif
    }


    //revisar caso de surgir um ultimo dígito após todas as somas
    if (carry > 0) {
        int len = strlen(reversed_last_row);
        reversed_last_row[len] = '0' + carry;
        reversed_last_row[len + 1] = '\0';
    }

    //get the last row in the correct order
    char last_row[2*LEN+1] = "";
    for (i = strlen(reversed_last_row) - 1; i >= 0; i--) {
        last_row[strlen(reversed_last_row) - 1 - i] = reversed_last_row[i];
    }
    
    //append last row to the buffer
    strcpy(buffer[qty_rows], last_row);


    //print the buffer
    int max_chars = 0;
    for (i=0; i<=qty_rows; i++) {
        max_chars = max(max_chars, strlen(buffer[i]));
    }

    print_string(buffer[0], max_chars);
    printf("\n");
    print_string(buffer[1], max_chars);
    printf("\n");
    print_slashes(buffer[1], buffer[2], max_chars);
    printf("\n");
    print_string(buffer[2], max_chars);
    printf("\n");

    if (qty_rows > 3) {
        for (i=3; i<qty_rows; i++) {
            print_string(buffer[i], max_chars-(i-2));
            printf("\n");
        }
        print_slashes(buffer[qty_rows], buffer[qty_rows-1], max_chars);
        printf("\n");
        print_string(buffer[qty_rows], max_chars);
        printf("\n");
    }
}

int main(void)
{
    scanf("%d\n", &n);

    #if DEBUG
    printf("n = %d\n", n);
    #endif

    int i;
    for (i = 0; i < n; i++) {
        #if DEBUG
        printf("i = %d\n", i);
        #endif

        scanf("%[0-9]%c%[0-9]\n", n1, &operator, n2);

        #if DEBUG
        printf("n1 = %s, operator = %c, n2 = %s\n", n1, operator, n2);
        #endif
        switch (operator) {
            case '+':
                sum(n1, n2);
                break;
            case '-':
                subtract(n1, n2);
                break;
            default:
                multiply(n1, n2);
                break;
        }

        if (i < n-1) {
            printf("\n");
        }
    }

    return 0;
}