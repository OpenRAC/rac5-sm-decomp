/* RAC5 role
 * Symbol: func_16F588
 * Name: UpdateProximityFade
 * Kind: descriptive
 * Subsystem: Level logic
 * Confidence: medium
 * Behavior: Changes fade state according to proximity and updates the high colour byte.
 * Evidence: The distance test uses 2.25 and func_197EE0 converts the level.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x170938
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef unsigned char u8;

typedef struct {
    char pad0[4];
    void *link;
    float level;
} Info;

typedef struct {
    char pad0[0x38];
    int id;
} Node;

typedef struct {
    char pad0[0x10];
    Node *nodes[0x0B];
    int index;
    int key;
} Holder;

typedef struct {
    char pad0[0x30];
    float pos[3];
    char pad1[0x46 - 0x3C];
    u8 state;
    char pad2[0x58 - 0x47];
    Info *info;
    char pad3[0x64 - 0x5C];
    int flags;
    unsigned word68;
} Obj;

typedef struct {
    char pad0[0x30];
    float pos[3];
    char pad1[0xF8 - 0x3C];
    int ref;
} Target;

extern Holder *func_021D08(void *, int);
extern int func_0212B0(Target *, void *);
extern int func_197EE0(float);

int func_16F588(Obj *obj, Target *tgt)
{
    Info *info;
    Holder *h;
    float dx, dy, dz;
    float *a;
    float *b;
    float d2;
    float x;
    int near;
    int same;

    info = obj->info;
    a = obj->pos;
    b = tgt->pos;
    dx = b[0] - a[0];
    dy = b[1] - a[1];
    dz = b[2] - a[2];
    d2 = dx * dx + dy * dy + dz * dz;
    h = func_021D08(info->link, tgt->ref);
    near = func_0212B0(tgt, info->link);
    same = h->key == h->nodes[h->index]->id;
    if (!near || !same) {
        if (d2 < 2.25f)
            return 1;
    }
    if (obj->state == 3) {
        obj->flags &= ~0x40;
        if (near && d2 < 2.25f) {
            obj->state = 0;
            obj->flags |= 0x40;
        }
    } else if (obj->state == 2) {
        if (!near || 2.25f < d2)
            obj->state = 1;
    } else if (obj->state == 0) {
        info->level -= (17.0f * STEP);
        if (info->level < 96.0f) {
            info->level = 96.0f;
            obj->state = 2;
        } else if (!near || 2.25f < d2) {
            obj->state = 1;
        }
        obj->word68 = (func_197EE0(info->level) << 24) | (obj->word68 & 0xFFFFFF);
    } else if (obj->state == 1) {
        info->level += (17.0f * STEP);
        if (255.0f < info->level) {
            info->level = 255.0f;
            obj->state = 3;
            obj->flags &= ~0x40;
        } else if (near && d2 < 2.25f) {
            obj->state = 0;
        }
        obj->word68 = (func_197EE0(info->level) << 24) | (obj->word68 & 0xFFFFFF);
    }
    return 0;
}
