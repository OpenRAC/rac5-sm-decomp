/* RAC5 role
 * Symbol: func_13A1E0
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
 * Evidence: The offsets D_001D21E0 go through VEC_MulMat4Vec3 and the
 *   directions through VEC_MulMat4Vec3ZeroW of the object's matrix, and
 *   func_1882E8 starts a particle with a direction and the parameters
 *   D_001D2278. Which object breaks this way was not traced, and the effect
 *   routines func_0D6580 and func_0EDA48 are named only by use.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x13A1E0; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x13A1E0 */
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

extern ClassTable *D_001B48A0;
extern int D_001BD74C;
extern char D_001D2290[];
extern unsigned int D_001D21D0[];
extern Vec3 D_001D21E0[];
extern Vec2 D_001D2210[];
extern char D_001D2278[];
extern char D_002E2CD0[];

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern void func_0D6580(Vec3 *pos, void *c);
extern void func_0EDA48(int a, Vec3 *pos, void *param);
extern Obj *func_06F830(ClassRec *rec, unsigned int key, Obj *mat, int flags);
extern void func_1044F0(Vec3 *dst, Obj *mat, Vec3 *v);
extern void func_1043B8(Vec3 *out, Obj *mat, Vec3 *v);
extern void func_1882E8(Obj *o, Particle *p, void *params, Vec3 *dir, char spin);

static __inline__ ClassRec *FindClass(unsigned int id)
{
    unsigned int i;

    for (i = 0; i < D_001B48A0->count_38; i++) {
        if (D_001B48A0->recs_34[i].id_24 == id) {
            return &D_001B48A0->recs_34[i];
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
    return func_06F830(rec, key, mat, flags);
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

void func_13A1E0(Obj *o, float scale)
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

    func_0D6580(center, D_001D2290);
    Copy(&pos, center);
    pos.y += 0.5f;
    func_0EDA48(D_001BD74C, &pos, D_002E2CD0);
    for (i = 0; i < 4; i++) {
        piece = Spawn(0x56138E38, D_001D21D0[i], o, 0xFF);
        if (piece != 0) {
            p = piece->particle_58;
            func_1044F0(&piece->pos_30, o, &D_001D21E0[i]);
            angle = RandomRange(0.7853982f, 1.0471976f);
            c = cosf(angle);
            side = &D_001D2210[i];
            dir.x = c * side->x;
            dir.z = c * side->y;
            dir.y = sinf(angle);
            func_1043B8(&dir, o, &dir);
            p->scale_30 = scale;
            Scale(&piece->right_00, scale);
            Scale(&piece->up_10, scale);
            Scale(&piece->dir_20, scale);
            func_1882E8(piece, p, D_001D2278, &dir, -1);
            Set(&p->v_24, -1000000.0f, -1000000.0f, -1000000.0f);
        }
    }
}
