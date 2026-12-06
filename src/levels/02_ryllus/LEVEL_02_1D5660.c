/* LEVEL_02:0x1D5660 -- tells whether the linked target is alive, passes the probe and lies within 10 units (squared 100) of the object on the ground plane. */
typedef struct Tgt { char pad00[0x30]; float pos[4]; char pad40[0x24]; unsigned int w64; } Tgt;
typedef struct Hold { char pad00[0x54]; Tgt **f54; } Hold;
typedef struct Rec { char pad00[0x2C]; void *w2C; Hold *f30; } Rec;
typedef struct Obj { char pad00[0x30]; float x; float y; float z; char pad3C[0x18]; Rec *f54; } Obj;
struct TriggerVolume;
extern int func_08B060(const struct TriggerVolume *volume, const float *point);
static __inline__ int Alive(Tgt *t) { unsigned int m = t->w64 & 0x20; return m == 0; }
static __inline__ void Copy4(float *d, float *s) { d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; d[3] = s[3]; }
int func_1D5660(Obj *o)
{
    Rec *r = o->f54;
    Tgt *t = *r->f30->f54;
    long ok = 0;
    float v[4];
    float dx, dz;
    if (t != 0) ok = Alive(t);
    if ((ok & 0xFF) != 0) {
        Copy4(v, t->pos);
        if (func_08B060((const struct TriggerVolume *)r->w2C, v) != 0) {
            dx = o->x - v[0];
            dz = o->z - v[2];
            if (dx * dx + dz * dz <= 100.0f) return 1;
        }
    }
    return 0;
}
