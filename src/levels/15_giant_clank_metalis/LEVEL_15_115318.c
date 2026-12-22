/* RAC5 role
 * Symbol: func_115318
 * Name: StartEffectParts
 * Kind: descriptive
 * Subsystem: Effects / Emitters
 * Confidence: high
 * Behavior: Starts an effect described by a table entry. The start point is
 *   the given position plus the direction times the description's offset. For
 *   each of two emitters it fills a spawn record and starts the whole number
 *   of particles given by the emitter's rate times the description's scale,
 *   when that number is positive. It then starts a third part at the same
 *   point.
 * Evidence: The description and three handles come from the tables
 *   D_001706E0 and D_002F2998 by index. func_12C610 and func_12E7C0 receive
 *   the handle, the record and the count, and func_0CE440 receives the third
 *   handle and the point. The kind of particle each handle draws is still
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x115318, LEVEL_21.REL + 0x115318; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x115318 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float scale;
    float f04;
    float speed;
    float rate;
    float f10;
    float f14;
    char blob18[0x30];
    float f48;
    float rate2;
    float f50;
    float f54;
    char blob58[0x34];
    float f8C;
    char blob90[4];
} Desc;

typedef struct {
    Desc *desc;
    char pad04[0x18];
} Ent;

typedef struct {
    int h0;
    int h1;
    int h2;
} Handles;

typedef struct {
    Vec3 pos;
    float f0C;
    float f10;
    Vec3 vel;
    float f20;
    char *src;
} Rec;

extern Ent D_001706E0[];
extern Handles D_002F2998[];

extern float floorf(float x);

extern void func_12C610(int h, Rec *r, int n, float a, float b);
extern void func_12E7C0(int h, Rec *r, int n, float a, float b);
extern void func_0CE440(int h, Vec3 *p, float *dir, char *arg, char *tail);

static __inline__ void AddScaled(float *out, float *a, float *b, float s)
{
    out[0] = a[0] + b[0] * s;
    out[1] = a[1] + b[1] * s;
    out[2] = a[2] + b[2] * s;
}

void func_115318(int index, float *pos, char *arg, float *dir)
{
    Vec3 p;
    Rec rec;
    Desc *d;
    Handles *hs;
    float scale;

    d = D_001706E0[index].desc;
    hs = &D_002F2998[index];
    scale = d->scale;
    AddScaled(&p.x, pos, dir, d->speed);

    {
        int h = hs->h0;
        float size;
        float n;

        rec.f0C = d->f10;
        rec.f10 = d->f14;
        rec.src = d->blob18;
        rec.pos = p;
        rec.vel = *(Vec3 *)dir;
        rec.f20 = d->f04;
        size = d->f48;
        n = floorf(d->rate * scale + 0.0f);
        if (n > 0.0f) {
            func_12C610(h, &rec, (int)n, size, size);
        }
    }
    {
        int h = hs->h1;
        float size;
        float n;

        rec.f0C = d->f50;
        rec.f10 = d->f54;
        rec.src = d->blob58;
        rec.pos = p;
        rec.vel = *(Vec3 *)dir;
        rec.f20 = d->f04;
        size = d->f8C;
        n = floorf(d->rate2 * scale + 0.0f);
        if (n > 0.0f) {
            func_12E7C0(h, &rec, (int)n, size, size);
        }
    }
    func_0CE440(hs->h2, &p, dir, arg, d->blob90);
}
