/* LEVEL_04:0x033AA8 -- placement copy of LEVEL_02_0367D0.c: walks eight pointer slots in a sub-block, releasing each one and clearing a global when it matches, then clears a flag byte. */

struct ActiveParticle {
    void *record;
};

extern struct ActiveParticle D_0020F858;

extern void func_09A948(int *address);

void func_033AA8(char *a0)
{
    char *s2;
    int **s0;
    unsigned int i;

    s2 = *(char **)(a0 + 0x58);
    s0 = (int **)(s2 + 0x6C);
    i = 0;
    do {
        if (*s0 != 0) {
            if (*s0 == D_0020F858.record) {
                D_0020F858.record = 0;
            } else {
                func_09A948(*s0);
            }
            *s0 = 0;
        }
        i++;
        s0++;
    } while (i < 8);
    *(unsigned char *)(s2 + 0xAD) = 0;
}
