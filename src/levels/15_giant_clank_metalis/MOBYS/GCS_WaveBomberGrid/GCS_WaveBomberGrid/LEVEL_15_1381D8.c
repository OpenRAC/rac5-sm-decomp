/* LEVEL_15/21:0x1381D8. Copy the Bomber grid template and its owned blocks. */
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

typedef struct Sub140 {
    int w[0x50];
} Sub140;

typedef struct Alloc170 {
    Sub08 s00;
    Sub0C s08;
    Sub1C s14;
    Sub140 s30;
} Alloc170;

typedef struct Obj1381D8 {
    int x00;
    Sub08 *p04;
    unsigned char pad08[0x20];
    Sub0C *p28;
    Sub140 *p2C;
    unsigned char pad30[0x68];
    int rand98;
} Obj1381D8;

extern Obj1381D8 D_001711BC;
extern char D_00171D78[];

extern void *func_0D4FE0(int size, int flags, char *file, int line);
extern int rand(void);
extern void func_137EA8(void *a0, Obj1381D8 *a1);

void func_1381D8(void *a0, void *state)
{
    Obj1381D8 *dst = state;
    Obj1381D8 *src;
    Alloc170 *blk;
    Sub0C *p28;
    Sub08 *p04;
    Sub140 *p2C;
    Sub1C *p14;

    blk = (Alloc170 *)func_0D4FE0(sizeof(Alloc170), 0, D_00171D78, 0x10A);
    src = &D_001711BC;
    *dst = *src;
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
    func_137EA8(a0, dst);
}
