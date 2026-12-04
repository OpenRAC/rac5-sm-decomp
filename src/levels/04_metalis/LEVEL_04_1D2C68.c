/* LEVEL_04:0x1D2C68 -- placement copy of LEVEL_01_1BFF20.c: releases a table of resource handles. */
typedef struct { int *h0, *h1; int *a[5]; } Tab;
typedef struct { char pad0[0x58]; Tab *tab; } Obj;
struct ActiveParticle {
    void *record;
};

extern struct ActiveParticle D_0020F858;
extern void func_09A948(int *h);

static inline void release(int **slot)
{
    if (*slot) {
        if (*slot == D_0020F858.record)
            D_0020F858.record = 0;
        else
            func_09A948(*slot);
        *slot = 0;
    }
}

void func_1D2C68(Obj *o)
{
    Tab *t;
    unsigned i;
    int *h;
    int **p;

    t = o->tab;
    release(&t->h0);
    for (i = 0, p = t->a; i < 5; i++, p++)
        release(p);
    h = t->h1;
    while (h) {
        if (h == D_0020F858.record)
            D_0020F858.record = 0;
        else
            func_09A948(h);
        t->h1 = 0;
        h = t->h1;
    }
}
