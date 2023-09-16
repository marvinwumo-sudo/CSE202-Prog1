/*
 *  CSE202: Big Integer Manipulation Program
 *  Full name:
 *  Full Lehigh Email Address:
*/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// big_integer structure
struct two_quadwords{
  unsigned long lsq;
  long msq;
};
// big_integer typedef
typedef struct two_quadwords big_integer;

// Union to store big integers as 16 characters or two quadwords
union value{
  big_integer binary;
  char hex[16];
};

// Prototypes of the methods to manipulate big integers

// reads a big integer from string input and stores it in the union v
// returns 0 if the hexadecimal number is invalid, 1 otherwise
int read_big_integer(union value *v, char *input);
char hexDigit(char c);
// writes the value of b to standard output as 32 hex characters
void write_big_integer(union value b);

// performs b1 & b2 and stores the result in b1_and_b2
void and_big_integers(big_integer b1, big_integer b2,
                      big_integer *b1_and_b2);

// performs b1 | b2 and stores the result in b1_or_b2
void or_big_integers(big_integer b1, big_integer b2,
                    big_integer *b1_or_b2);

// performs b1 ^ b2 and stores the result in b1_xor_b2
void xor_big_integers(big_integer b1, big_integer b2,
                      big_integer *b1_xor_b2);

// performs ~b and stores the result in b
void not_big_integer(big_integer *b);

// performs b << k and stores the result in b
void shift_big_integer_left(big_integer *b, unsigned k);

// performs b >> k and stores the result in b
void shift_big_integer_right(big_integer *b, unsigned k);

// performs b1+b2 and stores the result in sum
// returns 1 if overflow occurs, 0 otherwise
int add_big_integers(big_integer b1, big_integer b2, big_integer *sum);

// prints the message and value followed by the program usage message
void print_usage(const char *message, const char* value);

// main method
int main(int argc, char* argv[]){
    if(argc < 3 || argc > 4){
      printf("Too many or too few arguments\n");
      return 0;
    }
    /* write your code here */
    return 0;
}
