/* RAC5 role
 * Symbol: func_1B7D10
 * Name: SweepObjectAlongDirection
 * Kind: descriptive
 * Subsystem: Collision / Moving object
 * Confidence: medium
 * Behavior: Sweeps from the object's position along a direction for a given
 *   distance with func_021C68 and fills a hit record. When something is hit,
 *   and it is not the object itself or the second object given, it stores the
 *   hit point in the record and returns 1. Otherwise it moves the object by
 *   the full distance and returns 0.
 * Evidence: The hit point and the new position are both start plus direction
 *   times a distance, taken from the hit record or from the argument. The
 *   owner check applies only when the hit kind at 0x14 is 2.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1B7D10; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x1B7D10 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x10];
    void *owner_10;
    int kind_14;
    Vec3 pt_18;
    float f_24;
} Rec;

typedef struct {
    char pad_00[0x30];
    Vec3 pos_30;
} Self;

extern int func_021C68(float *distance, Rec *rec, Vec3 *origin, Vec3 *dir, int flags, float range, int filter, int ignored);

static __inline__ void VecCopy(Vec3 *d, Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void VecMadd(Vec3 *d, Vec3 *a, Vec3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

int func_1B7D10(Self *self, Rec *rec, Vec3 *dir, float k, Self *other)
{
    Vec3 loc;
    unsigned char ok;

    rec->kind_14 = 0;
    VecCopy(&loc, &self->pos_30);
    ok = func_021C68(&rec->f_24, rec, &loc, dir, 0x28, k, 0, 0);
    if (ok != 0 && (rec->kind_14 != 2 || (rec->owner_10 != self && rec->owner_10 != other))) {
        VecMadd(&rec->pt_18, &loc, dir, rec->f_24);
        return 1;
    }
    VecMadd(&self->pos_30, &loc, dir, k);
    return 0;
}
