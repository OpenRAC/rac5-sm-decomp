/* RAC5 role
 * Symbol: func_031910
 * Name: ProjectMovement
 * Kind: inferred
 * Subsystem: Movement
 * Confidence: medium
 * Behavior: Projects a point after the incremented counter tests nonzero and
 *   returns a code based on two movement tests.
 * Evidence: The speed uses sqrtf and the branches call func_031A58 and
 *   func_031BA0. The return code names are unknown.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x031A20
 */


struct Obj031760 {
    char pad_00[0x1C];
    float f_1C;
    char pad_20[0x04];
    float f_24;
    unsigned char c_28;
    unsigned char c_29;
};
struct Src031760 {
    char pad_00[0x18];
    float f_18;
    float f_1C;
    float f_20;
};

extern float sqrtf(float x);

int func_031A58(struct Obj031760 *o, float *p, float *v, void *out);
int func_031BA0(int unused, float *v, struct Src031760 *r);

int func_031910(struct Obj031760 *o, float *p, float *q, struct Src031760 *r, void *out)
{
    float v[3];
    float s;

    o->c_28 = o->c_28 + 1;
    if (o->c_28 != 0) {
        o->c_28 = 0;
        s = sqrtf(r->f_20 * 2.0f / r->f_1C);
        v[0] = p[0] + q[0] * (s * r->f_18);
        v[1] = p[1] + q[1] * (s * r->f_18);
        v[2] = p[2] + q[2] * (s * r->f_18);
        if (func_031A58(o, p, v, out) != 0) {
            if (func_031BA0((int)o, v, r) != 0) {
                o->f_1C = r->f_18;
                o->f_24 = s * r->f_1C;
                o->c_29 = 2;
                return 3;
            }
            return 2;
        }
    }
    return 1;
}
