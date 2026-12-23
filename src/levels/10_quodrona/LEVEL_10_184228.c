/* RAC5 role
 * Symbol: func_184228
 * Name: UpdateScrollPhaseAndCallback
 * Kind: descriptive
 * Subsystem: Visual effect / Texture scroll
 * Confidence: medium
 * Behavior: Advances a phase clamped to 0..1 and adds each source item's two
 *   speeds to its offset pair, keeping the fractions. Installs func_183870 on
 *   the owner from phase 0.25 onward and clears the callback below it. Doubles
 *   one further value up to 0.5.
 * Evidence: floorf removes the whole part of both offsets, as for texture
 *   coordinates. The last expression is the branch-free minimum of the doubled
 *   value and 0.5. The material that reads the offsets is not identified.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x184228; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x184228 */
struct UV {
    float u;
    float v;
};

struct Item {
    char pad_00[0x28];
    float f_28;
    float f_2C;
    char pad_30[8];
};

struct Src {
    char pad_00[0x228];
    struct Item *p_228;
    int w_22C;
};

struct Owner {
    char pad_00[0xFEC];
    int (*cb_FEC)(void *player, int unused, void *hit, int kind, void *point, void *direction);
};

struct Obj {
    struct Owner *p_00;
    char pad_04[0x25C];
    float f_260;
    float f_264;
    float f_268;
    struct UV uv_26C[1];
};

extern float floorf(float x);
extern float fabsf(float x);
extern int func_183870(void *player, int unused, void *hit, int kind, void *point, void *direction);

static __inline__ float *ClampPtr(float *v, float *lo, float *hi)
{
    if (*v < *lo) {
        return lo;
    }
    if (*hi < *v) {
        return hi;
    }
    return v;
}

static __inline__ float Frac(float x)
{
    return x - floorf(x);
}

void func_184228(struct Obj *o, struct Src *s)
{
    float x;
    float lo;
    float hi;
    int n;
    int i;
    float h;
    struct Item *it;
    struct UV *uv;

    x = o->f_260 + o->f_264;
    lo = 0.0f;
    hi = 1.0f;
    o->f_260 = *ClampPtr(&x, &lo, &hi);
    n = s->w_22C;
    for (i = 0; i != n; i++) {
        it = &s->p_228[i];
        uv = &o->uv_26C[i];
        uv->u = Frac(uv->u + it->f_28);
        uv->v = Frac(uv->v + it->f_2C);
    }
    if (0.25f <= o->f_260) {
        o->p_00->cb_FEC = func_183870;
    } else {
        o->p_00->cb_FEC = 0;
    }
    h = o->f_268 + o->f_268;
    o->f_268 = (h + 0.5f - fabsf(0.5f - h)) * 0.5f;
}
