/* RAC5 role
 * Symbol: func_193D68
 * Name: EmitParticleWithRandomHeading
 * Kind: descriptive
 * Subsystem: Particles / Emission
 * Confidence: high
 * Behavior: Emits one particle at the X and Z of a position and the height
 *   of its owner. Stores the owner and the sine and cosine of a random
 *   heading.
 * Evidence: func_0973B0 is this module's PAR_Emit. rand is scaled to an
 *   angle from -pi to pi, and the sine takes the sign of the angle. The record
 *   is written only when the emitter reports one.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x193D68; one complete USA placement
 */

/* LEVEL_03.REL:0x193D68 */
typedef struct Rec {
    float x, y, z;
    float sn;
    float cs;
    void *owner;
} Rec;
typedef struct Own {
    char pad[0x34];
    float y;
} Own;
extern Rec *func_0973B0(int *out, void *a, int b);
extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);

static __inline__ void Set3(Rec *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

void func_193D68(void *a, Own *owner, float *pos)
{
    int res[4];
    Rec *r;
    float ang;
    float c;
    float s;
    float k;

    r = func_0973B0(res, a, 1);
    if (res[0] != 0) {
        k = 6.2831854820251465f;
        r->owner = owner;
        ang = (float)rand() * 4.656612873077393e-10f * k + -3.1415927410125732f;
        c = cosf(ang);
        s = sqrtf(1.0f - c * c);
        if (ang < 0.0f) {
            s = -s;
        }
        r->sn = s;
        r->cs = c;
        Set3(r, pos[0], owner->y, pos[2]);
    }
}
