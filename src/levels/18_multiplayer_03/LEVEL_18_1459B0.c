/* RAC5 role
 * Symbol: func_1459B0
 * Name: TestAndFlagTargetLine
 * Kind: descriptive
 * Subsystem: Collision / Line test
 * Confidence: medium
 * Behavior: Sets bit 3 in the flags of the lookup entry named by the info
 *   record, when the record has one. It then queries the collision helper
 *   along the normalized direction from the object to its target. When the
 *   query reports a contact the bit is cleared and 0 is returned; otherwise
 *   the bit stays set and 1 is returned.
 * Evidence: func_01E238 is the accepted mesh contact query and receives the
 *   direction length, a range of 100 and filter 0x68. The entry comes from
 *   D_001DE778 by row and index, with 0xFFFF meaning no entry. The meaning of
 *   bit 3 is not established.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x1459B0; one complete USA placement
 */

/* LEVEL_18.REL:0x1459B0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[8];
    unsigned short flags;
    char pad_0A[6];
} Entry;

typedef struct {
    char pad_00[0x64];
    Entry *entries;
} Row;

typedef struct {
    char pad_00[0x30];
    Vec3 pos;
} Body;

typedef struct {
    unsigned short index;
    char pad_02;
    unsigned char row;
    char pad_04[0x2C];
    Body *target;
} Info;

typedef struct {
    char pad_00[0x30];
    Vec3 pos;
    char pad_3C[0x1C];
    Info *info;
} Obj;

typedef struct {
    float normal[3];
    unsigned int surface;
    const void *object;
    int hit_kind;
} Contact;

extern Row D_001DE778[];
extern int func_01E238(float distance, float *output, Contact *contact, const float *origin, const float *direction,
                       unsigned int filter_mask, unsigned int filter_value, unsigned int reject_flags);
extern float sqrtf(float x);

static __inline__ float Normalize3(Vec3 *v)
{
    float len2;
    float len;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 2.384185791015625e-07f) {
        return 0.0f;
    }
    len = sqrtf(len2);
    inv = 1.0f / len;
    v->x *= inv;
    v->y *= inv;
    v->z *= inv;
    return len;
}

static __inline__ void Sub3(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

int func_1459B0(Obj *o, const float *origin)
{
    Info *info = o->info;
    Contact contact;
    Vec3 dir;
    float range[4];
    

    if (info->index != 0xFFFF) {
        ((Entry *)((char *)D_001DE778[info->row].entries + (info->index << 4)))->flags |= 8;
    }
    range[0] = 100.0f;
    Sub3(&dir, &info->target->pos, &o->pos);
    if (func_01E238(Normalize3(&dir), range, &contact, origin, (const float *)&dir, 0x68, 0, 0) == 0) {
        return 1;
    }
    if (info->index != 0xFFFF) {
        ((Entry *)((char *)D_001DE778[info->row].entries + (info->index << 4)))->flags &= 0xFFF7;
    }
    return 0;
}
