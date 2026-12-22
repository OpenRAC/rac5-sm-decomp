/* RAC5 role
 * Symbol: func_147FB8
 * Name: UpdateFadingSpikeBurst
 * Kind: descriptive
 * Subsystem: Effects / Burst
 * Confidence: medium
 * Behavior: In phase 0 raises the object's fade value by one third per call
 *   up to 1.0 and then enters the next phase; in later phases lowers it by one
 *   fifteenth per call and, once it reaches zero, releases the object through
 *   func_082F58 and returns. Otherwise it issues ten primitives at the
 *   object's position with sizes proportional to the fade value and two random
 *   angles between minus pi and pi.
 * Evidence: func_0A2850 receives the position, the second vector, the handle
 *   D_0021C14C, a packed color, two sizes scaled from the fade value and the
 *   two angles. The exact shape drawn by func_0A2850 is still unknown.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x147FB8; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x147FB8 */
typedef struct Obj {
    char pad0[0x20];
    float vel[4];
    float pos[4];
    char pad40[6];
    unsigned char phase;
    char pad47[0x29];
    float fade;
} Obj;

extern int D_0021C14C;
extern int rand(void);
extern void func_082F58(Obj *o, int a);
extern void func_0A2850(float *p, float *v, int a, unsigned c, float f0, float f1, float f2, float f3);

static inline unsigned char near_to(float a, float b)
{
    if (!(__builtin_fabsf(a - b) <= 9.999999747378752e-06f)) return 0;
    return 1;
}

static inline float RandRange(float lo, float hi)
{
    float range = hi - lo;

    return (float)rand() * 4.656612873077393e-10f * range + lo;
}

void func_147FB8(Obj *o)
{
    unsigned i;
    float t;
    float x;
    float y;
    float a;
    float b;

    if (o->phase == 0) {
        o->fade = o->fade + 0.3333333432674408f;
        if (o->fade > 1.0f) o->fade = 1.0f;
        if (near_to(o->fade, 1.0f)) {
            o->phase = o->phase + 1;
        }
    } else {
        o->fade = o->fade - 0.06666667014360428f;
        if (o->fade < 0.0f) o->fade = 0.0f;
        if (near_to(o->fade, 0.0f)) {
            func_082F58(o, 1);
            return;
        }
    }
    for (i = 0; i < 10; i++) {
        t = o->fade;
        x = t * 0.05000000074505806f;
        y = t * 0.30000001192092896f;
        a = RandRange(-3.1415927410125732f, 3.1415927410125732f);
        b = RandRange(-3.1415927410125732f, 3.1415927410125732f);
        func_0A2850(o->pos, o->vel, D_0021C14C, 0xFF22AADD, x, y, a, b);
    }
}
