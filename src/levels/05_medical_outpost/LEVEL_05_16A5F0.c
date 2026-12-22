/* RAC5 role
 * Symbol: func_16A5F0
 * Name: StartEmitter
 * Kind: descriptive
 * Subsystem: Actors / Attached effects
 * Confidence: medium
 * Behavior: Starts an actor's effect state. It returns 0 when the state is 6
 *   or more or when a needed resource is missing. Otherwise it clears the
 *   state record, stores the state and a tuning value, and in state 2
 *   normalizes two axes, attaches a slot to the model instance and sets its
 *   update callback. It then registers itself with its parent and with a
 *   callback table, saving the returned slot index, and returns 1.
 * Evidence: func_1632D0 adds the object and func_16BE88 to a parent's member
 *   list, func_162B10 and func_1627D0 look up and claim one of eight callback
 *   slots, and D_00208D00 is read with the index D_002096F0. The exact kind of
 *   object is still unknown.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x16A5F0; one complete USA placement
 */

/* LEVEL_05.REL:0x16A5F0 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    char pad_00[0xE0];
    void (*update)(void *);
} Instance;

typedef struct {
    char pad_00[0x10];
    int w_10;
    int w_14;
    char pad_18[0x14];
    int w_2C;
    int owner_30;
    int table_34;
} Resource;

typedef struct Emitter Emitter;

typedef struct {
    int w_00;
    char pad_04[8];
    unsigned short flags_0C;
    unsigned char kind_0E;
    char pad_0F;
    Emitter *owner_10;
    int link_14;
    char pad_18[8];
    float length_20;
    float length_24;
    char pad_28[0xC];
    float scale_34;
    char pad_38[4];
    char slot_3C[0x54];
    unsigned char b_90;
    unsigned char state_91;
    char pad_92[2];
    unsigned char entry_94;
    char pad_95[3];
} Node;

struct Emitter {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 pos;
    char pad_40[5];
    unsigned char state_45;
    char pad_46[2];
    Instance *instance_48;
    char pad_4C[8];
    Resource *resource_54;
    Node *node_58;
    char pad_5C[8];
    unsigned int flags_64;
    unsigned int w_68;
};

typedef struct {
    float scale;
    float rest[3];
} Tuning;

extern Tuning D_00208D00[][4];
extern int D_002096F0;
extern void *memset(void *d, int c, unsigned n);
extern float sqrtf(float x);
extern float fabsf(float x);
extern int func_0270A8(void);
extern void func_087278(void *slot, int first, int second);
extern int func_089688(Instance *instance, void *slot);
extern void func_1632D0(int owner, Emitter *emitter, void (*callback)(Emitter *));
extern void func_16BE88(Emitter *emitter);
extern int func_162B10(int table, Emitter *emitter, unsigned char *entry);
extern unsigned char func_1627D0(int table, Emitter *emitter, unsigned char state, Vec4 *position, Vec4 *direction, void (*callback)(Emitter *, unsigned char), int busy);
extern void func_16BE58(void *instance);
extern void func_16BEA8(Emitter *emitter, unsigned char state);

static __inline__ void Normalize(Vec4 *v, float *length)
{
    float inverse;

    *length = sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    inverse = 1.0f / *length;
    v->x = v->x * inverse;
    v->y = v->y * inverse;
    v->z = v->z * inverse;
}

static __inline__ float GetScale(char *table)
{
    int offset;

    offset = func_0270A8() * sizeof(Tuning);
    offset += (D_002096F0 - 1) * sizeof(Tuning[4]);
    return *(float *)(table + offset);
}

static __inline__ void InitNode(Node *node, Emitter *emitter, int kind)
{
    memset(node, 0, sizeof(*node));
    node->kind_0E = kind;
    node->b_90 = 0xFF;
    node->owner_10 = emitter;
    node->link_14 = 0;
    node->w_00 = 0;
}

static __inline__ int IsSet(unsigned char flag)
{
    return flag;
}

int func_16A5F0(Emitter *emitter)
{
    Resource *resource;
    Node *node;
    int table;

    resource = emitter->resource_54;
    node = emitter->node_58;
    if (emitter->state_45 >= 6)
        return 0;
    if (resource->w_10 == 0)
        return 0;
    if (resource->w_2C == 0)
        return 0;
    if (emitter->state_45 == 1 && resource->w_14 == 0)
        return 0;
    InitNode(node, emitter, 2);
    node->state_91 = emitter->state_45;
    node->scale_34 = GetScale((char *)D_00208D00);
    if (emitter->state_45 == 2) {
        Normalize(&emitter->right, &node->length_20);
        Normalize(&emitter->up, &node->length_24);
        if (!IsSet(fabsf(node->length_24 - 1.0f) <= 0.00001f) || !IsSet(fabsf(node->length_24 - 1.0f) <= 0.00001f)) {
            func_087278(node->slot_3C, 0, 4);
            func_089688(emitter->instance_48, node->slot_3C);
            emitter->instance_48->update = func_16BE58;
        }
    }
    emitter->flags_64 |= 0x1000000;
    if (resource->owner_30 != 0)
        func_1632D0(resource->owner_30, emitter, func_16BE88);
    else
        func_16BE88(emitter);
    table = resource->table_34;
    if (table != 0) {
        if (func_162B10(table, emitter, &node->entry_94) == 0)
            node->entry_94 = func_1627D0(table, emitter, emitter->state_45, &emitter->pos, &emitter->forward, func_16BEA8, 0);
        else
            node->flags_0C |= 8;
    }
    emitter->w_68 = 0xFFFFFFFF;
    return 1;
}
