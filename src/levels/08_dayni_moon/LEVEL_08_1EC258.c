/* RAC5 role
 * Symbol: func_1EC258
 * Name: SpawnOwnedObjectFacing
 * Kind: descriptive
 * Subsystem: Object spawning
 * Confidence: medium
 * Behavior: Builds a matrix from a direction and the constant up vector at
 *   the given position and spawns the object of class id 0xCDE706C1 with it.
 *   On success clears the object's state, stores the owner, lowers the object
 *   by the measured height minus 0.2, installs its update handler and starts
 *   its first mode. Returns the object, or 0 when the class is missing or no
 *   object is available.
 * Evidence: The class is searched by the id at offset 0x24 of the 68-byte
 *   records of D_0024FC50 and created by func_0844E0; func_1EE878 writes one
 *   float used as the height above the ground. The handler func_1EF070 and the
 *   meaning of mode 1 in func_1EE3B8 were not analyzed, and the object's class
 *   name is unknown.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1EC258; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x1EC258 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 dir;
    Vec4 pos;
} Mat4;

typedef struct {
    char pad_00[0x24];
    unsigned int id_24;
    char pad_28[0x1C];
} ClassRec;

typedef struct {
    char pad_00[0x34];
    ClassRec *recs_34;
    unsigned int count_38;
} ClassTable;

typedef struct {
    char pad_00[0x28];
    float f_28;
    char pad_2C[8];
} Rec;

typedef struct {
    char pad_00[4];
    Rec *recs_04;
} Model;

typedef struct Obj Obj;

typedef struct {
    char pad_00[0xDC];
    void (*update_DC)(Obj *o);
} Handlers;

typedef struct {
    int next_00;
    char pad_04[0xA];
    unsigned char kind_0E;
    char pad_0F;
    Obj *self_10;
    int back_14;
    int w_18;
    int w_1C;
    Obj *owner_20;
    char pad_24[0x10];
    float f_34;
    char pad_38[0xC];
    float f_44;
    char pad_48[0xC];
    float f_54;
    int w_58;
    char pad_5C[0x60];
    unsigned char b_BC;
    unsigned char b_BD;
    unsigned char b_BE;
    unsigned char b_BF;
    unsigned char b_C0;
    unsigned char b_C1;
    unsigned char b_C2;
    unsigned char b_C3;
    int w_C4;
} State;

struct Obj {
    Mat4 mat_00;
    Model *model_40;
    unsigned char idx_44;
    char pad_45[3];
    Handlers *handlers_48;
    char pad_4C[0xC];
    State *state_58;
    char pad_5C[8];
    unsigned int flags_64;
    char pad_68[8];
    float timer_70;
};

extern Vec4 D_00261B08;
extern ClassTable *D_0024FC50;
typedef struct {
    unsigned int bits;
} TexFlags;

extern TexFlags D_00252660;
extern int D_002E7040[];

extern void *memset(void *dst, int val, unsigned int n);
extern Obj *func_0844E0(ClassRec *rec, unsigned int key, Mat4 *mat, int flags);
extern Obj *func_1EE878(Obj *o, float *out);
extern void func_1EE5F0(Obj *o);
extern void func_1EE3B8(Obj *o, int mode);
extern void func_1EF070(Obj *o);

/* Builds the axes of a matrix from a direction and the constant up vector. */
static __inline__ void SetAxes(Mat4 *m, Vec4 *dir, Vec4 *pos)
{
    float kx = D_00261B08.x;
    float ky = D_00261B08.y;
    float kz = D_00261B08.z;
    float dx = dir->x;
    float dy = dir->y;
    float dz = dir->z;
    float rx = ky * dz - kz * dy;
    float ry = kz * dx - kx * dz;
    float rz = kx * dy - ky * dx;

    m->pos.x = pos->x;
    m->pos.y = pos->y;
    m->pos.z = pos->z;
    m->pos.w = pos->w;
    m->dir.x = dx;
    m->dir.y = dy;
    m->dir.z = dz;
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->dir.w = 0.0f;
    m->right.x = rx;
    m->right.y = ry;
    m->right.z = rz;
    m->up.x = dy * rz - dz * ry;
    m->up.y = dz * rx - dx * rz;
    m->up.z = dx * ry - dy * rx;
}

static __inline__ ClassRec *FindClass(ClassTable *table, unsigned int id)
{
    unsigned int i;

    for (i = 0; i < table->count_38; i++) {
        if (table->recs_34[i].id_24 == id) {
            return &table->recs_34[i];
        }
    }
    return 0;
}

static __inline__ Obj *Spawn(unsigned int id, unsigned int key, Mat4 *m, int flags)
{
    ClassRec *rec = FindClass(D_0024FC50, id);

    if (rec == 0) {
        return 0;
    }
    return func_0844E0(rec, key, m, flags);
}

Obj *func_1EC258(Obj *owner, Vec4 *pos, Vec4 *dir)
{
    Mat4 m;
    Obj *o;
    State *s;
    float height;

    SetAxes(&m, dir, pos);
    o = Spawn(0xCDE706C1, 0x66B80B74, &m, 0xFF);
    if (o == 0) {
        return 0;
    }
    s = o->state_58;
    memset(s, 0, sizeof(State));
    s->owner_20 = owner;
    s->b_BC = 0;
    s->b_BD = 0;
    s->b_BF = 0;
    s->b_BE = 0;
    s->f_44 = 0.0f;
    s->f_34 = 0.0f;
    s->f_54 = 0.0f;
    s->w_1C = 0;
    s->w_18 = 0;
    s->w_58 = 0;
    s->b_C1 = 0;
    s->b_C2 = 0;
    s->b_C3 = 0;
    s->w_C4 = 0;
    o->flags_64 |= 0x20000;
    o->model_40->recs_04[o->idx_44].f_28 = 0.3f;
    s->kind_0E = 2;
    s->self_10 = o;
    s->back_14 = 0;
    s->next_00 = 0;
    height = 0.0f;
    func_1EE878(o, &height);
    o->mat_00.pos.y -= height - 0.2f;
    func_1EE5F0(o);
    func_1EE3B8(o, 1);
    o->timer_70 = 0.0f;
    o->handlers_48->update_DC = func_1EF070;
    o->flags_64 |= 0x20;
    D_00252660.bits = (D_00252660.bits & 0xF800FFFF) | (D_002E7040[7] << 16);
    return o;
}
