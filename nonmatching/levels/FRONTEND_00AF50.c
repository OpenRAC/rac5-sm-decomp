/* USA FRONTEND.REL [0x00AF50, 0x00B090).
 * gnu-ee-trial with -mno-check-zero-division links 320 of 320 bytes.
 * The first differing word starts at +0x14.
 * Resolve the quotient and table index register lifetimes with the measured no-check-zero-division compilation.
 */
struct Pair {
    int a;
    int b;
};

extern unsigned char D_0002FE28[];
extern unsigned char D_0002FE40[];
extern unsigned char D_0002FE58[];
extern struct Pair D_0002FE78[];

int func_00AF50(unsigned short code, unsigned char *out)
{
    unsigned int idx;
    unsigned int lead;
    unsigned int mid;
    unsigned int tail;
    unsigned char c;
    unsigned char v;
    unsigned char t;
    unsigned char *p;
    int n;

    if ((unsigned short)(code + 0x2854) < 0x2C) {
        code = (code & 0xFF) << 8;
    }
    if ((unsigned int)(code - 0x3131) < 0x33) {
        out[0] = code;
        return 1;
    }
    idx = (unsigned short)(code + 0x5400);
    if (idx < 0x2BA4) {
        tail = idx % 28;
        lead = idx / 28;
        mid = lead % 21;
        lead = lead / 21;
        t = D_0002FE58[tail];
        c = D_0002FE28[lead];
        v = D_0002FE40[mid];
        p = out;
        if (c != 0xFF) {
            out[0] = c;
            p = out + 1;
        }
        if (v != 0xFF) {
            *p = v;
            p++;
        }
        if (t != 0xFF) {
            *p = t;
            p++;
        }
        n = p - out;
        switch (n) {
        case 1:
            return 1;
        case 2:
            return D_0002FE78[mid].a;
        case 3:
            return D_0002FE78[mid].b;
        }
    }
    return 0;
}
