/* RAC5 role
 * Symbol: func_15D948
 * Name: ElectroSoldier_Activate
 * Kind: descriptive
 * Subsystem: Enemies / Electro soldier
 * Confidence: high
 * Behavior: Activation of the soldier. Sets its state bits, clears its
 *   60-byte state record and returns 0 when its start behavior is 3 or higher,
 *   when func_02E790 fails or when it has no link. Otherwise it registers
 *   itself with its group using one of two callbacks, creates its collision
 *   proxy and enters it in the pool with bounds moved to the target position,
 *   reads its speed from the table of the current difficulty, resets the model
 *   scale to 1 and returns 1.
 * Evidence: Installed as the ElectroSoldier01::activate callback.
 *   func_0133E8 is the accepted proxy setup and func_0919C8 the accepted pool
 *   registration on D_00216E78; D_00203A00 is indexed by D_002043F0 minus one
 *   and by func_027298. The meaning of the single state numbers is not known.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x15D948; one complete USA placement
 */

/* LEVEL_09.REL:0x15D948 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x0C];
    int solid_0C;
    int query_10;
    int trigger_14;
    char pad_18[0x10];
    float scale_28;
    char pad_2C[8];
} Record;

typedef struct {
    char pad_00[4];
    Record *records_04;
    char pad_08[0x37];
    unsigned char kind_3F;
} Desc;

typedef struct Actor Actor;

typedef struct {
    unsigned short id_00;
    char pad_02;
    unsigned char pool_03;
    Actor *target_04;
    Vec3 low_08;
    Vec3 high_14;
    unsigned char next_pool_20;
    char pad_21;
    unsigned short extra_22;
} Proxy;

typedef struct {
    Proxy proxy_00;
    char pad_24[8];
    float speed_2C;
    char pad_30[8];
    unsigned char marker_38;
    char pad_39[3];
} State;

typedef struct {
    char pad_00[0x29];
    unsigned char mode_29;
    char pad_2A[6];
    char *group_30;
    int linked_34;
    char pad_38[5];
    unsigned char option_3D;
} Info;

struct Actor {
    char pad_00[0x30];
    Vec3 pos_30;
    char pad_3C[4];
    Desc *desc_40;
    unsigned char record_44;
    unsigned char behavior_45;
    char pad_46[0x0E];
    Info *info_54;
    State *state_58;
    char pad_5C[8];
    unsigned int flags_64;
    char pad_68[0x0F];
    unsigned char previous_77;
    unsigned int flags_78;
};

typedef struct {
    char pad_00[0x68];
} Pool;

extern Pool D_00216E78[];
extern float D_00203A00[][4][4];
extern int D_002043F0;

extern void *memset(void *p, int c, unsigned int n);
extern int func_02E790(Info *info, Actor *o);
extern void func_163230(char *group, Actor *member, void (*notify)(char *));
extern void func_15F7C8(char *object);
extern void func_15EEB8(char *object);
extern void func_0133E8(State *s, Actor *o, int mode, int flags);
extern void func_0919C8(Pool *pool, Proxy *p, Vec3 *low, Vec3 *high, unsigned int flags);
extern int func_027298(void);

static __inline__ float Tuning(int column)
{
    return D_00203A00[D_002043F0 - 1][func_027298()][column];
}

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

int func_15D948(Actor *o)
{
    State *state = o->state_58;
    Info *info = o->info_54;
    Actor *target;
    Desc *desc;
    Record *record;
    Vec3 low;
    Vec3 high;
    unsigned int source;
    unsigned int base;
    unsigned int alt;
    unsigned int flags;
    unsigned int pool;

    o->flags_78 = (o->flags_78 & 0xFFF0FFFF) | 0x20000;
    memset(state, 0, sizeof(*state));
    if (o->behavior_45 >= 3) {
        return 0;
    }
    if (func_02E790(info, o) == 0) {
        return 0;
    }
    if (info->linked_34 == 0) {
        return 0;
    }
    if (o->behavior_45 == 0xD) {
        if (info->group_30 != 0) {
            func_163230(info->group_30, o, func_15F7C8);
        }
    } else {
        if (info->group_30 != 0) {
            func_163230(info->group_30, o, func_15EEB8);
        }
    }
    func_0133E8(state, o, 1, 0x1010);
    target = state->proxy_00.target_04;
    Add(&low, &state->proxy_00.low_08, &target->pos_30);
    Add(&high, &state->proxy_00.high_14, &target->pos_30);
    desc = target->desc_40;
    record = desc->records_04 + target->record_44;
    source = target->flags_64;
    base = source & 0x1420;
    alt = base | 1;
    flags = base | 0x81;
    if (record->solid_0C == 0) {
        flags = alt;
    }
    if (record->query_10 != 0) {
        flags |= 0x100;
    }
    if (record->trigger_14 != 0) {
        flags |= 0x200;
    }
    if (desc->kind_3F == 1) {
        flags |= 0x800;
    }
    if ((source >> 3) & 1) {
        flags |= 0x400;
    }
    pool = state->proxy_00.next_pool_20;
    state->proxy_00.pool_03 = pool;
    func_0919C8(&D_00216E78[pool], &state->proxy_00, &low, &high, flags | state->proxy_00.extra_22);
    state->speed_2C = Tuning(1);
    o->desc_40->records_04[o->record_44].scale_28 = 1.0f;
    if (info->option_3D != 0) {
        info->mode_29 = 3;
    }
    state->marker_38 = 0xFF;
    o->previous_77 = 0x4B;
    return 1;
}
