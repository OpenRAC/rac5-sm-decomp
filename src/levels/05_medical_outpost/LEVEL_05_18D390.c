extern void func_07C790(char *o, unsigned int a1, int a2, int a3);

void func_18D390(char *a0, float *a1, float *a2, int a3)
{
    float d[3];
    unsigned int old;
    unsigned int bit;
    int mask;

    if (a0 == 0) {
        return;
    }
    d[0] = *(float *)(a0 + 0x30) - a2[0];
    d[1] = *(float *)(a0 + 0x34) - a2[1];
    d[2] = *(float *)(a0 + 0x38) - a2[2];
    if (d[0] * a1[0] + d[1] * a1[1] + d[2] * a1[2] > 0.0f) {
        mask = -0x21;
        old = *(unsigned int *)(a0 + 0x64);
        bit = old >> 5;
        *(unsigned int *)(a0 + 0x64) = old & mask;
        func_07C790(a0, 0xFFFFFFFFU, a3, 0);
        bit = bit & 1;
        *(unsigned int *)(a0 + 0x64) = (*(unsigned int *)(a0 + 0x64) & mask) | (bit << 5);
    }
}
