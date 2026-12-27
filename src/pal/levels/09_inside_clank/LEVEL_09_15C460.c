/* RAC5 role
 * Symbol: func_15C460
 * Name: SpawnElectroBallParticle
 * Kind: descriptive
 * Subsystem: Particles / Emission
 * Confidence: high
 * Behavior: Reserves a slot and returns its handle. If available, launches a particle
 *   in a random direction at the supplied speed, starting one velocity step from the
 *   origin with life seven.
 * Evidence: func_15BF00 updates the ElectroBall. A random height and angle give a unit
 *   vector and func_06AAD8 connects the origin to the new point.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x15D790
 */
extern float cosf(float x);
extern float sqrtf(float x);
extern int rand(void);
extern int func_15C738(float f);
extern int func_15C928(int h);
extern void func_06AAD8(void *a, void *b, float *c, float *d, void *e);

typedef struct {
    char pad0[0x40];
    void *src;
    char pad44[4];
    float pos[3];
    float vel[3];
    float life;
    int pad64;
    int mode;
} Part;

extern char D_001F1148[];
extern char D_00209380[];

int func_15C460(float *origin, float speed)
{
    int h;
    Part *p;
    float *v;
    float *q;
    float c;
    float sn;
    float a;
    float w;

    h = func_15C738(0.0f);
    p = (Part *)func_15C928(h);
    if (p != 0) {
        v = p->vel;
        v[2] = (float)rand() * 9.313225746154785e-10f - 1.0f;
        a = (float)rand() * 2.925836239953128e-09f - 3.1415927410125732f;
        c = cosf(a);
        sn = sqrtf(1.0f - c * c);
        if (a < 0.0f) {
            sn = -sn;
        }
        w = sqrtf(1.0f - v[2] * v[2]);
        p->vel[0] = c * w;
        v[1] = sn * w;
        q = p->pos;
        p->vel[0] = p->vel[0] * speed;
        v[1] = v[1] * speed;
        v[2] = v[2] * speed;
        p->pos[0] = origin[0] + p->vel[0];
        q[1] = origin[1] + v[1];
        q[2] = origin[2] + v[2];
        p->src = D_001F1148;
        func_06AAD8((char *)p + 4, D_001F1148, origin, q, D_00209380);
        p->mode = 2;
        p->life = 7.0f;
    }
    return h;
}
