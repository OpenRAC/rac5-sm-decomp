/* RAC5 role
 * Symbol: func_15DBA8
 * Name: BreakIntoFourPieces
 * Kind: descriptive
 * Subsystem: Effects / Debris
 * Confidence: high
 * Behavior: Starts two effects at the object's position, then spawns four
 *   objects of class id 0x56138E38, one per entry of the tables of variants,
 *   offsets and side directions. Each piece is placed at its offset, scaled by
 *   the given factor and launched along its side direction with a random
 *   upward angle between 45 and 60 degrees; its three-float block at 0x24 of
 *   the particle state is set to minus one million.
 * Evidence: The offsets D_0021ED50 go through VEC_MulMat4Vec3 and the
 *   directions through VEC_MulMat4Vec3ZeroW of the object's matrix, and
 *   func_1CFC20 starts a particle with a direction and the parameters
 *   D_0021EDE8. Which object breaks this way was not traced, and the effect
 *   routines func_0E75F8 and func_109E18 are named only by use.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x15DBA8; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x15DBA8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
} Vec2;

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
    char pad_00[0x24];
    Vec3 v_24;
    float scale_30;
} Particle;

typedef struct {
    Vec3 right_00;
    float pad_0C;
    Vec3 up_10;
    float pad_1C;
    Vec3 dir_20;
    float pad_2C;
    Vec3 pos_30;
    char pad_3C[0x1C];
    Particle *particle_58;
} Obj;

extern ClassTable *D_00206D90;
extern int D_002074AC;
extern char D_0021EE00[];
extern unsigned int D_0021ED40[];
extern Vec3 D_0021ED50[];
extern Vec2 D_0021ED80[];
extern char D_0021EDE8[];
extern char D_003939F8[];

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern void func_0E75F8(Vec3 *pos, void *c);
extern void func_109E18(int a, Vec3 *pos, void *param);
extern Obj *func_07C558(ClassRec *rec, unsigned int key, Obj *mat, int flags);
extern void func_125E78(Vec3 *dst, Obj *mat, Vec3 *v);
extern void func_125D40(Vec3 *out, Obj *mat, Vec3 *v);
extern void func_1CFC20(Obj *o, Particle *p, void *params, Vec3 *dir, char spin);

static __inline__ ClassRec *FindClass(unsigned int id)
{
    unsigned int i;

    for (i = 0; i < D_00206D90->count_38; i++) {
        if (D_00206D90->recs_34[i].id_24 == id) {
            return &D_00206D90->recs_34[i];
        }
    }
    return 0;
}

static __inline__ Obj *Spawn(unsigned int id, unsigned int key, Obj *mat, int flags)
{
    ClassRec *rec = FindClass(id);

    if (rec == 0) {
        return 0;
    }
    return func_07C558(rec, key, mat, flags);
}

static __inline__ float RandomRange(float lo, float hi)
{
    float span = hi - lo;

    return (float)rand() * 4.656613e-10f * span + lo;
}

static __inline__ void Scale(Vec3 *v, float k)
{
    v->x = v->x * k;
    v->y = v->y * k;
    v->z = v->z * k;
}

static __inline__ void Set(Vec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void Copy(Vec3 *d, Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

void func_15DBA8(Obj *o, float scale)
{
    Vec3 pos;
    Vec3 dir;
    Vec3 *center = &o->pos_30;
    Obj *piece;
    Particle *p;
    unsigned int i;
    float angle;
    float c;
    Vec2 *side;

    func_0E75F8(center, D_0021EE00);
    Copy(&pos, center);
    pos.y += 0.5f;
    func_109E18(D_002074AC, &pos, D_003939F8);
    for (i = 0; i < 4; i++) {
        piece = Spawn(0x56138E38, D_0021ED40[i], o, 0xFF);
        if (piece != 0) {
            p = piece->particle_58;
            func_125E78(&piece->pos_30, o, &D_0021ED50[i]);
            angle = RandomRange(0.7853982f, 1.0471976f);
            c = cosf(angle);
            side = &D_0021ED80[i];
            dir.x = c * side->x;
            dir.z = c * side->y;
            dir.y = sinf(angle);
            func_125D40(&dir, o, &dir);
            p->scale_30 = scale;
            Scale(&piece->right_00, scale);
            Scale(&piece->up_10, scale);
            Scale(&piece->dir_20, scale);
            func_1CFC20(piece, p, D_0021EDE8, &dir, -1);
            Set(&p->v_24, -1000000.0f, -1000000.0f, -1000000.0f);
        }
    }
}
