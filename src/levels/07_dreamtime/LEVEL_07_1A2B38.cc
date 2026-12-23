/* RAC5 role
 * Symbol: func_1A2B38
 * Name: Lvl3GuardBeam::update
 * Kind: descriptive
 * Subsystem: Moby classes / Lvl3GuardBeam
 * Confidence: high
 * Behavior: Per-frame update of the beam. On the first call it creates a row
 *   of beam sprites along the side axis of the object, starting behind its
 *   position by the configured width. After that it compares the distance to
 *   the target with the range of the object, hides all sprites when the target
 *   comes inside the range and shows them again when it leaves.
 * Evidence: The class table names this slot Lvl3GuardBeam::update.
 *   func_1EF048 places one sprite with one of the two settings D_0021D130 and
 *   D_0021D188, func_01A9F0 returns the target position, and the visible byte
 *   of each 0x40-byte sprite is written by both loops. The meaning of the kind
 *   byte that chooses the settings is not named.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1A2B38; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x1A2B38 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Spec {
    float length;
    float width;
    int w08;
    unsigned char count;
    unsigned char kind;
} Spec;

typedef struct Sprite {
    char pad_00[0x3C];
    unsigned char visible;
    char pad_3D[3];
} Sprite;

typedef struct Beam {
    Vec3 points[4];
    Sprite sprites[4];
    unsigned char hidden;
} Beam;

typedef struct Obj {
    Vec3 forward;
    char pad_0C[4];
    Vec3 side;
    char pad_1C[0x14];
    Vec3 pos;
    char pad_3C[0xA];
    unsigned char ready;
    char pad_47[0xD];
    Spec *spec;
    Beam *beam;
    char pad_5C[0x1B];
    unsigned char range;
} Obj;

extern "C" {
extern char D_0021D130[];
extern int D_0021D180;
extern char D_0021D188[];
extern int D_0021D1D8;

extern int func_1EF048(float size, Sprite *sprite, void *config, int a2, Vec3 *pos, Obj *o, Vec3 *side);
extern void func_01A9F0(Vec4 *out);
extern unsigned int func_1FF5F0(float x);

}
static __inline__ void AddMul3(Vec3 *out, Vec3 *a, Vec3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static __inline__ void Sub3(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float LenSq3(Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

template <class T> inline T Square(const T &v) { return v * v; }

static __inline__ bool IsWithin(Vec3 *a, Vec3 *b, unsigned char range)
{
    Vec3 d;

    Sub3(&d, a, b);
    return Square<unsigned int>(range) > func_1FF5F0(LenSq3(&d));
}

static __inline__ void SetVisible(Sprite *sprite, int visible)
{
    sprite->visible = visible;
}

static __inline__ void HideSprites(Beam *beam, Spec *spec)
{
    unsigned int i;

    for (i = 0; i < spec->count; i++)
        SetVisible(&beam->sprites[i], 0);
}

static __inline__ void ShowSprites(Beam *beam, Spec *spec)
{
    unsigned int i;

    for (i = 0; i < spec->count; i++)
        SetVisible(&beam->sprites[i], 1);
}

extern "C" void func_1A2B38(Obj *o)
{
    Vec3 base;
    Vec4 target;
    Spec *spec;
    Beam *beam;
    void *config;
    int kind;
    unsigned int i;
    float step;
    bool near;

    spec = o->spec;
    beam = o->beam;
    if (o->ready == 0) {
        step = 1.0f / (float)spec->count;
        AddMul3(&base, &o->pos, &o->forward, -spec->width);
        for (i = 0; i < spec->count; i++) {
            Vec3 *point = &beam->points[i];
            AddMul3(point, &base, &o->side, step * (float)i * spec->length);
            if (spec->kind) {
                config = D_0021D188;
                kind = D_0021D1D8;
            } else {
                config = D_0021D130;
                kind = D_0021D180;
            }
            func_1EF048(spec->width * 2.0f, &beam->sprites[i], config, kind, point, o, &o->side);
            SetVisible(&beam->sprites[i], 1);
        }
        o->ready = 1;
    }
    func_01A9F0(&target);
    near = IsWithin((Vec3 *)&target, &o->pos, o->range);
    if (beam->hidden == 0) {
        if (near) {
            HideSprites(beam, spec);
            beam->hidden = 1;
        }
    } else if (!near) {
        ShowSprites(beam, spec);
        beam->hidden = 0;
    }
}
