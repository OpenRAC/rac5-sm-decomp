/* RAC5 role
 * Symbol: func_020F20
 * Name: SweepSphereAgainstWorld
 * Kind: descriptive
 * Subsystem: Collision / Swept queries
 * Confidence: medium
 * Behavior: Computes the bounds of a moving sphere from its position,
 *   velocity, acceleration, radius and time limit, and a plane from the same
 *   vectors. It then tests the motion against the collision grid at D_001F089C
 *   and against the object list, each test shortening the time limit. It
 *   returns whether either test hit and, if so, writes the remaining time
 *   through the first argument.
 * Evidence: func_118300 fills the two bound vectors, func_118110 builds a
 *   normal and distance from three vectors, func_111868 walks a grid and
 *   func_020CA0 walks an entry list with the same bounds. The two trailing
 *   integer arguments are only forwarded to func_020CA0; they look like
 *   include and exclude filters.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x020F20; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x020F20 */
extern int D_001F089C;

extern void func_118300(float *a0, float *a1, int a2, int a3, int a4, float radius, float duration);
extern void func_118110(float *a0, float *a1, int a2, int a3, int a4);
extern int func_111868(float *a0, int a1, float *a2, float *a3, int a4, int a5, int a6, float *a7, float *a8,
                       float *a9, int a10, float f12, float f13, float f14);
extern int func_020CA0(float *a0, int a1, float *a2, int a3, int a4, int a5, float f12, float *a6, float *a7, float *a8,
                       int a9, int a10, float f13, float f14);

int func_020F20(float *out, int a1, float *a2, int a3, int a4, int a5, int a6, int a7, float f1, float t)
{
    float m0[4];
    float m1[4];
    float m2[4];
    float u;
    int hit;

    func_118300(m0, m1, a3, a4, a5, f1, t);
    func_118110(m2, &u, a3, a4, a5);
    hit = func_111868(&t, a1, a2, a2 + 3, a3, a4, a5, m0, m1, m2, D_001F089C, f1, t, u);
    if (func_020CA0(&t, a1, a2, a3, a4, a5, f1, m0, m1, m2, a6, a7, t, u)) {
        hit = 1;
    }
    if (hit) {
        *out = t;
    }
    return hit;
}
