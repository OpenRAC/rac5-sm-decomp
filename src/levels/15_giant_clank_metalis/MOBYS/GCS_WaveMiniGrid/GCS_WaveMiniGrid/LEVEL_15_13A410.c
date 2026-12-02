/* LEVEL_15/21:0x13A410. Copy the Mini grid template and its owned blocks. */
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

typedef struct Sub15C {
    int w[0x57];
} Sub15C;

typedef struct Alloc194 {
    Sub08 s00;
    unsigned char gap08[8];
    Sub0C s10;
    Sub1C s1C;
    Sub15C s38;
} Alloc194;

typedef struct Obj13A410 {
    int x00;
    Sub08 *p04;
    unsigned char pad08[0x20];
    Sub0C *p28;
    Sub15C *p2C;
    unsigned char pad30[0x68];
    int rand98;
} Obj13A410;

extern Obj13A410 D_00170FE8;
extern char D_00172D80[];

extern void *func_0D4FE0(int size, int flags, char *file, int line);
extern int rand(void);
struct Obj;
extern void func_139F70(struct Obj *owner, char *config);

void func_13A410(void *a0, void *state)
{
    Obj13A410 *dst = state;
    Obj13A410 *src;
    Alloc194 *blk;
    Sub0C *p28;
    Sub08 *p04;
    Sub15C *p2C;
    Sub1C *p14;

    blk = (Alloc194 *)func_0D4FE0(sizeof(Alloc194), 0, D_00172D80, 0x14B);
    src = &D_00170FE8;
    *dst = *src;
    p28 = src->p28;
    p04 = src->p04;
    p2C = src->p2C;
    p14 = p28->p00;
    blk->s00 = *p04;
    dst->p04 = &blk->s00;
    blk->s10 = *p28;
    blk->s1C = *p14;
    blk->s38 = *p2C;
    blk->s10.p00 = &blk->s1C;
    dst->p28 = &blk->s10;
    dst->p2C = &blk->s38;
    dst->rand98 = rand();
    func_139F70(a0, (char *)dst);
}
