/* RAC5 role
 * Symbol: func_03DB30
 * Name: PlaceHandAttachments
 * Kind: descriptive
 * Subsystem: Hero / Attached models
 * Confidence: medium
 * Behavior: Reads the matrix of bone 1 of the current pose and scales its
 *   translation by the scale of the model. The first model present among four
 *   takes the matrix. The first one passes it on to a second model, two others
 *   are turned by 45 degrees around Z and moved down, and one has its second
 *   and third axes swapped. The move is 0.25 for the model key 0x8D506644 and
 *   otherwise 0.1. At the end the height of each of the five models is raised
 *   by the value at +0x994.
 * Evidence: func_093DF8 returns a bone matrix, func_1353C8 builds a Z
 *   rotation and func_136C80 multiplies a 4 by 4 matrix with a 3 by 3 matrix.
 *   The five model pointers lie at +0x5A0, +0x5AC, +0x5D8, +0x5DC and +0x5E4
 *   of the argument. The meaning of each model is not established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x03DB30; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x03DB30 */
typedef struct Matrix {
    float m[4][4];
} Matrix;

typedef struct Matrix3 {
    float m[3][4];
} Matrix3;

typedef struct Model {
    char pad_00[0x10];
    float scale;
} Model;

typedef struct Mesh {
    char pad_00[0x1C];
    Model *model;
} Mesh;

typedef struct Entry {
    char pad_00[4];
    Mesh *mesh;
    char pad_08[0x18];
    unsigned int key;
    char pad_24[0x10];
} Entry;

typedef struct Table {
    char pad_00[4];
    Entry *entries;
} Table;

typedef struct Actor {
    char pad_00[0x40];
    Table *table;
    unsigned char row;
} Actor;

typedef struct Hero {
    char pad_000[0x59C];
    Actor *actor;
    Matrix *n0;
    char pad_5A4[8];
    Matrix *n1;
    char pad_5B0[0x28];
    Matrix *n2;
    Matrix *n3;
    char pad_5E0[4];
    Matrix *n4;
    char pad_5E8[0x3AC];
    float lift;
} Hero;

extern void *D_0023D5D4;

extern Matrix *func_093DF8(void *pose, int bone);
extern void func_1363B8(Matrix *out, Matrix *a, Actor *b);
extern void func_1353C8(Matrix3 *m, float angle);
extern void func_136C80(Matrix *out, Matrix *a, Matrix3 *b);

static __inline__ Entry *GetEntry(Actor *a)
{
    return (Entry *)(a->row * sizeof(Entry) + (unsigned int)a->table->entries);
}

static __inline__ void Scale3(float *v, float s)
{
    v[0] *= s;
    v[1] *= s;
    v[2] *= s;
}

static __inline__ void CopyMatrix(Matrix *d, Matrix *s)
{
    d->m[2][0] = s->m[2][0];
    d->m[2][1] = s->m[2][1];
    d->m[2][2] = s->m[2][2];
    d->m[2][3] = s->m[2][3];
    d->m[0][0] = s->m[0][0];
    d->m[0][1] = s->m[0][1];
    d->m[0][2] = s->m[0][2];
    d->m[0][3] = s->m[0][3];
    d->m[1][0] = s->m[1][0];
    d->m[1][1] = s->m[1][1];
    d->m[1][2] = s->m[1][2];
    d->m[1][3] = s->m[1][3];
    d->m[3][0] = s->m[3][0];
    d->m[3][1] = s->m[3][1];
    d->m[3][2] = s->m[3][2];
    d->m[3][3] = s->m[3][3];
}

static __inline__ void SwapAxes(Matrix *m, float *t)
{
    t[0] = m->m[2][0];
    t[1] = m->m[2][1];
    t[2] = m->m[2][2];
    m->m[2][0] = -m->m[1][0];
    m->m[2][1] = -m->m[1][1];
    m->m[2][2] = -m->m[1][2];
    m->m[1][0] = t[0];
    m->m[1][1] = t[1];
    m->m[1][2] = t[2];
}

void func_03DB30(Hero *w)
{
    Matrix *src;
    Actor *a;

    src = func_093DF8(D_0023D5D4, 1);
    if (src != 0) {
        Matrix m;
        Matrix3 r;

        a = w->actor;
        m = *src;
        Scale3(m.m[3], GetEntry(a)->mesh->model->scale);
        if (w->n0 != 0) {
            func_1363B8(w->n0, &m, a);
            if (w->n1 != 0) {
                CopyMatrix(w->n1, w->n0);
            }
        } else if (w->n2 != 0) {
            func_1353C8(&r, 0.7853981852531433f);
            func_136C80(&m, &m, &r);
            m.m[3][2] += GetEntry(a)->key == 0x8D506644 ? -0.25f : -0.1f;
            func_1363B8(w->n2, &m, w->actor);
        } else if (w->n3 != 0) {
            m.m[3][2] += GetEntry(a)->key == 0x8D506644 ? -0.25f : -0.1f;
            SwapAxes(&m, r.m[0]);
            func_1363B8(w->n3, &m, w->actor);
        } else if (w->n4 != 0) {
            func_1353C8(&r, 0.7853981852531433f);
            func_136C80(&m, &m, &r);
            m.m[3][2] += GetEntry(a)->key == 0x8D506644 ? -0.25f : -0.1f;
            func_1363B8(w->n4, &m, w->actor);
        }
    }
    if (w->n0 != 0) {
        w->n0->m[3][1] += w->lift;
    }
    if (w->n1 != 0) {
        w->n1->m[3][1] += w->lift;
    }
    if (w->n2 != 0) {
        w->n2->m[3][1] += w->lift;
    }
    if (w->n3 != 0) {
        w->n3->m[3][1] += w->lift;
    }
    if (w->n4 != 0) {
        w->n4->m[3][1] += w->lift;
    }
}
