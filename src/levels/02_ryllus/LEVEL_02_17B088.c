/* RAC5 role
 * Symbol: func_17B088
 * Name: FindActorAtProjectile
 * Kind: descriptive
 * Subsystem: Weapons / Projectile flight
 * Confidence: high
 * Behavior: Returns the nearest actor within 0.2 units of a point that lies
 *   0.2 times the velocity behind the position of a projectile, or null.
 * Evidence: The position is read at 0x30 and the velocity at 0x10.
 *   func_01CB90 returns the nearest object around a point, here with the
 *   filters 0x129 and 0x101. The projectile update strikes the returned actor.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x17B088; one complete USA placement
 */

/* LEVEL_02.REL:0x17B088 */
extern void *func_01CB90(float scale, void *point, int a, int b, int c, int d);

static __inline__ void ScaleAdd(float *d, float *a, float *b, float s)
{
    d[0] = a[0] + b[0] * s;
    d[1] = a[1] + b[1] * s;
    d[2] = a[2] + b[2] * s;
}

void *func_17B088(char *o)
{
    float p[3];

    ScaleAdd(p, (float *)(o + 0x30), (float *)(o + 0x10), -0.20000000298023224f);
    return func_01CB90(0.20000000298023224f, p, 0x129, 0x101, 4, 1);
}
