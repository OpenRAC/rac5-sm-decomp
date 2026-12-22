/* RAC5 role
 * Symbol: SpiralSphere_Start__FP12Spiral_GroupPC4VEC3T1UifT1i
 * Name: SpiralSphere_Start
 * Kind: recovered
 * Subsystem: Particles / Spirals
 * Confidence: high
 * Behavior: Creates a particle group for a spiral around a sphere, stores its
 *   end points, color, size and closed flag, and emits 32 joints at even steps
 *   from 0, or 64 when the spiral is closed.
 * Evidence: The boot symbol table names this address.
 *   Spiral_CreateGroup__FP12Spiral_Groupi and
 *   Spiral_EmitJoint__FP12Spiral_GroupPC12Spiral_Pointb build the group. The
 *   difference of the end points is computed but not used, as in the original.
 * Scope: SCUS_976.15, BOOT 0x01E76268, one placement
 */

/* USA boot 0x01E76268, 364 bytes. Field names are descriptive. The retail code
 * also computes and stores the unused difference.
 */
typedef struct { float x, y, z; } VEC3;
typedef struct { float t; } Spiral_Point;
typedef struct {
    char pad0[0x14];
    const VEC3 *from;
    const VEC3 *to;
    int f1C;
    float f20;
    float f24;
    unsigned int f28;
    const VEC3 *f2C;
    char pad30[4];
    int f34;
} Spiral_Group;
extern int gShrinkBeamHandle;
extern void Spiral_CreateGroup__FP12Spiral_Groupi(Spiral_Group *g, int count);
extern void Spiral_EmitJoint__FP12Spiral_GroupPC12Spiral_Pointb(Spiral_Group *g, const Spiral_Point *p, int flag);

void SpiralSphere_Start__FP12Spiral_GroupPC4VEC3T1UifT1i(Spiral_Group *g, const VEC3 *from, const VEC3 *to, unsigned int c, float f, const VEC3 *v, int closed)
{
    VEC3 d;
    Spiral_Point p;
    int n;
    int i;

    Spiral_CreateGroup__FP12Spiral_Groupi(g, gShrinkBeamHandle);
    n = 32;
    if (closed)
        n = 64;
    g->f28 = c;
    g->f20 = 3.14159265f;
    g->f24 = f;
    g->f2C = v;
    g->from = from;
    g->to = to;
    g->f1C = 0;
    g->f34 = closed;
    d.x = to->x - from->x;
    d.y = to->y - from->y;
    d.z = to->z - from->z;
    for (i = 0; i < n; i++) {
        p.t = closed ? (float)i / ((float)n - 1.0f) : (float)i / (float)n;
        Spiral_EmitJoint__FP12Spiral_GroupPC12Spiral_Pointb(g, &p, 0);
    }
}
