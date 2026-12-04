extern void func_1A4B98(unsigned char *s, int mode);

void func_1A5B88(unsigned char *s) {
    unsigned char v = s[0x45];
    if (v == 7) {
        return;
    }
    if (v == 1 || v == 9) {
        func_1A4B98(s, 1);
    } else {
        func_1A4B98(s, 8);
    }
    s[0x46] = 0;
}
