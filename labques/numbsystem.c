#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Function prototypes
void displayMenu();
int decimalToBinary(int decimal, char *binary);
int decimalToOctal(int decimal, char *octal);
int decimalToHex(int decimal, char *hex);
int binaryToDecimal(char *binary);
int octalToDecimal(char *octal);
int hexToDecimal(char *hex);
void decimalToBCD8421(int decimal, char *bcd);
void decimalToBCD2421(int decimal, char *bcd);
void decimalToExcess3(int decimal, char *excess3);
int bcd8421ToDecimal(char *bcd);
int bcd2421ToDecimal(char *bcd);
int excess3ToDecimal(char *excess3);
void binaryToGray(char *binary, char *gray);
void grayToBinary(char *gray, char *binary);
int convertFromAnyBase(char *number, int fromBase);
void convertToAnyBase(int decimal, int toBase, char *result);
void findRsComplement(char *number, int r, int digits, char *result);
void findR1sComplement(char *number, int r, int digits, char *result);
int isValidNumber(char *number, int base);
int charToDigit(char c);
char digitToChar(int digit);

int main() {
    int choice;
    char input[100], result[100], temp[100];
    int decimal, fromBase, toBase, r, digits;
    
    printf("=== COMPREHENSIVE NUMBER SYSTEM CONVERTER ===\n");
    printf("This program handles all number system conversions and complements\n\n");
    
    while(1) {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1: // Decimal to Binary
                printf("Enter decimal number: ");
                scanf("%d", &decimal);
                decimalToBinary(decimal, result);
                printf("Binary: %s\n", result);
                break;
                
            case 2: // Decimal to Octal
                printf("Enter decimal number: ");
                scanf("%d", &decimal);
                decimalToOctal(decimal, result);
                printf("Octal: %s\n", result);
                break;
                
            case 3: // Decimal to Hexadecimal
                printf("Enter decimal number: ");
                scanf("%d", &decimal);
                decimalToHex(decimal, result);
                printf("Hexadecimal: %s\n", result);
                break;
                
            case 4: // Binary to Decimal
                printf("Enter binary number: ");
                scanf("%s", input);
                if(isValidNumber(input, 2)) {
                    decimal = binaryToDecimal(input);
                    printf("Decimal: %d\n", decimal);
                } else {
                    printf("Invalid binary number!\n");
                }
                break;
                
            case 5: // Octal to Decimal
                printf("Enter octal number: ");
                scanf("%s", input);
                if(isValidNumber(input, 8)) {
                    decimal = octalToDecimal(input);
                    printf("Decimal: %d\n", decimal);
                } else {
                    printf("Invalid octal number!\n");
                }
                break;
                
            case 6: // Hexadecimal to Decimal
                printf("Enter hexadecimal number: ");
                scanf("%s", input);
                if(isValidNumber(input, 16)) {
                    decimal = hexToDecimal(input);
                    printf("Decimal: %d\n", decimal);
                } else {
                    printf("Invalid hexadecimal number!\n");
                }
                break;
                
            case 7: // Decimal to BCD 8421
                printf("Enter decimal number: ");
                scanf("%d", &decimal);
                decimalToBCD8421(decimal, result);
                printf("BCD 8421: %s\n", result);
                break;
                
            case 8: // Decimal to BCD 2421
                printf("Enter decimal number: ");
                scanf("%d", &decimal);
                decimalToBCD2421(decimal, result);
                printf("BCD 2421: %s\n", result);
                break;
                
            case 9: // Decimal to Excess-3
                printf("Enter decimal number: ");
                scanf("%d", &decimal);
                decimalToExcess3(decimal, result);
                printf("Excess-3: %s\n", result);
                break;
                
            case 10: // BCD 8421 to Decimal
                printf("Enter BCD 8421 code: ");
                scanf("%s", input);
                decimal = bcd8421ToDecimal(input);
                if(decimal != -1) {
                    printf("Decimal: %d\n", decimal);
                } else {
                    printf("Invalid BCD 8421 code!\n");
                }
                break;
                
            case 11: // BCD 2421 to Decimal
                printf("Enter BCD 2421 code: ");
                scanf("%s", input);
                decimal = bcd2421ToDecimal(input);
                if(decimal != -1) {
                    printf("Decimal: %d\n", decimal);
                } else {
                    printf("Invalid BCD 2421 code!\n");
                }
                break;
                
            case 12: // Excess-3 to Decimal
                printf("Enter Excess-3 code: ");
                scanf("%s", input);
                decimal = excess3ToDecimal(input);
                if(decimal != -1) {
                    printf("Decimal: %d\n", decimal);
                } else {
                    printf("Invalid Excess-3 code!\n");
                }
                break;
                
            case 13: // Binary to Gray
                printf("Enter binary number: ");
                scanf("%s", input);
                if(isValidNumber(input, 2)) {
                    binaryToGray(input, result);
                    printf("Gray code: %s\n", result);
                } else {
                    printf("Invalid binary number!\n");
                }
                break;
                
            case 14: // Gray to Binary
                printf("Enter Gray code: ");
                scanf("%s", input);
                if(isValidNumber(input, 2)) {
                    grayToBinary(input, result);
                    printf("Binary: %s\n", result);
                } else {
                    printf("Invalid Gray code!\n");
                }
                break;
                
            case 15: // Any base to any base conversion
                printf("Enter number: ");
                scanf("%s", input);
                printf("Enter source base (2-36): ");
                scanf("%d", &fromBase);
                printf("Enter target base (2-36): ");
                scanf("%d", &toBase);
                
                if(fromBase < 2 || fromBase > 36 || toBase < 2 || toBase > 36) {
                    printf("Base must be between 2 and 36!\n");
                    break;
                }
                
                if(isValidNumber(input, fromBase)) {
                    decimal = convertFromAnyBase(input, fromBase);
                    convertToAnyBase(decimal, toBase, result);
                    printf("Result: %s\n", result);
                } else {
                    printf("Invalid number for base %d!\n", fromBase);
                }
                break;
                
            case 16: // r's complement
                printf("Enter number: ");
                scanf("%s", input);
                printf("Enter base (r): ");
                scanf("%d", &r);
                printf("Enter number of digits: ");
                scanf("%d", &digits);
                
                if(r < 2 || r > 36) {
                    printf("Base must be between 2 and 36!\n");
                    break;
                }
                
                if(isValidNumber(input, r)) {
                    findRsComplement(input, r, digits, result);
                    printf("r's complement: %s\n", result);
                } else {
                    printf("Invalid number for base %d!\n", r);
                }
                break;
                
            case 17: // (r-1)'s complement
                printf("Enter number: ");
                scanf("%s", input);
                printf("Enter base (r): ");
                scanf("%d", &r);
                printf("Enter number of digits: ");
                scanf("%d", &digits);
                
                if(r < 2 || r > 36) {
                    printf("Base must be between 2 and 36!\n");
                    break;
                }
                
                if(isValidNumber(input, r)) {
                    findR1sComplement(input, r, digits, result);
                    printf("(r-1)'s complement: %s\n", result);
                } else {
                    printf("Invalid number for base %d!\n", r);
                }
                break;
                
            case 0:
                printf("Thank you for using the Number System Converter!\n");
                exit(0);
                
            default:
                printf("Invalid choice! Please try again.\n");
        }
        
        printf("\nPress Enter to continue...");
        getchar(); getchar();
        printf("\n");
    }
    
    return 0;
}

void displayMenu() {
    printf("=============== MENU ===============\n");
    printf("Basic Conversions:\n");
    printf("1.  Decimal to Binary\n");
    printf("2.  Decimal to Octal\n");
    printf("3.  Decimal to Hexadecimal\n");
    printf("4.  Binary to Decimal\n");
    printf("5.  Octal to Decimal\n");
    printf("6.  Hexadecimal to Decimal\n");
    printf("\nBCD and Excess-3:\n");
    printf("7.  Decimal to BCD 8421\n");
    printf("8.  Decimal to BCD 2421\n");
    printf("9.  Decimal to Excess-3\n");
    printf("10. BCD 8421 to Decimal\n");
    printf("11. BCD 2421 to Decimal\n");
    printf("12. Excess-3 to Decimal\n");
    printf("\nGray Code:\n");
    printf("13. Binary to Gray Code\n");
    printf("14. Gray Code to Binary\n");
    printf("\nAdvanced:\n");
    printf("15. Any Base to Any Base\n");
    printf("16. r's Complement\n");
    printf("17. (r-1)'s Complement\n");
    printf("\n0.  Exit\n");
    printf("===================================\n");
}

int decimalToBinary(int decimal, char *binary) {
    if(decimal == 0) {
        strcpy(binary, "0");
        return 1;
    }
    
    int i = 0;
    int temp = decimal;
    while(temp > 0) {
        binary[i++] = (temp % 2) + '0';
        temp /= 2;
    }
    binary[i] = '\0';
    
    // Reverse the string
    int len = strlen(binary);
    for(int j = 0; j < len/2; j++) {
        char temp = binary[j];
        binary[j] = binary[len-1-j];
        binary[len-1-j] = temp;
    }
    
    return len;
}

int decimalToOctal(int decimal, char *octal) {
    if(decimal == 0) {
        strcpy(octal, "0");
        return 1;
    }
    
    int i = 0;
    int temp = decimal;
    while(temp > 0) {
        octal[i++] = (temp % 8) + '0';
        temp /= 8;
    }
    octal[i] = '\0';
    
    // Reverse the string
    int len = strlen(octal);
    for(int j = 0; j < len/2; j++) {
        char temp = octal[j];
        octal[j] = octal[len-1-j];
        octal[len-1-j] = temp;
    }
    
    return len;
}

int decimalToHex(int decimal, char *hex) {
    if(decimal == 0) {
        strcpy(hex, "0");
        return 1;
    }
    
    char hexChars[] = "0123456789ABCDEF";
    int i = 0;
    int temp = decimal;
    while(temp > 0) {
        hex[i++] = hexChars[temp % 16];
        temp /= 16;
    }
    hex[i] = '\0';
    
    // Reverse the string
    int len = strlen(hex);
    for(int j = 0; j < len/2; j++) {
        char temp = hex[j];
        hex[j] = hex[len-1-j];
        hex[len-1-j] = temp;
    }
    
    return len;
}

int binaryToDecimal(char *binary) {
    int decimal = 0;
    int len = strlen(binary);
    for(int i = 0; i < len; i++) {
        if(binary[i] == '1') {
            decimal += pow(2, len-1-i);
        }
    }
    return decimal;
}

int octalToDecimal(char *octal) {
    int decimal = 0;
    int len = strlen(octal);
    for(int i = 0; i < len; i++) {
        decimal += (octal[i] - '0') * pow(8, len-1-i);
    }
    return decimal;
}

int hexToDecimal(char *hex) {
    int decimal = 0;
    int len = strlen(hex);
    for(int i = 0; i < len; i++) {
        int digit;
        if(hex[i] >= '0' && hex[i] <= '9') {
            digit = hex[i] - '0';
        } else if(hex[i] >= 'A' && hex[i] <= 'F') {
            digit = hex[i] - 'A' + 10;
        } else if(hex[i] >= 'a' && hex[i] <= 'f') {
            digit = hex[i] - 'a' + 10;
        }
        decimal += digit * pow(16, len-1-i);
    }
    return decimal;
}

void decimalToBCD8421(int decimal, char *bcd) {
    char temp[100] = "";
    char digitBinary[5];
    
    if(decimal == 0) {
        strcpy(bcd, "0000");
        return;
    }
    
    while(decimal > 0) {
        int digit = decimal % 10;
        decimalToBinary(digit, digitBinary);
        
        // Pad to 4 bits
        char paddedBinary[5] = "0000";
        int len = strlen(digitBinary);
        for(int i = 0; i < len; i++) {
            paddedBinary[4-len+i] = digitBinary[i];
        }
        
        strcat(paddedBinary, temp);
        strcpy(temp, paddedBinary);
        decimal /= 10;
    }
    strcpy(bcd, temp);
}

void decimalToBCD2421(int decimal, char *bcd) {
    char bcd2421Table[10][5] = {
        "0000", "0001", "0010", "0011", "0100",
        "1011", "1100", "1101", "1110", "1111"
    };
    
    char temp[100] = "";
    
    if(decimal == 0) {
        strcpy(bcd, "0000");
        return;
    }
    
    while(decimal > 0) {
        int digit = decimal % 10;
        strcat(bcd2421Table[digit], temp);
        strcpy(temp, bcd2421Table[digit]);
        decimal /= 10;
    }
    strcpy(bcd, temp);
}

void decimalToExcess3(int decimal, char *excess3) {
    char temp[100] = "";
    char digitBinary[5];
    
    if(decimal == 0) {
        strcpy(excess3, "0011");
        return;
    }
    
    while(decimal > 0) {
        int digit = decimal % 10;
        int excess3Digit = digit + 3;
        decimalToBinary(excess3Digit, digitBinary);
        
        // Pad to 4 bits
        char paddedBinary[5] = "0000";
        int len = strlen(digitBinary);
        for(int i = 0; i < len; i++) {
            paddedBinary[4-len+i] = digitBinary[i];
        }
        
        strcat(paddedBinary, temp);
        strcpy(temp, paddedBinary);
        decimal /= 10;
    }
    strcpy(excess3, temp);
}

int bcd8421ToDecimal(char *bcd) {
    int len = strlen(bcd);
    if(len % 4 != 0) return -1;
    
    int decimal = 0;
    int multiplier = 1;
    
    for(int i = len-4; i >= 0; i -= 4) {
        char digit[5];
        strncpy(digit, &bcd[i], 4);
        digit[4] = '\0';
        
        int digitDecimal = binaryToDecimal(digit);
        if(digitDecimal > 9) return -1;
        
        decimal += digitDecimal * multiplier;
        multiplier *= 10;
    }
    
    return decimal;
}

int bcd2421ToDecimal(char *bcd) {
    char bcd2421Table[10][5] = {
        "0000", "0001", "0010", "0011", "0100",
        "1011", "1100", "1101", "1110", "1111"
    };
    
    int len = strlen(bcd);
    if(len % 4 != 0) return -1;
    
    int decimal = 0;
    int multiplier = 1;
    
    for(int i = len-4; i >= 0; i -= 4) {
        char digit[5];
        strncpy(digit, &bcd[i], 4);
        digit[4] = '\0';
        
        int digitValue = -1;
        for(int j = 0; j < 10; j++) {
            if(strcmp(digit, bcd2421Table[j]) == 0) {
                digitValue = j;
                break;
            }
        }
        
        if(digitValue == -1) return -1;
        
        decimal += digitValue * multiplier;
        multiplier *= 10;
    }
    
    return decimal;
}

int excess3ToDecimal(char *excess3) {
    int len = strlen(excess3);
    if(len % 4 != 0) return -1;
    
    int decimal = 0;
    int multiplier = 1;
    
    for(int i = len-4; i >= 0; i -= 4) {
        char digit[5];
        strncpy(digit, &excess3[i], 4);
        digit[4] = '\0';
        
        int digitDecimal = binaryToDecimal(digit);
        if(digitDecimal < 3 || digitDecimal > 12) return -1;
        
        decimal += (digitDecimal - 3) * multiplier;
        multiplier *= 10;
    }
    
    return decimal;
}

void binaryToGray(char *binary, char *gray) {
    int len = strlen(binary);
    gray[0] = binary[0];
    
    for(int i = 1; i < len; i++) {
        if(binary[i-1] == binary[i]) {
            gray[i] = '0';
        } else {
            gray[i] = '1';
        }
    }
    gray[len] = '\0';
}

void grayToBinary(char *gray, char *binary) {
    int len = strlen(gray);
    binary[0] = gray[0];
    
    for(int i = 1; i < len; i++) {
        if(gray[i] == '0') {
            binary[i] = binary[i-1];
        } else {
            binary[i] = (binary[i-1] == '0') ? '1' : '0';
        }
    }
    binary[len] = '\0';
}

int convertFromAnyBase(char *number, int fromBase) {
    int decimal = 0;
    int len = strlen(number);
    
    for(int i = 0; i < len; i++) {
        int digit = charToDigit(number[i]);
        decimal += digit * pow(fromBase, len-1-i);
    }
    
    return decimal;
}

void convertToAnyBase(int decimal, int toBase, char *result) {
    if(decimal == 0) {
        strcpy(result, "0");
        return;
    }
    
    int i = 0;
    while(decimal > 0) {
        result[i++] = digitToChar(decimal % toBase);
        decimal /= toBase;
    }
    result[i] = '\0';
    
    // Reverse the string
    int len = strlen(result);
    for(int j = 0; j < len/2; j++) {
        char temp = result[j];
        result[j] = result[len-1-j];
        result[len-1-j] = temp;
    }
}

void findRsComplement(char *number, int r, int digits, char *result) {
    // First find (r-1)'s complement
    findR1sComplement(number, r, digits, result);
    
    // Then add 1
    int carry = 1;
    int len = strlen(result);
    
    for(int i = len-1; i >= 0 && carry; i--) {
        int digit = charToDigit(result[i]) + carry;
        if(digit >= r) {
            digit = digit % r;
            carry = 1;
        } else {
            carry = 0;
        }
        result[i] = digitToChar(digit);
    }
}

void findR1sComplement(char *number, int r, int digits, char *result) {
    int len = strlen(number);
    
    // Pad with leading zeros if necessary
    for(int i = 0; i < digits - len; i++) {
        result[i] = '0';
    }
    strcpy(&result[digits-len], number);
    
    // Find complement
    for(int i = 0; i < digits; i++) {
        int digit = charToDigit(result[i]);
        result[i] = digitToChar(r - 1 - digit);
    }
    result[digits] = '\0';
}

int isValidNumber(char *number, int base) {
    int len = strlen(number);
    for(int i = 0; i < len; i++) {
        int digit = charToDigit(number[i]);
        if(digit >= base || digit < 0) {
            return 0;
        }
    }
    return 1;
}

int charToDigit(char c) {
    if(c >= '0' && c <= '9') {
        return c - '0';
    } else if(c >= 'A' && c <= 'Z') {
        return c - 'A' + 10;
    } else if(c >= 'a' && c <= 'z') {
        return c - 'a' + 10;
    }
    return -1;
}

char digitToChar(int digit) {
    if(digit >= 0 && digit <= 9) {
        return digit + '0';
    } else if(digit >= 10 && digit <= 35) {
        return digit - 10 + 'A';
    }
    return '?';
}