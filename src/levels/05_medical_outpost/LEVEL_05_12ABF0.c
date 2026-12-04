/* LEVEL_05:0x12ABF0 -- placement copy of LEVEL_01_12F278.c: resolves three cached hashes and resets an object plus its three 0xF8-byte records. */
typedef struct Rec {
    char pad0[0x68];
    unsigned int flags;
    int one;
    short s70;
    short s72;
    short s74;
    char pad1[0x84 - 0x76];
    short s84;
    char pad2[0xA4 - 0x86];
    unsigned char b0;
    unsigned char b1;
    char pad3[0xF8 - 0xA6];
} Rec;

extern int D_001F5FAC;
extern int D_001F5FB0;
extern int D_001F5FB4;
extern float D_00206D78[3];
extern Rec D_0033D8A0[3];
extern unsigned short D_00283C80;
extern struct GDE_Sound *func_1259E0(unsigned int signature);
extern void *memset(void *, int, unsigned int);

void func_12ABF0(char *o)
{
    Rec *r;
    float *pa;
    float *pb;

    if (D_001F5FAC == 0)
        D_001F5FAC = (int)((struct WAD_FILE_SOUND_BLOCK *)func_1259E0(0x09B077B5));
    if (D_001F5FB0 == 0)
        D_001F5FB0 = (int)((struct WAD_FILE_SOUND_BLOCK *)func_1259E0(0xE2727F03));
    if (D_001F5FB4 == 0)
        D_001F5FB4 = (int)((struct WAD_FILE_SOUND_BLOCK *)func_1259E0(0x64A0B940));
    *(int *)(o + 0xC0) = 0;
    pa = (float *)(o + 0xA8);
    pb = (float *)(o + 0xB4);
    pa[0] = D_00206D78[0];
    pa[1] = D_00206D78[1];
    pa[2] = D_00206D78[2];
    pb[0] = D_00206D78[0];
    pb[1] = D_00206D78[1];
    pb[2] = D_00206D78[2];
    o[0xC9] = 0;
    o[0xC6] = 0;
    o[0xC7] = 0;
    o[0xC8] = 0;
    *(short *)(o + 0xC4) = -1;

    r = D_0033D8A0;
    memset(&r[0], 0, sizeof(Rec));
    r[0].one = 1;
    r[0].b1 = 0x12;

    r[0].b0 = 0;
    r[0].s74 = D_00283C80;
    r[0].s84 = D_00283C80;
    r[0].s70 = 1;
    r[0].flags |= 2;
    memset(&r[1], 0, sizeof(Rec));
    r[1].flags |= 2;
    r[1].one = 1;
    r[1].s74 = D_00283C80;
    r[1].s84 = D_00283C80;
    r[1].b1 = 0x12;
    r[1].b0 = 1;
    r[1].s70 = 1;

    memset(&r[2], 0, sizeof(Rec));
    r[2].flags |= 6;
    r[2].b1 = 0x12;
    r[2].b0 = 1;
    r[2].one = 1;
    r[2].s70 = 1;
    r[2].s74 = D_00283C80;
    r[2].s84 = D_00283C80;
}
