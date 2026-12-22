/* RAC5 role
 * Symbol: func_157968
 * Name: PlaceWaitingObjectOnPath
 * Kind: descriptive
 * Subsystem: Actors / Path followers
 * Confidence: medium
 * Behavior: Looks for the first slot whose state is 1. It puts that slot's
 *   object at the first point of the path, changes the slot state to 2, and
 *   turns the object toward the second point: forward, right and up vectors
 *   are rebuilt with the reference axis D_00230D88. It then clears bit 0x20 of
 *   the object's flags and sets the slot's second byte to 0. It does nothing
 *   when there is no path.
 * Evidence: The path pointer, the slot arrays and the count are read
 *   directly from the record of the owner. The cross products and
 *   normalisations follow the usual right, up and forward order. The meaning
 *   of the slot states and of flag 0x20 is not established.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x157968; one complete USA placement
 */

/* LEVEL_03.REL:0x157968 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 v;
    float w;
} Row;

typedef struct {
    Row right;
    Row up;
    Row forward;
    Row position;
    char pad_40[0x24];
    int flags;
} Object;

typedef struct {
    int count;
    Row *points;
} Path;

typedef struct {
    Path *path;
    char pad_04[0x1C];
    Object *objects[26];
    unsigned char state[12];
    unsigned char extra[16];
    unsigned char count;
} SlotSet;

typedef struct {
    char pad_00[0x54];
    SlotSet *set;
} Owner;

extern Vec3 D_00230D88;
extern float sqrtf(float x);

static __inline__ void Copy(Vec3 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ unsigned char Normalize(Vec3 *v)
{
    float length = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (length < 2.3841858e-07f)
        return 0;
    scale = 1.0f / sqrtf(length);
    v->x = v->x * scale;
    v->y = v->y * scale;
    v->z = v->z * scale;
    return 1;
}

static __inline__ void Orient(Object *o, const Vec3 *up)
{
    Normalize(&o->forward.v);
    o->forward.w = 0.0f;
    Cross(&o->right.v, up, &o->forward.v);
    o->right.w = 0.0f;
    Normalize(&o->right.v);
    Cross(&o->up.v, &o->forward.v, &o->right.v);
    o->up.w = 0.0f;
}

void func_157968(Owner *owner)
{
    SlotSet *set = owner->set;
    Object *o;
    unsigned int i;

    if (set->path == 0)
        return;
    for (i = 0; i < set->count; i++) {
        o = set->objects[i];
        if (set->state[i] == 1) {
            Copy(&o->position.v, &set->path->points[0].v);
            set->state[i] = 2;
            Sub(&o->forward.v, &set->path->points[1].v, &o->position.v);
            Orient(o, &D_00230D88);
            o->flags &= ~0x20;
            set->extra[i] = 0;
            break;
        }
    }
}
