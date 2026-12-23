/* RAC5 role
 * Symbol: func_036A70
 * Name: PushPlayer
 * Kind: descriptive
 * Subsystem: Multiplayer / Player
 * Confidence: medium
 * Behavior: Pushes a player: stores twice the given vector as his push
 *   velocity and enters state 63.
 * Evidence: func_039A38 applies the state requested at 0x102.
 *   LEVEL_16:0x158D60 calls it with a direction built from the axes of an
 *   object, and then plays a sound. That the vector at 0x1B4 is a velocity is
 *   taken from the state function at LEVEL_16:0x03E150.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x036A70; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x036A70 */
struct Dst14 {
    char pad0[0x102];
    short h102;
    char pad1[0x1B4 - 0x104];
    float f1B4;
    float f1B8;
    float f1BC;
};

struct Src14 {
    float x;
    float y;
    float z;
};

void func_039A38(struct Dst14 *a0);

static __inline__ void vec3_double(float *d, struct Src14 *s)
{
    d[0] = s->x + s->x;
    d[1] = s->y + s->y;
    d[2] = s->z + s->z;
}

static __inline__ void vec3_copy(float *d, float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

void func_036A70(struct Dst14 *a0, struct Src14 *a1)
{
    float t[3];

    vec3_double(t, a1);
    vec3_copy(&a0->f1B4, t);
    a0->h102 = 63;
    func_039A38(a0);
}
