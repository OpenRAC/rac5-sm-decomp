/* RAC5 role
 * Symbol: func_203D68
 * Name: RedirectHeldMotion
 * Kind: inferred
 * Subsystem: Characters / Motion
 * Confidence: low
 * Behavior: Takes the travel direction from the facing of the object when
 *   the given owner is its current owner, else the unit horizontal direction
 *   to the target, or the facing when the target is too close. Resets three
 *   state words, stores a turn vector opposite to the direction and starts
 *   motion 5, then sets the playback rate from the length of the animation
 *   divided by the given time. Without an owner, or when the owner has flag
 *   bits 6, it resends the state of the two linked objects and drops the
 *   owner; otherwise it passes a tenth of the direction to a move call.
 * Evidence: func_084C98 starts an animation entry, func_0379C8 calls a
 *   virtual method on an owner and clears it, and func_168D58 receives each
 *   linked object with its own state byte. The class and the meaning of the
 *   linked objects are not identified. The caller passes a data address as
 *   fourth argument that this function does not read.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x2052B0
 */

/* LEVEL_08.REL:0x2052B0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Vec3 { float x; float y; float z; } Vec3;
typedef struct Held { char pad_00[0x45]; unsigned char state; } Held;
typedef struct Owner { char pad_00[0x64]; unsigned int flags; } Owner;
typedef struct Data {
    Owner *owner;
    Held *left;
    Held *right;
    char pad_0C[0xA8];
    int wB4;
    char pad_B8[8];
    float fC0;
    float fC4;
    float fC8;
    char pad_CC[0x1C];
    Vec3 dir;
    char pad_F4[4];
    int wF8;
    int wFC;
    char pad_100[0xC];
    unsigned char b10C;
} Data;
typedef struct Node { char pad_00[0x28]; float v28; } Node;
typedef struct Link { char pad_00[4]; Node *node; } Link;
typedef struct Slot { char pad_00[8]; float speed; char pad_0C[0xC]; Link *link; } Slot;
typedef struct Self {
    char pad_00[0x20];
    Vec3 fwd;
    char pad_2C[4];
    Vec3 pos;
    char pad_3C[0xC];
    Slot *slot;
    char pad_4C[0xC];
    Data *data;
} Self;

extern void func_084C98(Self *s, int a, int b, int c, float f0, float f1);
extern void func_168D58(Held *h, unsigned char kind, int flag);
extern void func_0379C8(char *a0, int a1, float f);
extern float sqrtf(float);

static __inline__ void Copy(Vec3 *d, Vec3 *a)
{
    d->x = a->x;
    d->y = a->y;
    d->z = a->z;
}

static __inline__ void Scale(Vec3 *d, Vec3 *a, float k)
{
    d->x = a->x * k;
    d->y = a->y * k;
    d->z = a->z * k;
}

static __inline__ void SubXZ(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->x - b->x;
    d->z = a->z - b->z;
}

static __inline__ void NormXZ(Vec3 *d, Vec3 *def)
{
    float len2;
    float inv;

    len2 = d->x * d->x + d->z * d->z;
    if (len2 < 2.384185791015625e-07f) {
        d->x = def->x;
        d->z = def->z;
    } else {
        inv = 1.0f / sqrtf(len2);
        d->x = inv * d->x;
        d->z = inv * d->z;
    }
}

static __inline__ void Turn(Data *data, Vec3 *dir)
{
    data->fC4 = -dir->x;
    data->fC8 = -dir->z;
}

static __inline__ void Drop(Data *data)
{
    func_168D58(data->left, data->left->state, 1);
    func_168D58(data->right, data->right->state, 1);
}

void func_203D68(Self *self, Owner *tag, Vec3 *target, char *unusedTable, float div)
{
    Data *data;
    Vec3 v;

    data = self->data;
    if (tag == data->owner) {
        Copy(&data->dir, &self->fwd);
    } else {
        SubXZ(&data->dir, target, &self->pos);
        NormXZ(&data->dir, &self->fwd);
    }
        data->wF8 = 0;
    data->wFC = 0;
    data->wB4 = 0;
    Turn(data, &data->dir);
    data->fC0 = (0.1666666716337204f * STEP);
    data->b10C = 5;
    func_084C98(self, 5, 0, 1, 0.15000000596046448f, 0.0f);
    self->slot->speed = self->slot->link->node->v28 / div;
    if (data->owner != 0) {
        if (data->owner->flags & 6) {
            data->owner = 0;
            Drop(data);
        } else {
            Scale(&v, &data->dir, 0.12f);
            func_0379C8((char *)self, (int)&v, 0.0f);
        }
    } else {
        Drop(data);
    }
}
