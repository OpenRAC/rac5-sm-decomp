/* RAC5 role
 * Symbol: func_1830D8
 * Name: EmitParticleWithTwoVectors
 * Kind: descriptive
 * Subsystem: Particles / Emission
 * Confidence: high
 * Behavior: Emits one particle with two supplied vectors, a supplied scale
 *   and a lifetime value of 90. Stores the sine and cosine of a random angle.
 * Evidence: func_090338 is this module's PAR_Emit. rand is scaled to an
 *   angle that is wrapped to -pi..pi, and the sine takes the sign of the
 *   angle. The fields named scale and lifetime follow the values only and need
 *   the particle's update code.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x1830D8; one complete USA placement
 */

/* LEVEL_06.REL:0x1830D8 */
struct Vec3 {
    float x;
    float y;
    float z;
};

struct Fx {
    unsigned int w_00;
    struct Vec3 v_04;
    struct Vec3 v_10;
    float f_1C;
    float f_20;
    float f_24;
    float f_28;
};

extern float floorf(float x);
extern float cosf(float x);
extern float sqrtf(float x);
extern int rand(void);
extern struct Fx *func_090338(int *out, int a, int b);

void func_1830D8(int kind, struct Vec3 *a, struct Vec3 *b, float f)
{
    int found;
    struct Fx *fx;
    float ang;
    float r;
    float c;
    float s;

    fx = func_090338(&found, kind, 1);
    if (found != 0) {
        fx->f_1C = f;
        fx->w_00 = 0xFFFFFFCC;
        fx->v_04 = *a;
        fx->v_10 = *b;
        fx->f_28 = 90.0f;
        r = (float)rand();
        r = r * 4.656612873077393e-10f;
        r = r * 6.2831854820251465f;
        r = r + -3.1415927410125732f;
        ang = r - floorf(r * 0.15915493667125702f + 0.5f) * 6.2831854820251465f;
        c = cosf(ang);
        s = sqrtf(1.0f - c * c);
        if (ang < 0.0f) {
            s = -s;
        }
        fx->f_20 = s;
        fx->f_24 = c;
    }
}
