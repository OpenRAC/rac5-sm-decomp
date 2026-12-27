/* RAC5 role
 * Symbol: func_040FE0
 * Name: WillFallToGround
 * Kind: descriptive
 * Subsystem: Physics / Ground probe
 * Confidence: medium
 * Behavior: Probes below the object from 0.75 units above its position and
 *   takes the probed ground height, or 100 units below when nothing is hit. It
 *   then simulates six steps of falling with the object gravity, limiting the
 *   speed to -0.6 per step. It returns nonzero when the simulated height ends
 *   at or below the ground height.
 * Evidence: func_01BB98 is called with the raised position and a length
 *   based on D_00135D84, and its first output is subtracted from the raised
 *   height. The position at 0x30, the gravity at 0x120 and the vertical speed
 *   at 0x1B8 are only read. The exact meaning of the probe mask is not known.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x041078
 */

/* LEVEL_20.REL:0x041078 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Obj {
    char pad0[0x30];
    float x;
    float y;
    float z;
    char pad1[0x120 - 0x3C];
    float gravity;
    char pad2[0x1B8 - 0x124];
    float vy;
} Obj;

static __inline__ void Copy3(float *dst, float *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}

extern float D_00135D84;
extern int func_01BB98(float h, float *out, float *hit, float *pos, int mask, int flags);

int func_040FE0(Obj *o)
{
    float pos[4];
    float hit[8];
    float res[4];
    float ground;
    float y;
    float vel;
    unsigned int i;

    Copy3(pos, &o->x);
    pos[1] = pos[1] + 0.75f;
    if (func_01BB98(pos[1] - D_00135D84, res, hit, pos, 0x78, 0) & 0xFF) {
        ground = pos[1] - res[0];
    } else {
        ground = pos[1] - 100.0f;
    }
    y = o->y;
    vel = o->vy;
    for (i = 0; (float)i < (6.0000005f / STEP); i++) {
        vel = vel + o->gravity;
        if (vel < -(0.6f * STEP)) {
            vel = -(0.6f * STEP);
        }
        y = y + vel;
    }
    return y <= ground;
}
