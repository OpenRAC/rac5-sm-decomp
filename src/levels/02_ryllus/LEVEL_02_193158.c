/* LEVEL_02:0x193158 -- placement copy of LEVEL_01_17D1C8.c: fills six words of a table by passing each entry of a record table through a helper. */

typedef struct GDE_Sound GDE_Sound;

extern char D_003AEAD0[];
extern char D_00239D80[];

extern GDE_Sound *func_130418(unsigned int signature);

void func_193158(void)
{
    char *base;
    GDE_Sound **dst;
    char *src;
    int v;
    unsigned int i;

    base = D_003AEAD0;
    dst = (GDE_Sound **)(base + 0xA4);
    src = D_00239D80;
    i = 0;
    do {
        v = *(int *)src;
        i++;
        src += 0x18;
        *dst = func_130418(v);
        dst++;
    } while (i != 6);
}
