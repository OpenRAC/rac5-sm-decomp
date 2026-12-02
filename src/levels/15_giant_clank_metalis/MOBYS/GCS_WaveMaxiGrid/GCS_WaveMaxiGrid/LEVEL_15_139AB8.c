/* LEVEL_15/21:0x139AB8. Copy the Maxi grid template and its owned blocks. */
typedef struct Sub08 {
    int w[2];
} Sub08;

typedef struct Sub1C {
    int w[7];
} Sub1C;

typedef struct Sub0C {
    Sub1C *p00;
    int w04;
    int w08;
} Sub0C;

typedef struct Sub138 {
    int w[0x4e];
} Sub138;

typedef struct Alloc168 {
    Sub08 s00;
    Sub0C s08;
    Sub1C s14;
    Sub138 s30;
} Alloc168;

typedef struct Obj139AB8 {
    int x00;
    Sub08 *p04;
    unsigned char pad08[0x20];
    Sub0C *p28;
    Sub138 *p2C;
    unsigned char pad30[0x68];
    int rand98;
} Obj139AB8;

extern Obj139AB8 D_00171084;
extern char D_001729B0[];

extern void *func_0D4FE0(int size, int flags, char *file, int line);
extern int rand(void);
extern void func_139720(void *a0, Obj139AB8 *a1);

void func_139AB8(void *a0, void *state)
{
    Obj139AB8 *dst = state;
    Obj139AB8 *src = &D_00171084;
    Alloc168 *blk;
    Sub0C *p28;
    Sub08 *p04;
    Sub138 *p2C;
    Sub1C *p14;

    *dst = *src;
    blk = (Alloc168 *)func_0D4FE0(sizeof(Alloc168), 0, D_001729B0, 0x11E);
    p28 = src->p28;
    p04 = src->p04;
    p2C = src->p2C;
    p14 = p28->p00;
    blk->s00 = *p04;
    dst->p04 = &blk->s00;
    blk->s08 = *p28;
    blk->s14 = *p14;
    blk->s30 = *p2C;
    blk->s08.p00 = &blk->s14;
    dst->p28 = &blk->s08;
    dst->p2C = &blk->s30;
    dst->rand98 = rand();
    func_139720(a0, dst);
}
