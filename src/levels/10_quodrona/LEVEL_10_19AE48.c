/* RAC5 role
 * Symbol: func_19AE48
 * Name: OttoChase_Activate
 * Kind: descriptive
 * Subsystem: Actors / Otto chase
 * Confidence: high
 * Behavior: Activation of a chasing actor. Returns 0 when four or more are
 *   already counted in D_00238C90 or when one of its four stored references is
 *   empty; three references become addresses and the fourth must lead to an
 *   actor with a model. Then its collision node is registered in the near or
 *   far pool by the size of its bounds, the chase record is cleared, its
 *   heading, position and whole transform are stored as the start, func_19B4E0
 *   puts it in state 1, func_19CB18 becomes its update hook, a flag is set and
 *   1 is returned.
 * Evidence: Installed as the OttoChase::activate callback. The registration
 *   is the one used by accepted activations with func_0823F0 and the pool
 *   table D_00238AF8. That D_00238C90 counts actors is inferred from the
 *   comparison only.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x19AE48; one complete USA placement
 */

/* LEVEL_10.REL:0x19AE48 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Transform;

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
    char pad_00[0xDC];
    void (*update_DC)(Actor *o);
} Hooks;

typedef struct {
    int link_00;
    char pad_04[0x0A];
    unsigned char kind_0E;
    unsigned char pool_0F;
    Actor *owner_10;
    int backlink_14;
} Node;

typedef struct {
    int offsets_00[4];
} Links;

typedef struct {
    char pad_00[0x40];
    Transform start_40;
    char pad_80[0x18];
    char started_98;
    char pad_99[0x0F];
    Node node_A8;
    char pad_C0[4];
    int field_C4;
    int field_C8;
    int field_CC;
    char pad_D0[0x1C];
    float target_EC[3];
    char pad_F8[4];
    int field_FC;
    float dir_x_100;
    float dir_z_104;
    int field_108;
    int field_10C;
} Chase;

struct Actor {
    Transform transform_00;
    Model *model_40;
    unsigned char entry_44;
    unsigned char state_45;
    char pad_46[2];
    Hooks *hooks_48;
    char pad_4C[8];
    Links *links_54;
    Chase *chase_58;
    char pad_5C[8];
    unsigned int flags_64;
};

typedef struct {
    char pad_00[0x68];
} Pool;

extern int D_00238C90;
extern int D_0020F9F4;
extern Pool D_00238AF8[];

extern int func_0823F0(Vec4 *low, Vec4 *high, Actor *o);
extern void func_0958E0(Pool *pool, Node *node, Vec4 *low, Vec4 *high, unsigned int flags);
extern int func_1BD8E0(void);
extern void func_19B4E0(Actor *o, int state);
extern void func_19CB18(Actor *o);

static __inline__ int CheckOffset(int *slot)
{
    int offset = *slot;

    if (offset == 0) {
        return 0;
    }
    *slot = D_0020F9F4 + offset;
    return 1;
}

static __inline__ int CheckActor(int *slot)
{
    int offset = *slot;
    Actor *linked;

    if (offset == 0) {
        return 0;
    }
    linked = (Actor *)(D_0020F9F4 + offset);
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

static __inline__ void RegisterNode(Actor *o, Node *node)
{
    Vec4 low;
    Vec4 high;
    unsigned int flags;

    node->kind_0E = 2;
    node->owner_10 = o;
    node->backlink_14 = 0;
    node->link_00 = 0;
    flags = BuildFlags(o) | 0x10;
    if (func_0823F0(&low, &high, node->owner_10)) {
        int far = IsFar(&low, &high);

        node->pool_0F = far;
        func_0958E0(&D_00238AF8[far], node, &low, &high, flags);
    }
}

static __inline__ void Copy3(float *out, const Vec4 *a)
{
    out[0] = a->x;
    out[1] = a->y;
    out[2] = a->z;
}

static __inline__ void CopyTransform(Transform *out, const Transform *a)
{
    out->forward.x = a->forward.x;
    out->forward.y = a->forward.y;
    out->forward.z = a->forward.z;
    out->forward.w = a->forward.w;
    out->right.x = a->right.x;
    out->right.y = a->right.y;
    out->right.z = a->right.z;
    out->right.w = a->right.w;
    out->up.x = a->up.x;
    out->up.y = a->up.y;
    out->up.z = a->up.z;
    out->up.w = a->up.w;
    out->position.x = a->position.x;
    out->position.y = a->position.y;
    out->position.z = a->position.z;
    out->position.w = a->position.w;
}

int func_19AE48(Actor *o)
{
    Links *links;
    Chase *chase;

    if (D_00238C90 >= 4) {
        return 0;
    }
    links = o->links_54;
    if (!CheckOffset(&links->offsets_00[0])) {
        return 0;
    }
    if (!CheckOffset(&links->offsets_00[1])) {
        return 0;
    }
    if (!CheckOffset(&links->offsets_00[2])) {
        return 0;
    }
    if (!CheckActor(&links->offsets_00[3])) {
        return 0;
    }
    chase = o->chase_58;
    chase->started_98 = 0;
    RegisterNode(o, &chase->node_A8);
    chase->field_C4 = 0;
    chase->field_CC = 0;
    chase->field_C8 = func_1BD8E0();
    chase->field_FC = 0;
    chase->dir_x_100 = o->transform_00.forward.x;
    chase->dir_z_104 = o->transform_00.forward.z;
    chase->field_108 = 0;
    chase->field_10C = 0;
    Copy3(chase->target_EC, &o->transform_00.position);
    o->state_45 = 0;
    CopyTransform(&chase->start_40, &o->transform_00);
    func_19B4E0(o, 1);
    o->hooks_48->update_DC = func_19CB18;
    o->flags_64 |= 0x800000;
    return 1;
}
