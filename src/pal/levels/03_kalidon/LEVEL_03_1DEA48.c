/* RAC5 role
 * Symbol: func_1DEA48
 * Name: MoveRaisedBody
 * Kind: descriptive
 * Subsystem: Actors / Movement
 * Confidence: high
 * Behavior: Turns along the scaled horizontal direction and tests motion at the
 *   supplied height. Restores the height offset and returns the motion result, or one
 *   below Y of -10.
 * Evidence: The probe uses mask 0x38 and a step factor near 0.0384. Only the three
 *   position components are copied back.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x1DFFD0
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

struct Head;

typedef struct {
    float f00;
    float f04;
    float f08;
    char pad0C[4];
    float f10;
    float f14;
    float f18;
} Obj;

typedef struct {
    char pad00[0x30];
    float x;
    float y;
    float z;
} Body;

extern float D_00244F70;
extern void func_013898(struct Head *h, float *vx, float *vz, float *target, float *k);
extern int func_013F20(Vec4 *o, Vec4 *v, int a2, int a3, float dy);

static __inline__ void Copy3(float *d, float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

int func_1DEA48(Obj *o, Body *b, float dy)
{
    Vec4 dir;
    Vec4 pos;
    int r;

    dir.x = o->f00 * o->f18;
    dir.y = 0.0f;
    dir.z = o->f08 * o->f18;
    func_013898((struct Head *)b, &o->f10, &o->f14, &dir.x, &D_00244F70);
    Copy3(&pos.x, &b->x);
    pos.y = pos.y + dy;
    pos.w = dy;
    r = func_013F20(&pos, (Vec4 *)o, 0x38, 0, (0.026666671f * STEP * STEP));
    pos.y = pos.y - dy;
    Copy3(&b->x, &pos.x);
    if (b->y < -10.0f) {
        return 1;
    }
    return r;
}
