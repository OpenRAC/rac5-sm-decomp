/* USA LEVEL_08.REL 0x1CA9B8. 316-byte body.
 * pinned/gnu-ee-trial, -quiet -O2 -G0.
 * 308 linked bytes, 61 differing words, first differing word +0x34.
 * The initializer resolves a serialized object offset, copies the matrix in
 * the observed row order and initializes the attached slot. Recover the
 * resolver guard and float register lifetimes.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 row[3];
    Vec3 pos;
    float w;
} Matrix;

typedef struct {
    Matrix matrix;
    void *cls;
} Resolved;

typedef struct {
    char *item;
} Ref;

typedef struct Obj Obj;
typedef struct {
    void *params;
    int count;
    unsigned short index;
    unsigned char mode;
    char pad_0B;
    Obj *owner;
    int active;
} State;

struct Obj {
    Matrix matrix;
    char pad_40[0x14];
    Ref *ref;
    State *state;
};

extern char D_00272730[];
extern char *D_0024FC54;
extern Vec3 D_00272720;
extern void func_137108(Vec3 *dst, Matrix *m, Vec3 *v);

static __inline__ void Copy4(Vec4 *dst, const Vec4 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
    dst->w = src->w;
}

int func_1CA9B8(Obj *o)
{
    State *s = o->state;
    Ref *ref;
    Resolved *resolved;
    unsigned int offset;

    s->params = D_00272730;
    s->count = 1;
    ref = o->ref;
    offset = (unsigned int)ref->item;
    if (!offset) {
        return 0;
    }
    resolved = (Resolved *)(D_0024FC54 + offset);
    if (!resolved->cls) {
        ref->item = 0;
        return 0;
    }

    ref->item = (char *)resolved;
    Copy4(&resolved->matrix.row[2], &o->matrix.row[2]);
    Copy4(&resolved->matrix.row[0], &o->matrix.row[0]);
    Copy4(&resolved->matrix.row[1], &o->matrix.row[1]);
    resolved->matrix.pos.x = o->matrix.pos.x;
    resolved->matrix.pos.y = o->matrix.pos.y;
    resolved->matrix.pos.z = o->matrix.pos.z;
    resolved->matrix.w = o->matrix.w;
    func_137108(&resolved->matrix.pos, &o->matrix, &D_00272720);

    s->owner = o;
    s->mode = 2;
    s->index = 0xFFFF;
    s->active = 0;
    return 1;
}
