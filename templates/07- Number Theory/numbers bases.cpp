// Uppercase digits, base in [2,16], nonnegative values fitting in int.
const string letters = "0123456789ABCDEF";

int toDecimal(string in, int base) {
    assert(2 <= base && base <= 16);
    int res = 0;
    for (char c : in) {
        size_t digit = letters.find(c);
        assert(digit < (size_t)base);
        res = res * base + digit;
    }
    return res;
}

string fromDecimal(int num, int base) {
    assert(num >= 0 && 2 <= base && base <= 16);
    string res;
    do {
        res += letters[num % base];
        num /= base;
    } while (num);
    reverse(res.begin(), res.end());
    return res;
}

/*
Group k base-b digits into a single digit in base b^k. Each group has value
in [0,b^k); work from the least significant end so only the first group may
be short. To reduce a giant input modulo m, Horner-evaluate the digits or
groups modulo m and widen the multiplication before reducing.
*/
