#include "utils.hpp"

int hexToDecimal(const std::string& hex) {
    int decimal = 0;
    int base = 1; // 16^0

    for (int i = hex.length() - 1; i >= 0; --i) {
        char ch = std::toupper(hex[i]); // make it uppercase for uniformity

        int value;
        if (ch >= '0' && ch <= '9')
            value = ch - '0';
        else if (ch >= 'A' && ch <= 'F')
            value = ch - 'A' + 10;
        else
            return -1;

        decimal += value * base;
        base *= 16;
    }

    return decimal;
}


char decode_hex(std::string c)
{
    int r = hexToDecimal(c);
    if (r == -1)
        return 0;
    return r;
}