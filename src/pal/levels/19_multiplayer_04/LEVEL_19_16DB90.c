/* RAC5 role
 * Symbol: func_16CCD8
 * Name: StepFallingPowerup
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Moves the pickup by 1/25 second of velocity and reduces vertical speed by
 *   0.392. If still active, corrects any overshoot at the landing height and enters state
 *   2 on landing.
 * Evidence: PowerupMod.update uses this in state 1. The height correction adds back the
 *   distance beyond the limit before func_16DA38.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x16EF40
 */
typedef struct {
    char pad00[0x44];
    float vel[3];
    float f50;
    char pad54[0xC];
    float f60;
} Rec;

typedef struct {
    char pad00[0x30];
    float pos[3];
    char pad3C[9];
    unsigned char b45;
    char pad46[0x12];
    Rec *rec;
} Obj;

static __inline__ void Add3(float *p, float *v)
{
    p[0] += v[0];
    p[1] += v[1];
    p[2] += v[2];
}

extern int func_18CEC8(Obj *o);
extern void func_16DA38(Obj *o);

void func_16CCD8(Obj *o)
{
    Rec *r;
    float v[3];
    float w[3];
    float d;
    float *vp;

    r = o->rec;
    vp = &r->vel[0];
    v[0] = r->vel[0] * (1.0f / 25.0f);
    v[1] = vp[1] * (1.0f / 25.0f);
    v[2] = vp[2] * (1.0f / 25.0f);
    r->f50 = r->f50 - v[1];
    Add3(o->pos, v);
    r->vel[1] = r->vel[1] + -0.392f;
    if (func_18CEC8(o) == 0) {
        if (r->f50 >= r->f60) {
            w[0] = 0.0f;
            w[2] = 0.0f;
            d = r->f50 - r->f60;
            o->pos[1] = o->pos[1] + d;
            o->b45 = 2;
            w[1] = d;
        }
        func_16DA38(o);
    }
}
