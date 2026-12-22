/* RAC5 role
 * Symbol: func_07D9E8
 * Name: UpdateObjectPools
 * Kind: descriptive
 * Subsystem: Objects / Update loop
 * Confidence: medium
 * Behavior: Runs once per frame with a time value. For every object pool of
 *   the level it calls the begin callback of the class, then, unless the class
 *   is flagged as skipped, walks the objects until all active and waiting ones
 *   are handled. An active object is updated when it is inside its own radius
 *   around the reference point and not hidden for the current mode. A waiting
 *   object has its two-bit countdown lowered, the waiting count of its owner
 *   is kept in step, and func_07C7D0 is called when it reaches zero. After the
 *   end callbacks it calls func_01B770 when the clock of the game record
 *   changed during the update.
 * Evidence: The pool, class and object layouts come from the offsets used
 *   here; func_07C7D0 clears the same flag bits and lowers the same owner
 *   counter. The meaning of the mode byte D_001F616D, of the kind mask 0x242
 *   and of the three cleared globals is not known.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x07D9E8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x07D9E8 */
struct Pool;

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct ItemState {
    unsigned int active : 1;
    unsigned int phase : 2;
    unsigned int rest : 29;
} ItemState;

typedef struct Item {
    char pad_00[0x30];
    Vec3 pos;
    char pad_3C[4];
    struct Pool *owner;
    char pad_44[0x20];
    union {
        unsigned int flags;
        ItemState bits;
    } state;
    char pad_68[0xE];
    unsigned char radius;
    char pad_77[9];
} Item;

typedef struct Game {
    char pad_00[0x96C];
    float clock;
} Game;

typedef struct Frame {
    Game *game;
    char *hero;
    int w08;
} Frame;

typedef struct Class {
    char pad_00[0x3C];
    unsigned int flags;
    char pad_40[8];
    void (*begin)(struct Pool *pool);
    char pad_4C[0x14];
    void (*updated)(float dt, Item *item, Frame *frame);
    void (*end)(struct Pool *pool);
} Class;

typedef struct Pool {
    char pad_00[0xC];
    Item *items;
    Class *cls;
    char pad_14[8];
    void (*update)(Item *item, float dt);
    char pad_20[0x10];
    int count;
    char pad_34[0xB];
    unsigned char kind;
    unsigned short active;
    unsigned short waiting;
} Pool;

typedef struct PoolTable {
    char pad_00[0x34];
    Pool *pools;
    int count;
} PoolTable;

extern PoolTable *D_00206D90;
extern Game D_00235140;
extern int D_0023AB90;
extern int D_0023A88C;
extern int D_0023AD18;
extern unsigned char D_001F616D;

extern void func_082AF0(void);
extern void func_01A2A0(Vec4 *out);
extern char *func_0011D8(void);
extern void func_07C7D0(Item *item);
extern void func_01B770(int);

static __inline__ float DistSq3(Vec3 *a, Vec3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static __inline__ void SetPhase(Item *item, int phase)
{
    int was = (item->state.flags & 6) == 0;
    int now = phase == 0;

    if (was != now) {
        if (item->owner != 0) {
            if (now)
                item->owner->waiting--;
            else
                item->owner->waiting++;
        }
    }
    item->state.bits.phase = phase;
}

void func_07D9E8(float dt)
{
    Vec4 eye;
    Frame frame;
    Game *game;
    Pool *pool;
    Pool *end;
    Class *cls;
    Item *item;
    Item *itemEnd;
    float clock;
    unsigned int kinds;
    unsigned int hidden;
    unsigned int flags;
    int left;

    if (D_00206D90 == 0)
        return;
    game = &D_00235140;
    clock = 0.0f;
    if (game != 0)
        clock = game->clock;
    func_082AF0();
    D_0023A88C = 0;
    D_0023AB90 = 0;
    D_0023AD18 = 0;
    func_01A2A0(&eye);
    frame.hero = func_0011D8();
    frame.game = game;
    frame.w08 = 0;
    pool = D_00206D90->pools;
    end = pool + D_00206D90->count;
    for (; pool != end; pool++) {
        cls = pool->cls;
        if (cls->begin != 0)
            cls->begin(pool);
        if (!(cls->flags & 0x80)) {
            left = pool->active + pool->waiting;
            if (left != 0) {
                if (D_001F616D != 0)
                    kinds = 0;
                else
                    kinds = (1 << pool->kind) & 0x242;
                hidden = kinds != 0 ? 0x10 : 0;
                item = pool->items;
                itemEnd = item + pool->count;
                for (; item != itemEnd; item++) {
                    flags = item->state.flags | hidden;
                    if (flags & 1) {
                        if (!(item->radius != 0 && DistSq3(&item->pos, (Vec3 *)&eye) > (float)(item->radius * item->radius)) && !(flags & 0x10)) {
                            pool->update(item, dt);
                            if (cls->updated != 0)
                                cls->updated(dt, item, &frame);
                        }
                        left--;
                        if (left == 0)
                            break;
                    } else if (flags & 6) {
                        SetPhase(item, item->state.bits.phase - 1);
                        if ((item->state.flags & 6) == 0)
                            func_07C7D0(item);
                        left--;
                        if (left == 0)
                            break;
                    }
                }
            }
        }
        if (cls->end != 0)
            cls->end(pool);
    }
    game = &D_00235140;
    if (game != 0 && clock != game->clock)
        ((void (*)(void))func_01B770)();
}
