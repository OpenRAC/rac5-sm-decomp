/* RAC5 role
 * Symbol: func_1C1BB0
 * Name: Skyboarder_Activate
 * Kind: descriptive
 * Subsystem: Enemies / Skyboarder
 * Confidence: high
 * Behavior: Activation of a skyboarder. Returns -1 when it is not scripted
 *   and func_1342E0 rejects its group byte, and 0 when it is not scripted and
 *   its path reference is empty or not of kind 3 or its second reference does
 *   not lead to an actor with a model. Otherwise its collision node is filled
 *   and registered in the near or far pool, its nine speed settings are
 *   multiplied by 1/30, func_1C2F50 puts it in its first state (flag 2 when
 *   scripted, 0 otherwise), the running fields are cleared, an optional
 *   variant byte is copied and 1 is returned.
 * Evidence: Installed as the Skyboarder01::activate callback. The
 *   registration is the one of the accepted activations with func_081B70 and
 *   the pool table D_0024A578. That byte 8 of the settings means scripted, and
 *   that the path must be of kind 3, are inferred from their use only.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1C1BB0; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x1C1BB0 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    char pad_00[0x0C];
    int solid_0C;
    int query_10;
    int trigger_14;
    char pad_18[0x1C];
} ModelEntry;

typedef struct {
    char pad_00[4];
    ModelEntry *entries_04;
    char pad_08[0x37];
    unsigned char mode_3F;
} Model;

typedef struct Actor Actor;

typedef struct {
    int link_00;
    char pad_04[0x0A];
    unsigned char kind_0E;
    unsigned char pool_0F;
    Actor *owner_10;
    int backlink_14;
    unsigned int flags_18;
} Node;

typedef struct {
    char pad_00[0x16];
    unsigned char kind_16;
} Path;

typedef struct {
    int path_00;
    int linked_04;
    unsigned char scripted_08;
    unsigned char group_09;
    char pad_0A;
    unsigned char variant_0B;
    float speed_0C;
    float near_10[4];
    float far_20[4];
} Info;

typedef struct {
    char pad_00[0x7C];
    int field_7C;
    char pad_80[0x30];
    int field_B0;
    char pad_B4[8];
    int field_BC;
    int field_C0;
    int field_C4;
    char pad_C8[4];
    float field_CC;
    float field_D0;
    float field_D4;
    float field_D8;
    char pad_DC[0x0C];
    Node node_E8;
} State;

struct Actor {
    char pad_00[0x40];
    Model *model_40;
    unsigned char entry_44;
    unsigned char mode_45;
    char pad_46;
    unsigned char variant_47;
    char pad_48[0x0C];
    Info *info_54;
    State *state_58;
    char pad_5C[8];
    unsigned int flags_64;
    char pad_68[0x0E];
    unsigned char field_76;
};

typedef struct {
    char pad_00[0x68];
} Pool;

extern int D_0021F414;
extern Pool D_0024A578[];

extern int func_1342E0(void);
extern int func_081B70(Vec4 *low, Vec4 *high, Actor *o);
extern void func_0951A0(Pool *pool, Node *node, Vec4 *low, Vec4 *high, unsigned int flags);
extern void func_1C2F50(Actor *o, int mode, int flag);

static __inline__ int CheckOffset(int *slot)
{
    int offset = *slot;

    if (offset == 0) {
        return 0;
    }
    *slot = D_0021F414 + offset;
    return 1;
}

static __inline__ int CheckActor(int *slot)
{
    int offset = *slot;
    Actor *linked;

    if (offset == 0) {
        return 0;
    }
    linked = (Actor *)(D_0021F414 + offset);
    if (linked->model_40 == 0) {
        *slot = 0;
        return 0;
    }
    *slot = (int)linked;
    return 1;
}

static __inline__ int IsFar(Vec4 *low, Vec4 *high)
{
    float dx = high->x - low->x;
    float dz = high->z - low->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ unsigned int BuildFlags(Actor *o)
{
    ModelEntry *entry = &o->model_40->entries_04[o->entry_44];
    unsigned int base = o->flags_64 & 0x1420;
    unsigned int plain = base | 1;
    unsigned int flags = base | 0x81;

    if (entry->solid_0C == 0) {
        flags = plain;
    }
    if (entry->query_10 != 0) {
        flags |= 0x100;
    }
    if (entry->trigger_14 != 0) {
        flags |= 0x200;
    }
    if (o->model_40->mode_3F == 1) {
        flags |= 0x800;
    }
    if ((o->flags_64 >> 3) & 1) {
        flags |= 0x400;
    }
    return flags;
}

static __inline__ void SetupNode(Actor *o, Node *node)
{
    node->kind_0E = 2;
    node->owner_10 = o;
    node->backlink_14 = 0;
    node->link_00 = 0;
}

static __inline__ void RegisterNode(Node *node, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_081B70(&low, &high, node->owner_10)) {
        int far = IsFar(&low, &high);

        node->pool_0F = far;
        func_0951A0(&D_0024A578[far], node, &low, &high, flags);
    }
}

int func_1C1BB0(Actor *o)
{
    State *state = o->state_58;
    Info *info = o->info_54;
    int i;

    state->node_E8.backlink_14 = 0;
    if (info->scripted_08 == 0 && ((int (*)(int group))func_1342E0)(info->group_09) == 0) {
        return -1;
    }
    if (!CheckOffset(&info->path_00)) {
        if (info->scripted_08 == 0) {
            return 0;
        }
    } else if (info->scripted_08 == 0 && ((Path *)info->path_00)->kind_16 != 3) {
        return 0;
    }
    if (!CheckActor(&info->linked_04) && info->scripted_08 == 0) {
        return 0;
    }
    SetupNode(o, &state->node_E8);
    state->node_E8.flags_18 = BuildFlags(o);
    o->flags_64 |= 0x1400;
    state->node_E8.flags_18 |= 0x1408;
    if (info->scripted_08 != 0) {
        state->node_E8.flags_18 |= 0x10;
    }
    RegisterNode(&state->node_E8, state->node_E8.flags_18);
    o->flags_64 |= 0x40;
    info->speed_0C *= 0.033333335f;
    for (i = 0; i < 4; i++) {
        info->near_10[i] *= 0.033333335f;
        info->far_20[i] *= 0.033333335f;
    }
    state->field_C4 = -1;
    if (info->scripted_08 != 0) {
        func_1C2F50(o, o->mode_45, 2);
    } else {
        func_1C2F50(o, o->mode_45, 0);
        state->field_7C = -1;
    }
    o->field_76 = 0;
    state->field_CC = 1.0f;
    state->field_BC = 0;
    state->field_C0 = 0;
    state->field_D0 = 0.0f;
    state->field_D4 = 0.0f;
    state->field_B0 = 0;
    state->field_D8 = 0.0f;
    if (info->variant_0B != 0) {
        o->variant_47 = info->variant_0B;
    }
    return 1;
}
