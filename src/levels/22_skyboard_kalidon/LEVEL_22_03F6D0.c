/* RAC5 role
 * Symbol: func_03F6D0
 * Name: ProbeGround
 * Kind: descriptive
 * Subsystem: Player / Ground
 * Confidence: high
 * Behavior: Probes the ground below a character from its position plus a
 *   lift that depends on its size and the given scale. On a hit it stores the
 *   drop, the ground position and the contact record, writes the height to use
 *   and optionally the normal, and remembers a surface of kind 2 with its
 *   height. It returns 5 or 0 when the ground lies within reach (5 for contact
 *   flag 1), 6 for contact flag 2 and 1 otherwise. Without a hit it keeps the
 *   current height, lowered by 100 when func_03F530 found nothing, and returns
 *   1.
 * Evidence: func_01BED0 is the probe with the contact record at 0x350,
 *   func_03F530 is the fallback that lowers the height, and func_0EB1F0 turns
 *   a material name from D_0016B830 into the key compared with the table
 *   D_00165D84. The status values 4 and 3 and the flag bits 32 and 53 at 0x960
 *   are not explained.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x03F6D0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x03F6D0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x34];
    float height_34;
} Surface;

typedef struct {
    Vec3 normal_00;
    unsigned short flags_0C;
    unsigned short material_0E;
    Surface *surface_10;
    int kind_14;
} Ground;

typedef struct {
    char pad_00[0x30];
    Vec3 pos_30;
    char pad_3C[0x2BC];
    float size_2F8;
    char pad_2FC[0x35];
    unsigned char grounded_331;
    char pad_332[2];
    Surface *surface_334;
    Surface *lastSurface_338;
    float surfaceHeight_33C;
    float drop_340;
    Vec3 groundPos_344;
    Ground ground_350;
    char pad_368[0x5F8];
    long flags_960;
} Player;

typedef struct {
    unsigned int name_00;
    char pad_04[0xC];
} Material;

extern Material *D_00165D84;
extern char D_0016B830[];
extern float D_00181304;

extern int func_01BED0(float depth, float *distance, Ground *ground, Vec3 *pos, int mask, int value);
extern int func_03F530(Player *p, float *height, float *water, unsigned int flags, int a);
extern unsigned int func_0EB1F0(char *name);

static __inline__ void CopyVec(Vec3 *out, Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ int IsNotLowered(int kind)
{
    return kind != 2;
}

int func_03F6D0(Player *p, float *height, float *water, int *status, Vec3 *normal, float reach, float scale)
{
    float lift = scale * p->size_2F8;
    Ground *ground;
    Vec3 from;
    float distance;
    float result;

    if (lift < 0.05f) {
        lift = 0.05f;
    }
    if (p->surface_334 != 0) {
        p->lastSurface_338 = p->surface_334;
    }
    p->surface_334 = 0;
    if (status != 0) {
        *status = 4;
    }
    ground = &p->ground_350;
    CopyVec(&from, &p->pos_30);
    from.y += lift;
    if ((unsigned char)func_01BED0(from.y - D_00181304, &distance, ground, &from, 0x78, 0)) {
        p->grounded_331 = 1;
        p->drop_340 = distance - lift;
        CopyVec(&p->groundPos_344, &p->pos_30);
        p->groundPos_344.y -= p->drop_340;
        result = from.y - distance;
        *height = result;
        if (normal != 0) {
            CopyVec(normal, &ground->normal_00);
        }
        if (D_00165D84[ground->material_0E].name_00 == func_0EB1F0(D_0016B830)) {
            p->flags_960 &= ~(1L << 32);
        }
        if (ground->flags_0C & 1) {
            if (!(distance - (lift + 0.0f) <= reach)) {
                return 1;
            }
            *height = from.y - distance + 0.0f;
            return 5;
        }
        if (ground->flags_0C & 2) {
            return 6;
        }
        if (status != 0) {
            if (ground->flags_0C & 4) {
                *status = 3;
            } else {
                *status = func_03F530(p, &result, water, ground->flags_0C, 0);
                *height = result;
            }
        }
        if (ground->kind_14 == 2) {
            p->surface_334 = ground->surface_10;
            p->surfaceHeight_33C = ground->surface_10->height_34;
        }
        if (distance - (lift + 0.0f) <= reach || (p->flags_960 & (1L << 53))) {
            *height = result + 0.0f;
        } else {
            return 1;
        }
    } else {
        p->grounded_331 = 0;
        *height = p->pos_30.y;
        if (status != 0) {
            *status = func_03F530(p, height, water, 0, 0);
            if (IsNotLowered(*status)) {
                *height -= 100.0f;
            }
        }
        return 1;
    }
    return 0;
}
