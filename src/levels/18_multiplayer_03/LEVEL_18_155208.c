/* RAC5 role
 * Symbol: func_155208
 * Name: ApplyWeightedPushAndPlaySound
 * Kind: descriptive
 * Subsystem: Object update / Push
 * Confidence: medium
 * Behavior: Combines two axes of the object with the owner's two weights and
 *   passes the vector to the target's setter. Plays the global positional
 *   sound at the object when one is loaded.
 * Evidence: func_036A70 stores doubled vector components in the target.
 *   func_072BC8 starts a positional sound and receives four parameters from
 *   the sound record. The role of the push is taken from the setter and needs
 *   a caller.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x155208; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x155208 */
typedef struct {
    float w0;
    float w4;
} Wt;
typedef struct {
    char pad0[0x10];
    float v10[3];
    float padv;
    float v20[3];
    char pad2C[0x28];
    Wt *p54;
} Obj;
typedef struct {
    char pad0[0x14];
    float f14;
    float f18;
    float f1C;
    float f20;
} G;
extern G *D_001BF0BC;
extern void func_036A70(int x, float *v);
extern void func_072BC8(Obj *o, G *g, int e, int f, int g2, int h, int i, int j, float a, float b, float c, float d);

static __inline__ void Scale3(float *d, float s, float *a)
{
    d[0] = s * a[0];
    d[1] = s * a[1];
    d[2] = s * a[2];
}

static __inline__ void AddScaled3(float *d, float *a, float s)
{
    d[0] += a[0] * s;
    d[1] += a[1] * s;
    d[2] += a[2] * s;
}

void func_155208(Obj *o, int x)
{
    float v[3];
    Wt *p = o->p54;

    Scale3(v, p->w0, o->v20);
    AddScaled3(v, o->v10, p->w4);
    func_036A70(x, v);
    if (D_001BF0BC != 0) {
        func_072BC8(o, D_001BF0BC, 0, 0, 0, 0, 0, 1, D_001BF0BC->f14, D_001BF0BC->f18, D_001BF0BC->f1C, D_001BF0BC->f20);
    }
}
