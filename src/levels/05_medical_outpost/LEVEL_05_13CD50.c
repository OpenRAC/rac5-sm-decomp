/* LEVEL_05:0x13CD50 -- placement copy of LEVEL_01_1413E8.c: clears a five-slot pointer list, releasing each non-null entry through a helper. */

struct ActiveParticle {
    void *record;
};

extern struct ActiveParticle D_001E5718;

void func_094EA0(void *a);

static inline void Release(int *slot)
{
    int p;

    do {
        p = slot[0];
        if (p != 0) {
            if (p == (int)D_001E5718.record) {
                D_001E5718.record = 0;
            } else {
                func_094EA0((void *)p);
            }
            slot[0] = 0;
        }
    } while (0);
}

void func_13CD50(char *a0)
{
    int *s0;
    unsigned int i;

    s0 = *(int **)(a0 + 0x58);
    Release(s0);
    s0 += 4;
    for (i = 0; i < 5; i++) {
        Release(s0);
        s0++;
    }
}
