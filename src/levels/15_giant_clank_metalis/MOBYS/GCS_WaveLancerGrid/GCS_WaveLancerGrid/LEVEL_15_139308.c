/* LEVEL_15/21:0x139308. Copy the Lancer grid template and its owned blocks. */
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

typedef struct Sub110 {
    int w[0x44];
} Sub110;

typedef struct Alloc140 {
    Sub08 s00;
    Sub0C s08;
    Sub1C s14;
    Sub110 s30;
} Alloc140;

typedef struct Obj139308 {
    int x00;
    Sub08 *p04;
    unsigned char pad08[0x20];
    Sub0C *p28;
    Sub110 *p2C;
    unsigned char pad30[0x68];
    int rand98;
} Obj139308;

extern Obj139308 D_00171258;
extern char D_00172600[];

extern void *func_0D4FE0(int size, int flags, char *file, int line);
extern int rand(void);
extern void func_138FA8(void *a0, Obj139308 *a1);

void func_139308(void *a0, void *state)
{
    Obj139308 *dst = state;
    Obj139308 *src;
    Alloc140 *blk;
    Sub0C *p28;
    Sub08 *p04;
    Sub110 *p2C;
    Sub1C *p14;

    blk = (Alloc140 *)func_0D4FE0(sizeof(Alloc140), 0, D_00172600, 0x10A);
    src = &D_00171258;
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
    func_138FA8(a0, dst);
}
