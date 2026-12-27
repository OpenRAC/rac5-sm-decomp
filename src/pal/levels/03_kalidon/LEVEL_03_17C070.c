/* RAC5 role
 * Symbol: func_17C070
 * Name: InitProjectileRecord
 * Kind: inferred
 * Subsystem: Level objects / Projectiles
 * Confidence: medium
 * Behavior: Converts the timer to seconds at 25 frames per second and caches the
 *   squared radius. Registers a point and selects yellow or green from the hot flag.
 * Evidence: Both bounds use the object position. A valid linked record resets an
 *   out-of-range age, but the projectile type is unclear.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x17D408
 */
typedef struct GDE_Sound GDE_Sound;

typedef struct {
    char pad_00[0x14];
    unsigned short count;
} Link;

typedef struct {
    Link *link;
    char pad_04[0x0C];
    float timer;
    char pad_14[4];
    float radius;
    char pad_1C;
    unsigned char hot;
    unsigned char age;
} Rec;

typedef struct {
    int w00;
    char pad_04[10];
    unsigned char b0E;
    unsigned char b0F;
    int w10;
    int w14;
    float f18;
} Sub;

typedef struct {
    char pad_00[0x30];
    char pos[0x14];
    char pad_44[2];
    unsigned char b46;
    char pad_47[0x0D];
    Rec *rec;
    Sub *sub;
    char pad_5C[0x10];
    unsigned int color;
    char pad_70[6];
    unsigned char b76;
    unsigned char b77;
} Obj;

typedef struct Pool Pool;

extern GDE_Sound *D_00220370;
extern int D_0021F414;
extern Pool D_0024A578;
extern GDE_Sound *func_1282D0(unsigned int signature);
extern void func_0951A0(Pool *pool, Sub *sub, char *a, char *b, unsigned int flags);

static __inline__ int Rebase(int *p)
{
    int ok;

    if (*p == 0) {
        ok = 0;
    } else {
        *p = D_0021F414 + *p;
        ok = 1;
    }
    return ok;
}

int func_17C070(Obj *o)
{
    Rec *rec = o->rec;
    Sub *sub = o->sub;

    if (D_00220370 == 0) {
        D_00220370 = func_1282D0(0x8de63d54u);
    }
    rec->timer = rec->timer * (1.0f / 25.0f);
    sub->f18 = rec->radius * rec->radius;
    if (Rebase((int *)&rec->link) && rec->link->count <= rec->age) {
        rec->age = 0;
    }
    sub->w10 = (int)o;
    sub->w14 = 0;
    sub->w00 = 0;
    sub->b0F = 0;
    sub->b0E = 5;
    func_0951A0(&D_0024A578, sub, o->pos, o->pos, 0x1410);
    o->b76 = 0x40;
    o->b77 = 0x80;
    o->b46 = 0;
    if (rec->hot != 0) {
        o->color = 0xFF00FFFF;
    } else {
        o->color = 0xFF00FF00;
    }
    return 1;
}
