/* RAC5 role
 * Symbol: func_146E28
 * Name: PlaceAndNotifyOwner
 * Kind: descriptive
 * Subsystem: Actors / Placement
 * Confidence: medium
 * Behavior: Copies the source position into the destination object and
 *   raises it by the height of the source's current record, or by 0.5 when
 *   that height is close to zero. If the source's owner has a handler, it
 *   normalizes the destination's direction vector and calls the handler with
 *   that vector, an extra value and one entry of a table; otherwise it returns
 *   -1.
 * Evidence: The table D_00222D90 is indexed by the mode D_00223780 minus
 *   one, by the value of func_027B98 and by column 2. What the handler does
 *   and what the table column holds are not confirmed.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x146E28; one complete USA placement
 */

/* LEVEL_10.REL:0x146E28 */
typedef struct Rec {
    char pad0[0x28];
    float f28;
    char pad2C[8];
} Rec;

typedef struct Own {
    char pad0[4];
    Rec *recs;
    char pad8[0x18];
    int (*cb)(void *, int, int, int, float *, int, float);
} Own;

typedef struct Dir {
    float v[3];
    int wc;
} Dir;

typedef struct Dst {
    char pad0[0x30];
    float pos[3];
    char pad3c[0x1C];
    Dir *w58;
} Dst;

typedef struct Src {
    char pad0[0x30];
    float pos[3];
    char pad3c[4];
    Own *w40;
    unsigned char b44;
} Src;

typedef struct Table {
    char pad0[0x20];
    float v[4][4][4];
} Table;

extern Table D_00222D90;
extern int D_00223780;
extern int func_027B98(void);
extern float sqrtf(float x);
extern float fabsf(float x);

static inline void Copy3(float *dst, float *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}

static inline int Tiny(float x)
{
    return fabsf(x) <= 9.999999747378752e-06f;
}

static inline float Cell(const Table *t, int mode, int idx, int column)
{
    return t->v[mode - 1][idx][column];
}

int func_146E28(Dst *d, Src *s, int arg)
{
    Dir *dir;
    float len;
    float inv;
    float lift;
    float buf[4];
    Own *own;
    Table *tab;

    dir = d->w58;
    Copy3(d->pos, s->pos);
    lift = s->w40->recs[s->b44].f28;
    if ((unsigned char)Tiny(lift))
        lift = 0.5f;
    d->pos[1] += lift;
    if (s->w40->cb) {
        len = sqrtf(dir->v[0] * dir->v[0] + dir->v[1] * dir->v[1] + dir->v[2] * dir->v[2]);
        own = s->w40;
        inv = 1.0f / len;
        buf[0] = inv * dir->v[0];
        buf[1] = inv * dir->v[1];
        buf[2] = inv * dir->v[2];
        buf[3] = 1.0f;
        tab = &D_00222D90;
        return own->cb(s, 1, 1, arg, buf, dir->wc, Cell(tab, D_00223780, func_027B98(), 2));
    }
    return -1;
}
