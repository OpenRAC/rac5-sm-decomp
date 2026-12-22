/* RAC5 role
 * Symbol: func_15CC50
 * Name: ResetHill
 * Kind: inferred
 * Subsystem: Multiplayer / Objects
 * Confidence: medium
 * Behavior: Resets an object of the multiplayer levels: its health becomes
 *   200, its mode and one flag bit are cleared and its collision flags are
 *   written again. It then keeps the player out of a sphere of radius 2.5
 *   around the object, and does the same with all instances of one moby class.
 *   Which class is moved and how much larger its radius is depends on the
 *   level number (16 to 19).
 * Evidence: The field at 0x38 of the state is set to 200.0 and the flag word
 *   is stored in the table D_001CF6F8. func_049410 is the function that pushes
 *   the object D_001D5390 out of a sphere, and D_001C3920 is compared with 16
 *   to 19 before a search for one of four class hashes. The name is only a
 *   guess from the reset and the push.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x15CC50; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x15CC50 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    int pad00[3];
    int w0C;
    int w10;
    int w14;
    char pad18[0x1C];
} Rec;

typedef struct {
    char pad00[4];
    Rec *recs;
    char pad08[0x37];
    unsigned char b3F;
} Table;

typedef struct {
    unsigned short slot;
    char pad02;
    unsigned char set;
} Handle;

typedef struct {
    char pad00[0x28];
    int f28;
    int pad2C;
    Handle handle;
    char pad34[4];
    float health;
} State;

typedef struct {
    char pad00[0x30];
    Vec4 pos;
    Table *table;
    unsigned char idx;
    unsigned char mode;
    char pad46[0x12];
    State *state;
    char pad5C[8];
    int flags;
    char pad68[0x18];
} Moby;

typedef struct {
    char pad00[0xC];
    Moby *mobys;
    char pad10[0x14];
    unsigned int hash;
    char pad28[8];
    unsigned int count;
    char pad34[0x10];
} MobyClass;

typedef struct {
    char pad00[0x34];
    MobyClass *classes;
    unsigned int classCount;
} World;

typedef struct {
    int pad00[2];
    short flags;
    short pad0A[3];
} Entry;

typedef struct {
    char pad00[0x64];
    Entry *entries;
} Set;

extern Set D_001CF6F8[];
extern char D_001D5390[];
extern int D_001C3920;
extern World *D_001A7EA0;

extern float sqrtf(float x);
extern void func_049410(void *self, Vec4 *point, float radius);

static __inline__ unsigned int BuildFlags(Moby *moby)
{
    Rec *rec = &moby->table->recs[moby->idx];
    unsigned int base = moby->flags & 0x1420;
    unsigned int plain = base | 1;
    unsigned int flags = base | 0x81;

    if (rec->w0C == 0)
        flags = plain;
    if (rec->w10 != 0)
        flags |= 0x100;
    if (rec->w14 != 0)
        flags |= 0x200;
    if (moby->table->b3F == 1)
        flags |= 0x800;
    if (((unsigned int)moby->flags >> 3) & 1)
        flags |= 0x400;
    return flags;
}

static __inline__ void Copy4(Vec4 *out, Vec4 *p)
{
    out->x = p->x;
    out->y = p->y;
    out->z = p->z;
    out->w = p->w;
}

static __inline__ void SetFlags(Handle *handle, unsigned int flags)
{
    if (handle->slot != 0xFFFF) {
        Entry *entry = &D_001CF6F8[handle->set].entries[handle->slot];

        entry->flags = flags;
    }
}

static __inline__ MobyClass *FindClass(unsigned int hash)
{
    unsigned int i;

    for (i = 0; i < D_001A7EA0->classCount; i++) {
        if (D_001A7EA0->classes[i].hash == hash)
            return &D_001A7EA0->classes[i];
    }
    return 0;
}

static __inline__ unsigned char PushOut(Vec4 *pos, Vec4 *center, float radius)
{
    float px = pos->x;
    float py = pos->y;
    float pz = pos->z;
    float cx = center->x;
    float cy = center->y;
    float cz = center->z;
    float dx = px - cx;
    float dy = py - cy;
    float dz = pz - cz;
    float square = dx * dx + dy * dy + dz * dz;
    float y;

    if (radius * radius <= square)
        return 0;
    if (square < 1.0000001e-06f) {
        y = pos->y + radius;
    } else {
        float scale = radius * (1.0f / sqrtf(square));

        y = cy + dy * scale;
        pos->x = cx + dx * scale;
        pos->z = cz + dz * scale;
    }
    pos->y = y;
    return 1;
}

void func_15CC50(Moby *moby)
{
    State *state = moby->state;
    Vec4 center;
    MobyClass *found;
    float radius;
    Moby *other;
    Moby *end;

    moby->mode = 0;
    moby->flags &= ~0x20;
    state->health = 200.0f;
    state->f28 = 0;
    SetFlags(&state->handle, BuildFlags(moby));
    Copy4(&center, &moby->pos);
    center.y += -0.30000001192092896f;
    func_049410(D_001D5390, &center, 2.5f);
    found = 0;
    if (D_001C3920 == 16) {
        found = FindClass(0x4384E09E);
        radius = 0.4000000059604645f;
    } else if (D_001C3920 == 17) {
        found = FindClass(0xC9B607EE);
        radius = 0.5f;
    } else if (D_001C3920 == 18) {
        found = FindClass(0x30F6A9B1);
        radius = 1.7999999523162842f;
    } else if (D_001C3920 == 19) {
        found = FindClass(0x653D696A);
        radius = 1.0f;
    } else {
        radius = 0.0f;
    }
    other = found->mobys;
    end = other + found->count;
    for (; other != end; other++)
        PushOut(&other->pos, &center, radius + 2.5f);
}
