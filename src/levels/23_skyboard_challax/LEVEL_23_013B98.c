/* RAC5 role
 * Symbol: func_013B98
 * Name: FindGroundWithinReach
 * Kind: descriptive
 * Subsystem: World query / Ground probe
 * Confidence: high
 * Behavior: Casts down from the given point raised by h and, when something
 *   is hit, computes the ground height and stores it through the second
 *   argument if that pointer is set. It returns 1 when the ground is within h
 *   of the original height, and 0 when it is not, when nothing is hit, or when
 *   a hit record was requested and the hit flags have bit 0 set. With no hit
 *   it stores -1e30 as the height.
 * Evidence: func_01E968 returns the drop distance and a hit record for the
 *   raised point, with a depth limit derived from D_001FCB84. The third
 *   argument is only tested for null here, and the meaning of the two filter
 *   arguments is not established.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x013B98; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x013B98 */
struct Vec3 {
    float x, y, z;
};
struct Hit {
    char pad00[0xC];
    unsigned short flags;
    char pad0E[0x12];
};
extern float D_001FCB84;
extern int func_01E968(float *drop, struct Hit *hit, struct Vec3 *from, int mask, int value, float depth);

static __inline__ unsigned char IsZero(float d)
{
    if (!(d <= 9.99999974737875e-06f))
        return 0;
    return 1;
}

long long func_013B98(struct Vec3 *p, float *outY, struct Hit *outHit, int mask, int value, float h)
{
    struct Vec3 v;
    struct Hit hit;
    float drop;
    float d;

    v.x = p->x;
    v.y = p->y + h;
    v.z = p->z;
    if ((unsigned char)func_01E968(&drop, &hit, &v, mask, value, v.y - D_001FCB84)) {
        v.y = v.y - drop;
        if (outY)
            *outY = v.y;
        if (outHit && (hit.flags & 1))
            return 0;
        d = __builtin_fabsf(v.y - p->y);
        if (d <= h || IsZero(d))
            return 1;
        return 0;
    }
    if (outY)
        *outY = -1e30f;
    return 0;
}
