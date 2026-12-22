/* RAC5 role
 * Symbol: func_1BD298
 * Name: SpawnAimedProjectile
 * Kind: descriptive
 * Subsystem: Weapons / Projectiles
 * Confidence: medium
 * Behavior: Spawns an object of class id 0x61BAEDB7 and, when it succeeds,
 *   stores the target word, the owner, the aim direction, the level and the
 *   mode in its state. It starts the effect of func_166578 with a size taken
 *   from the table D_00242210 for the level, builds the object matrix from the
 *   direction and the owner's up axis, places it at the given point, stores
 *   the two angles of the direction and clears two words. Returns the object,
 *   or 0 when nothing was spawned.
 * Evidence: The class record is searched by id in D_0021F410 before
 *   func_07C350 creates the object, and func_124788 writes the yaw and pitch
 *   of a direction. The up axis comes from the matrix at 0x59C of the owner.
 *   Which weapon owns the class id is unknown.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1BD298; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x1BD298 */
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

typedef struct Mat4 {
    Vec4 right;
    Vec4 up;
    Vec4 dir;
    Vec4 pos;
} Mat4;

typedef struct ClassRec {
    char pad_00[0x24];
    unsigned int id_24;
    char pad_28[0x1C];
} ClassRec;

typedef struct ClassTable {
    char pad_00[0x34];
    ClassRec *recs_34;
    unsigned int count_38;
} ClassTable;

typedef struct Owner {
    char pad_00[0x59C];
    Mat4 *matrix_59C;
} Owner;

typedef struct State {
    Owner *owner_00;
    char *effect_04;
    char pad_08[0xC];
    int target_14;
    Vec3 dir_18;
    char pad_24[4];
    float pitch_28;
    float yaw_2C;
    unsigned short level_30;
    unsigned short mode_32;
    char pad_34[4];
    int w38;
    int w3C;
} State;

typedef struct Obj {
    Mat4 matrix;
    char pad_40[0x18];
    State *state_58;
} Obj;

extern ClassTable *D_0021F410;
extern Mat4 D_00230CC0;
extern float D_00242210[];

extern float sqrtf(float x);
extern Obj *func_07C350(ClassRec *rec, int key, Mat4 *mat, int flags);
extern char *func_166578(int object, int a1, float x, float y, float z, int a2);
extern void func_124788(float *yaw, float *pitch, float *v);

static __inline__ void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Cross(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->y * b->z - a->z * b->y;
    d->y = a->z * b->x - a->x * b->z;
    d->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(Vec3 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (len2 < 2.3841858e-07f)
        return;
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

static __inline__ ClassRec *FindClass(unsigned int id)
{
    unsigned int i;

    for (i = 0; i < D_0021F410->count_38; i++) {
        if (D_0021F410->recs_34[i].id_24 == id)
            return &D_0021F410->recs_34[i];
    }
    return 0;
}

static __inline__ Obj *Spawn(unsigned int id, int key, Mat4 *m, int flags)
{
    ClassRec *rec = FindClass(id);

    if (rec == 0)
        return 0;
    return func_07C350(rec, key, m, flags);
}

Obj *func_1BD298(Owner *owner, Vec3 *pos, Vec3 *dir, unsigned short level, int target, int mode)
{
    Obj *obj;
    State *state;

    obj = Spawn(0x61BAEDB7, 0x61BAEDB7, &D_00230CC0, 0xFF);
    if (obj != 0) {
        state = obj->state_58;
        state->target_14 = target;
        state->owner_00 = owner;
        Copy(&state->dir_18, dir);
        state->level_30 = level;
        state->mode_32 = mode;
        state->effect_04 = func_166578((int)obj, 0, -1.0f, D_00242210[state->level_30], 0.0f, (int)owner);
        obj->matrix.right.w = 0.0f;
        obj->matrix.up.w = 0.0f;
        obj->matrix.dir.w = 0.0f;
        obj->matrix.pos.w = 1.0f;
        Copy((Vec3 *)&obj->matrix.dir, &state->dir_18);
        Cross((Vec3 *)&obj->matrix.right, (Vec3 *)&owner->matrix_59C->up, (Vec3 *)&obj->matrix.dir);
        obj->matrix.right.w = 0.0f;
        Normalize((Vec3 *)&obj->matrix.right);
        Cross((Vec3 *)&obj->matrix.up, (Vec3 *)&obj->matrix.dir, (Vec3 *)&obj->matrix.right);
        obj->matrix.up.w = 0.0f;
        Copy((Vec3 *)&obj->matrix.pos, pos);
        func_124788(&state->yaw_2C, &state->pitch_28, &state->dir_18.x);
        state->w38 = 0;
        state->w3C = 0;
        return obj;
    }
    return 0;
}
