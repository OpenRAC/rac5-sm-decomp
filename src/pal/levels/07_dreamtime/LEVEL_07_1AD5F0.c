/* RAC5 role
 * Symbol: func_1AD5F0
 * Name: UpdateFallingAmmoPickup
 * Kind: descriptive
 * Subsystem: Actors / Movement
 * Confidence: high
 * Behavior: Moves the pickup by 1/25 second of velocity and subtracts 0.392 from
 *   vertical speed, capping it above at ten. A landing result of three launches it
 *   toward the player.
 * Evidence: func_1AD550 updates ammo pickups. func_1AE700 supplies the next state and
 *   func_1AE160 targets D_0024AA40.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x1AEAB8
 */
typedef struct Phys {
    float vel[3];
} Phys;

typedef struct Obj {
    char pad0[0x30];
    float pos[3];
    char pad3C[0x18];
    Phys *phys;
} Obj;

extern int func_1E9E30(Obj *o);
extern int func_1AE700(Obj *o, unsigned char *out);
extern void func_1AE160(Obj *o, void *p);
extern int func_1AE850(void *record);
extern char D_0024AA40[];

static __inline__ void scale3(float *out, float *in, float k)
{
    out[0] = in[0] * k;
    out[1] = in[1] * k;
    out[2] = in[2] * k;
}

static __inline__ void add3(float *a, float *b)
{
    a[0] = a[0] + b[0];
    a[1] = a[1] + b[1];
    a[2] = a[2] + b[2];
}

static __inline__ float *MinF(float *a, float *b)
{
    return (*b < *a) ? b : a;
}

void func_1AD5F0(Obj *o)
{
    float d[3];
    unsigned char kind;
    float limit;
    float *pv;
    Phys *p;

    p = o->phys;
    scale3(d, p->vel, (1.0f / 25.0f));
    add3(o->pos, d);
    pv = &p->vel[1];
    *pv = *pv + -0.392f;
    limit = 10.0f;
    *pv = *MinF(&limit, pv);
    if (func_1E9E30(o) == 0) {
        if (func_1AE700(o, &kind) != 0) {
            if (kind == 3) {
                func_1AE160(o, D_0024AA40);
            }
            *((unsigned char *)o + 0x45) = kind;
        }
        func_1AE850(o);
    }
}
