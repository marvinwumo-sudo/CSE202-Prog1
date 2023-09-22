/*
 *  CSE202: Big Integer Manipulation Program
 *  Full name:Mo Wu
 *  Full Lehigh Email Address: mow225@lehigh.edu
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
char hexDigit(char c){
   if (c >= '0' && c <= '9') {
        return c - '0'; // Convert '0' to '9' to integer 0 to 9
    } else if (c >= 'a' && c <= 'f') {
        return c - 'a' + 10; // Convert 'a' to 'f' to integer 10 to 15
    } else if (c >= 'A' && c <= 'F') {
        return c - 'A' + 10; // Convert 'A' to 'F' to integer 10 to 15
    } else {
        return -1; // Invalid hex digit, return -1 to indicate an error
    }
}
// reads a big integer from string input and stores it in the union v
// returns 0 if the hexadecimal number is invalid, 1 otherwise
int read_big_integer(union value *v, char *input){
    if (strlen(input) != 32) {
        return 0; // Invalid length
    }
    for (int i = 0; i < 16; i++) {
        char c1 = input[i * 2];
        char c2 = input[i * 2 + 1];
        if (hexDigit(c1) == -1 || hexDigit(c2) == -1) {
            return 0; // Invalid hex digit
        }
        
        // On Little Endian systems, store the bytes in reverse order
        v->hex[15-i] = (hexDigit(c1) << 4) | hexDigit(c2);
    }   
    return 1; 
}

// writes the value of b to standard output as 32 hex characters
void write_big_integer(union value b){
   for (int i = 0; i < 16; i++) {
        printf("%02x", (unsigned char)b.hex[15-i]);
        if((i%2)!=0){
            printf(" ");
        }
        
    }
    //printf("\n");
}

// performs b1 & b2 and stores the result in b1_and_b2
void and_big_integers(big_integer b1, big_integer b2,
                      big_integer *b1_and_b2){
                        b1_and_b2->lsq = b1.lsq & b2.lsq;
                        b1_and_b2->msq = b1.msq & b2.msq;
                      }

// performs b1 | b2 and stores the result in b1_or_b2
void or_big_integers(big_integer b1, big_integer b2,
                    big_integer *b1_or_b2){
                        b1_or_b2->lsq = b1.lsq | b2.lsq;
                        b1_or_b2->msq = b1.msq | b2.msq;
                      }

// performs b1 ^ b2 and stores the result in b1_xor_b2
void xor_big_integers(big_integer b1, big_integer b2,
                      big_integer *b1_xor_b2)
                      {
                        b1_xor_b2->lsq = b1.lsq ^ b2.lsq;
                        b1_xor_b2->msq = b1.msq ^ b2.msq;
                      }

// performs ~b and stores the result in b
void not_big_integer(big_integer *b)
                      {
                        b->lsq = ~(b->lsq);
                        b->msq = ~(b->msq);
                      }


// performs b << k and stores the result in b
void shift_big_integer_left(big_integer *b, unsigned k){
    if(k<=64){
        unsigned long carry_out = (b->lsq >> (64 - k)); //store the carry out for lsq
        b->msq <<= k;
        b->msq |= carry_out; //concat the carry out to msq
        b->lsq <<= k;
    }else{
        b->msq = b->lsq << (k-64);
        b->lsq =0; //clear lsq
    }
}

// performs b >> k and stores the result in b
void shift_big_integer_right(big_integer *b, unsigned k){
    if(k<=64){
        unsigned long carry_out = (b->msq << (64 - k)); //store the carry out for msq
        b->lsq >>= k;
        b->lsq = carry_out | b->lsq; // concat the carry out to the front of lsq
        b->msq >>= k;

    }else{
        long sign_bit = (b->msq >>63);
        b->lsq = b->msq >> (k-64);
        b->msq = sign_bit; //set msq to sign bit


    }
}

// performs b1+b2 and stores the result in sum
// returns 1 if overflow occurs, 0 otherwise
int add_big_integers(big_integer b1, big_integer b2, big_integer *sum){
    sum->lsq = b1.lsq + b2.lsq;
    sum->msq = b1.msq + b2.msq;

    if (b1.lsq > b1.lsq + b2.lsq) {
        // Overflow in the least significant quadword
        sum->msq += 1;
    }
    if ((b1.msq > b1.msq + b2.msq) ||
        ((b1.msq < 0) && (b2.msq < 0) && (sum->msq >= 0)) ||
        ((b1.msq > 0) && (b2.msq > 0) && (sum->msq <= 0))) {
        // Overflow occurred in the most significant quadword
        return 1; 
    }
    return 0;
}

// prints the message and value followed by the program usage message
void print_usage(const char *message, const char* value){
  if (value != NULL) {
        printf("%s %s\n", message, value);
    } else {
        printf("%s\n", message);
    }
    

}
char* add_space(const char *input) {
    int len = strlen(input);
    int new_len = len + len / 4; // Calculate new length with spaces

    
    char *result = (char *)malloc(new_len + 2); // +1 for the null terminator

    int j = 0;
    for (int i = 0; i < len; i++) {
        // Add a space every four characters
        if (i > 0 && i % 4 == 0) {
            result[j++] = ' ';
        }
        result[j++] = input[i];
    }
    result[j] = ' '; 
    result[j+1] = '\0'; // Add null terminator

    return result;
}

// main method
int main(int argc, char* argv[]){
    if(argc < 3 || argc > 4){
      printf("Too many or too few arguments\n");
      return 0;
    }
    // Parse operation and operands
    char* operation = argv[1];
    char* operand1_hex = argv[2];
    char* operand2_hex = (argc == 4) ? argv[3] : NULL;

    union value operand1;
    union value operand2;
    union value result;

   

    // Perform the specified operation
    if (strcmp(operation, "not") == 0) {
        if (!read_big_integer(&operand1, operand1_hex)) {
        print_usage("Invalid hex value:", operand1_hex); // error message
        return 1;
        }
        not_big_integer(&operand1.binary);
        printf("~ %s = ", add_space(operand1_hex));
        write_big_integer(operand1);
        printf("\n");
    } else if (strcmp(operation, "and") == 0) {
        if (operand2_hex == NULL) {
            print_usage("Missing operand2 for 'and' operation", NULL); // error message
            return 1;
        }
        if (!read_big_integer(&operand1, operand1_hex)) {
        print_usage("Invalid hex value:", operand1_hex);// error message
        return 1;
        }
        if (!read_big_integer(&operand2, operand2_hex)) {
            print_usage("Invalid hex value:", operand2_hex);// error message
            return 1;
        }
        and_big_integers(operand1.binary, operand2.binary, &result.binary);
        printf("%s &\n",add_space(operand1_hex));
        printf("%s =\n",add_space(operand2_hex));
        write_big_integer(result);
        printf("\n");
    } else if (strcmp(operation, "or") == 0) {
        if (operand2_hex == NULL) {
            print_usage("Missing operand2 for 'or' operation", NULL);// error message
            return 1;
        }
        if (!read_big_integer(&operand1, operand1_hex)) {
        print_usage("Invalid hex value:", operand1_hex);// error message
        return 1;
        }
        if (!read_big_integer(&operand2, operand2_hex)) {
            print_usage("Invalid hex value:", operand2_hex);// error message
            return 1;
        }
        or_big_integers(operand1.binary, operand2.binary, &result.binary);
        printf("%s |\n",add_space(operand1_hex));
        printf("%s =\n",add_space(operand2_hex));
        write_big_integer(result);
        printf("\n");
    } else if (strcmp(operation, "xor") == 0) {
        if (operand2_hex == NULL) {
            print_usage("Missing operand2 for 'xor' operation", NULL);// error message
            return 1;
        }
        if (!read_big_integer(&operand1, operand1_hex)) {
        print_usage("Invalid hex value:", operand1_hex);// error message
        return 1;
        }
        if (!read_big_integer(&operand2, operand2_hex)) {
            print_usage("Invalid hex value:", operand2_hex);// error message
            return 1;
        }
        xor_big_integers(operand1.binary, operand2.binary, &result.binary);
        printf("%s ^\n",add_space(operand1_hex));
        printf("%s =\n",add_space(operand2_hex));
        write_big_integer(result);
        printf("\n");
    } else if (strcmp(operation, "sl") == 0) {
        if (operand2_hex == NULL) {
            print_usage("Missing shift count for 'sl' operation", NULL);// error message
            return 1;
        }
        
        unsigned shift_count = atoi(operand1_hex);
        if (!read_big_integer(&operand2, operand2_hex)) {
            print_usage("Invalid hex value:", operand2_hex);// error message
            return 1;
        }
        shift_big_integer_left(&operand2.binary, shift_count);
        printf("%s << %u = ", add_space(operand2_hex), shift_count);
        write_big_integer(operand2);
        printf("\n");
    } else if (strcmp(operation, "sr") == 0) {
        if (operand2_hex == NULL) {
            print_usage("Missing shift count for 'sr' operation", NULL);// error message
            return 1;
        }
        unsigned shift_count = atoi(operand1_hex);
        if (!read_big_integer(&operand2, operand2_hex)) {
            print_usage("Invalid hex value:", operand2_hex);// error message
            return 1;
        }
        shift_big_integer_right(&operand2.binary, shift_count);
        printf("%s >> %u = ", add_space(operand2_hex), shift_count);
        write_big_integer(operand2);
        printf("\n");
    } else if (strcmp(operation, "add") == 0) {
        if (operand2_hex == NULL) {
            print_usage("Missing operand2 for 'add' operation", NULL);// error message
            return 1;
        }
        if (!read_big_integer(&operand1, operand1_hex)) {
        print_usage("Invalid hex value:", operand1_hex);// error message
        return 1;
        }
        if (!read_big_integer(&operand2, operand2_hex)) {
            print_usage("Invalid hex value:", operand2_hex);// error message
            return 1;
        }
        
        int carry = add_big_integers(operand1.binary, operand2.binary, &result.binary);
        printf("%s +\n",add_space(operand1_hex));
        printf("%s =\n",add_space(operand2_hex));
        write_big_integer(result);
        if (carry) { // check overflow
            printf(" - Overflow\n ");
        } else {
            printf("\n");
        }
        
    } else {
        print_usage("Invalid operation:", operation);
        return 1;
    }
    
    return 0;
}
