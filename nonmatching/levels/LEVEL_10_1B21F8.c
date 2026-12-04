/* USA LEVEL_10.REL 0x1B21F8. 300-byte body.
 * pinned/gnu-ee-trial, -quiet -O2 -G0.
 * 300 linked bytes, 29 differing words, first differing word +0x2C.
 * Applies the position transform, finds the closest mesh entry and clamps the
 * weighted short conversion. Reopen with the original local clamp pointer
 * lifetimes and a finite-input domain proof.
 */

typedef struct { float x, y, z, w; } Vec4;
typedef struct { float m[16]; } Matrix;

typedef struct Mesh Mesh;
typedef struct {
    char pad_00[4];
    unsigned int tag;
    char pad_08[0x14];
    Mesh *mesh;
} Node;

typedef struct {
    char pad_00[4];
    Node *node;
    char pad_08[0x2C];
} Entry;

typedef struct {
    char pad_00[4];
    Entry *entries;
} Table;

typedef struct {
    char pad_00[0x40];
    Table *table;
    unsigned char index;
} Obj;

extern int func_1224C0(float *dst, float *src);
extern void func_123FF0(Vec4 *dst, Matrix *matrix, Vec4 *vector);
extern unsigned int func_1B33E0(Obj *, Vec4);
extern void func_1B34D8(char *object, char *mesh, unsigned int index, short value);

void func_1B21F8(Obj *o, Vec4 *point, float amount)
{
    Matrix inverse;
    Vec4 local;
    unsigned int index;
    Mesh *mesh;

    if (o->table->entries[o->index].node->tag != 0x10000006U) {
        return;
    }
    func_1224C0(inverse.m, (float *)o);
    func_123FF0(&local, &inverse, point);
    index = func_1B33E0(o, local);
    mesh = o->table->entries[o->index].node->mesh;
    if (mesh) {
        float min = 0.0f;
        float max = 1.0f;
        float *bounded = &amount;

        if (amount < min) {
            bounded = &min;
        } else if (max < amount) {
            bounded = &max;
        }
        amount = *bounded;
        func_1B34D8((char *)o, (char *)mesh, index, (short)(amount * 30000.0f));
    }
}
