/* RAC5 role
 * Symbol: func_134040
 * Name: AirboardTrigger_Activate
 * Kind: descriptive
 * Subsystem: Air race / Triggers
 * Confidence: high
 * Behavior: Turns the stored resource offsets of the block into addresses
 *   and returns 0 when the volume resource is missing or is not of kind 2, or
 *   when the second required resource is missing or not loaded; optional
 *   offsets are rebased when present. On success it fills the claim record
 *   (handle 0xFFFF, mode 2, owner), computes the two opposite corners of the
 *   volume from the position and three axes, clears the triggered word and
 *   returns 1. The corners are not stored anywhere.
 * Evidence: The body is the activate slot of AirboardTrigger, and offsets
 *   are rebased with the global D_001DA194 as in the other activation routines
 *   of this level. The meaning of resource kind 2 and of the claim record is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x134040; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x134040 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x14];
    unsigned short kind;
    char pad_16[0x2A];
    int loaded;
} Resource;

typedef struct {
    int optional[8];
    char pad_20[0x08];
    int volume;
    int required;
    int triggered;
} Block;

typedef struct {
    unsigned short handle;
    unsigned char mode;
    char pad_03;
    void *owner;
} Claim;

typedef struct {
    Vec3 axis_x;
    float pad_0C;
    Vec3 axis_y;
    float pad_1C;
    Vec3 axis_z;
    float pad_2C;
    Vec3 pos;
    char pad_3C[0x18];
    Block *block;
    Claim *claim;
} Obj;

extern int D_001DA194;

static __inline__ void Copy3(Vec3 *dst, Vec3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void Sub3(Vec3 *dst, Vec3 *src)
{
    dst->x -= src->x;
    dst->y -= src->y;
    dst->z -= src->z;
}

static __inline__ void Add3(Vec3 *dst, Vec3 *src)
{
    dst->x += src->x;
    dst->y += src->y;
    dst->z += src->z;
}

static __inline__ int Rebase(int *slot)
{
    int offset = *slot;

    if (offset != 0) {
        *slot = D_001DA194 + offset;
        return 1;
    }
    return 0;
}

static __inline__ int RebaseLoaded(int *slot)
{
    int offset = *slot;
    Resource *resource;

    if (offset == 0) {
        return 0;
    }
    resource = (Resource *)(D_001DA194 + offset);
    if (resource->loaded == 0) {
        *slot = 0;
        return 0;
    }
    *slot = (int)resource;
    return 1;
}

int func_134040(Obj *obj)
{
    Block *block = obj->block;
    Claim *claim;
    Vec3 low;
    Vec3 high;
    int i;

    if (block->volume == 0) {
        return 0;
    }
    block->volume = D_001DA194 + block->volume;
    if (((Resource *)block->volume)->kind != 2) {
        return 0;
    }
    for (i = 0; i < 8; i++) {
        if (block->optional[i] != 0 && !Rebase(&block->optional[i])) {
            return 0;
        }
    }
    if (!RebaseLoaded(&block->required)) {
        return 0;
    }
    claim = obj->claim;
    claim->handle = 0xFFFF;
    claim->mode = 2;
    claim->owner = obj;
    Copy3(&low, &obj->pos);
    Sub3(&low, &obj->axis_z);
    Sub3(&low, &obj->axis_y);
    Sub3(&low, &obj->axis_x);
    Copy3(&high, &obj->pos);
    Add3(&high, &obj->axis_z);
    Add3(&high, &obj->axis_x);
    Add3(&high, &obj->axis_y);
    block->triggered = 0;
    return 1;
}
