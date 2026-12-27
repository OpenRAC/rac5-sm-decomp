/* RAC5 role
 * Symbol: func_00049DD0
 * Name: AdvanceTimedPose
 * Kind: descriptive
 * Subsystem: Hero / Animation
 * Confidence: high
 * Behavior: Turn toward the target during pose 0x52. When it ends, hold pose 0x53 for 50
 *   ticks before starting 0x54. Request state zero when the last pose ends.
 * Evidence: TurnHeadingToTarget uses the copied direction. func_0766B0 tests playback and
 *   func_04A168 sets the pose with a 0.15 blend. The action is unidentified.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x049F18
 */
typedef struct { float x, y, z; } Vec3;

typedef struct {
    unsigned char p0[0x102];
    short f102;
    unsigned char p1[0x210 - 0x104];
    Vec3 vec;
    unsigned char p2[0x240 - 0x21C];
    int f240;
    unsigned char p3[0x26C - 0x244];
    float f26c;
    unsigned char p4[0x36C - 0x270];
    int state;
    unsigned char p5[0x59C - 0x370];
    void *obj;
    unsigned char p6[0x974 - 0x5A0];
    Vec3 src;
    unsigned char p7[0x988 - 0x980];
    int counter;
} Level;

extern void func_03E0B0(void *s, int a);
extern float func_076688(void *o);
extern void func_045070(void *s);
extern int func_0766B0(void *o, int a);
extern int func_04A168(void *s, int a, int b, int c, float f1, float f2);

void func_00049DD0(Level *s) {
    Vec3 *d;
    Vec3 *q;
    int r;
    func_03E0B0(s, 1);
    if (s->state == 0x52) {
        func_076688(s->obj);
        d = &s->vec;
        q = &s->src;
        d->x = q->x;
        d->y = q->y;
        d->z = q->z;
        s->f240 = 0;
        s->f26c = 1.0f;
        func_045070(s);
        r = func_0766B0(s->obj, 0);
        if (r == 0)
            return;
        s->counter = 50;
        func_04A168(s, 0x53, 0, 1, 0.15f, 0.0f);
    } else if (s->state == 0x53) {
        s->counter--;
        if (s->counter != 0)
            return;
        func_04A168(s, 0x54, 0, 1, 0.15f, 0.0f);
    } else {
        if (func_0766B0(s->obj, 0) != 0)
            s->f102 = 0;
    }
}
