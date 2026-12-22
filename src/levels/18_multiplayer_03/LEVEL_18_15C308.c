/* RAC5 role
 * Symbol: func_15C308
 * Name: SpawnUserPieces
 * Kind: descriptive
 * Subsystem: Objects / Multiplayer level 03
 * Confidence: medium
 * Behavior: Does nothing unless the user number of the object is below 4.
 *   Otherwise it reads the layout of that user and creates up to five pieces.
 *   Each piece stands on a ring whose radius and height come from its kind, at
 *   a heading that is a stored number times a fixed angle, and faces a common
 *   point; position and direction are turned by the matrix of the object. The
 *   new pieces start fully transparent. Last it hides the object from one view
 *   by clearing a bit of its view mask.
 * Evidence: The layout rows are in D_001D6410, the ring values in D_001D63D8
 *   and the piece kinds in D_001D6400; func_102DB8 and func_102C80 transform a
 *   point and a direction, func_17AEC0 creates an object of a fixed class. The
 *   class of the object and the use of the view mask bit are inferred from the
 *   field offsets only.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x15C308; one complete USA placement
 */

/* LEVEL_18.REL:0x15C308 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct Mtx {
    Vec4 x;
    Vec4 y;
    Vec4 z;
    Vec4 w;
} Mtx;

typedef struct Layout {
    unsigned char kind[5];
    unsigned char heading[5];
    char pad0A[14];
    unsigned char viewBit;
    char pad19[3];
} Layout;

typedef struct Runtime {
    char pad000[0x189];
    signed char user;
} Runtime;

typedef struct Obj {
    char pad00[0x58];
    Runtime *runtime;
    char pad5C[0x18];
    unsigned short viewMask;
    char pad76;
    unsigned char alpha;
} Obj;

extern Layout D_001D6410[];
extern Vec3 D_001D63D8[];
extern Vec3 D_001D6270;
extern Vec4 D_001CE2C8;
extern const int D_001D6400[];
extern char D_001D6480[];
extern char D_001D6498[];

extern float sqrtf(float x);
extern float cosf(float x);
extern float fmodf(float x, float y);
extern void func_102DB8(Vec3 *out, Obj *matrix, Vec3 *in);
extern void func_102C80(Vec3 *out, Obj *matrix, Vec3 *in);
extern Obj *func_17AEC0(char *a, char *b, int kind, Mtx *m, Vec3 *dir);

static inline float WrapAngle(float angle)
{
    angle = fmodf(angle, 6.2831855f);
    if (angle < -3.1415927f)
        angle += 6.2831855f;
    else if (angle >= 3.1415927f)
        angle -= 6.2831855f;
    return angle;
}

static inline void SinCos(float angle, float *s, float *c)
{
    float rest;

    *c = cosf(angle);
    rest = 1.0f - *c * *c;
    *s = sqrtf(rest);
    if (angle < 0.0f)
        *s = -*s;
}

static inline void Sub(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Normalize(Vec3 *v)
{
    float len = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(len < 2.3841858e-7f)) {
        float inv = 1.0f / sqrtf(len);

        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}

static inline void Cross(Vec4 *o, Vec4 *a, Vec4 *b)
{
    o->x = a->y * b->z - a->z * b->y;
    o->y = a->z * b->x - a->x * b->z;
    o->z = a->x * b->y - a->y * b->x;
}

static inline void SetAffine(Mtx *m)
{
    m->x.w = 0.0f;
    m->y.w = 0.0f;
    m->z.w = 0.0f;
    m->w.w = 1.0f;
}

void func_15C308(Obj *obj)
{
    if (obj->runtime->user < 4) {
        Layout *layout = &D_001D6410[obj->runtime->user];
        unsigned int i;

        for (i = 0; i < 5; i++) {
            if (layout->kind[i] != 0xFF && layout->heading[i] != 0xFF) {
                Vec3 pos;
                Vec3 center;
                Vec3 dir;
                Mtx m;
                Obj *piece;
                Vec3 *ring;
                float angle;
                float s;
                float c;

                angle = WrapAngle(layout->heading[i] * 1.7507043f);
                SinCos(angle, &s, &c);
                ring = &D_001D63D8[layout->kind[i]];
                pos.x = c * ring->x;
                pos.y = ring->y;
                pos.z = s * ring->x;
                center = D_001D6270;
                Sub(&dir, &pos, &center);
                Normalize(&dir);
                func_102DB8(&pos, obj, &pos);
                func_102C80(&dir, obj, &dir);
                m.z.x = s;
                m.z.y = 0.0f;
                m.z.z = -c;
                m.w.x = pos.x;
                m.w.y = pos.y;
                m.w.z = pos.z;
                Cross(&m.x, &D_001CE2C8, &m.z);
                Normalize((Vec3 *)&m.x);
                Cross(&m.y, &m.z, &m.x);
                SetAffine(&m);
                piece = func_17AEC0(D_001D6480, D_001D6498, D_001D6400[layout->kind[i]], &m, &dir);
                if (piece != 0)
                    piece->alpha = 0;
            }
        }
        obj->viewMask = ~(1 << layout->viewBit);
    }
}
