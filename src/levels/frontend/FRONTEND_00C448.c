extern int func_01F550(unsigned char *, int *);
int func_00C448(char *text)
{
    int length;
    int extra;
    if (!text) return 0;
    length = 0;
    while (text[length]) {
        if (((unsigned char)text[length] ^ 0x95) == 0) {
            ++length;
            extra = 0;
            func_01F550((unsigned char *)(text + length), &extra);
            length += extra;
        } else {
            ++length;
        }
    }
    return length;
}
