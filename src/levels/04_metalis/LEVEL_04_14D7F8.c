/* LEVEL_04:0x14D7F8 -- placement copy of LEVEL_01_1413E8.c: clears a five-slot pointer list, releasing each non-null entry through a helper. */

struct ActiveParticle {
    void *record;
};

extern struct ActiveParticle D_0020F858;

void func_09A948(void *a);

static inline void Release(int *slot)
{
    int p;

    do {
        p = slot[0];
        if (p != 0) {
            if (p == (int)D_0020F858.record) {
                D_0020F858.record = 0;
            } else {
                func_09A948((void *)p);
            }
            slot[0] = 0;
        }
    } while (0);
}

void func_14D7F8(char *a0)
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
