/* RAC5 role
 * Symbol: func_1A46C0
 * Name: UpdateWallCutscene
 * Kind: descriptive
 * Subsystem: Cutscenes / Wall
 * Confidence: high
 * Behavior: Runs the wall cutscene of the second level in three states. It
 *   waits until its trigger fires and one tracked record faces the wall, then
 *   installs its own camera callback, copies the current camera matrix and
 *   prepares a twelve-step move to a fixed point. When that record reports its
 *   hit flags it plays a sound, emits 50 particles, launches the six wall
 *   pieces, and 30 ticks later prepares a fifteen-step move back to the normal
 *   view.
 * Evidence: The original class callback table names this slot
 *   Level02WallCutscene::update; func_001088 installs the camera callback
 *   func_1A4BF8, func_0011D8 returns the active camera matrix, func_129388
 *   reads its rotation, func_1A43A0 launches a piece and func_108898 emits the
 *   cone. What the tracked records with the flags at 0x64 are is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1A46C0; one complete USA placement
 */

/* LEVEL_02.REL:0x1A46C0 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y;
} Vec2;

typedef struct {
    float m[16];
} Matrix;

typedef struct {
    float x, y, z, w;
} Quat;

typedef struct {
    char pad_00[0x14];
    float volume;
    float pitch;
    float near;
    float far;
} Sound;

typedef struct {
    char pad_00[0x30];
    Vec3 position;
    char pad_3C[0x54 - 0x3C];
    Vec3 *direction;
    char pad_58[0x64 - 0x58];
    int flags;
    char pad_68[0x80 - 0x68];
} Hero;

typedef struct {
    char pad_00[0x0C];
    Hero *items;
    char pad_10[0x30 - 0x10];
    int count;
} HeroGroup;

typedef struct {
    Matrix matrix;
    char pad_40[5];
    unsigned char state;
    char pad_46[2];
} Piece;

typedef struct {
    Piece *pieces[6];
    void *trigger;
    HeroGroup *heroes;
    Quat rotation;
    Vec3 step;
    Hero *hero;
} Path;

typedef struct {
    Vec3 right;
    float pad_0C;
    Vec3 up;
    float pad_1C;
    Vec3 forward;
    float pad_2C;
    Vec3 position;
    float pad_3C;
    char pad_40[5];
    unsigned char state;
    char pad_46[0x54 - 0x46];
    Path *path;
    char pad_58[0x70 - 0x58];
    float timer;
} Object;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
    Vec3 position;
    float cosine;
    float speed_min;
    float speed_max;
    void *sprite;
    Vec3 velocity;
} Cone;

extern Sound *D_0021D620;
extern void *D_0021D61C;
extern Matrix D_0022CD40;
extern Vec3 D_0022CDF8;
extern Vec3 D_0022CE08;
extern Vec3 D_0022CE18;
extern Vec3 D_0022CE28;
extern Vec2 D_0023B4D0;
extern Vec3 D_0023B4E8;
extern Vec3 D_0023B4F8;
extern char D_003AEC60[];

extern float sqrtf(float x);
extern Object *func_003450(void);
extern void func_001088(int slot, Matrix *(*update)(float *, float *, int, void *), void *data);
extern Matrix *func_0011D8(void);
extern int func_01ADF0(void *trigger);
extern void func_0872A0(Object *object, Sound *sound, void **handle, int loop, int c4, int b1, unsigned char priority, int b0, float volume, float pitch, float near, float far);
extern void func_108898(void *pool, Cone *cone, int count, float phase, float step);
extern void func_129388(Quat *rotation, Object *matrix);
extern void func_1A43A0(Piece *piece, Vec3 *point);
extern Matrix *func_1A4BF8(float *scale, float *angle, int slot, void *data);

static __inline__ void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Sub(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void Scale(Vec3 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Flatten(Vec2 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->z;
}

static __inline__ void SetLength2(Vec2 *v, float length)
{
    float squared = v->x * v->x + v->y * v->y;

    if (!(squared < 2.384185791015625e-07f)) {
        squared = length / Sqrt(squared);
        v->x = squared * v->x;
        v->y = squared * v->y;
    }
}

static __inline__ float Dot2(const Vec2 *a, const Vec2 *b)
{
    return a->x * b->x + a->y * b->y;
}

static __inline__ void CopyMatrix(float *d, const float *s)
{
    d[8] = s[8];
    d[9] = s[9];
    d[10] = s[10];
    d[11] = s[11];
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
    d[4] = s[4];
    d[5] = s[5];
    d[6] = s[6];
    d[7] = s[7];
    d[12] = s[12];
    d[13] = s[13];
    d[14] = s[14];
    d[15] = s[15];
}

static __inline__ void PlaySound(Object *object, Sound *sound)
{
    if (sound != 0) {
        func_0872A0(object, sound, 0, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near, sound->far);
    }
}

void func_1A46C0(Object *object)
{
    Path *path = object->path;

    switch (object->state) {
    case 0:
        if (func_01ADF0(path->trigger)) {
            Hero *first = path->heroes->items;
            Hero *end = first + path->heroes->count;
            Hero *hero;

            for (hero = first; hero != end; hero++) {
                if (hero->flags & 1) {
                    Vec2 direction;

                    Flatten(&direction, hero->direction);
                    SetLength2(&direction, 1.0f);
                    if (Dot2(&direction, &D_0023B4D0) >= 0.96f) {
                        object->state = 1;
                        path->hero = hero;
                        func_001088(0, func_1A4BF8, object);
                        object->timer = 0.0f;
                        CopyMatrix((float *)object, func_0011D8() ? func_0011D8()->m : D_0022CD40.m);
                        func_129388(&path->rotation, object);
                        Sub(&path->step, &D_0023B4E8, &object->position);
                        Scale(&path->step, 1.0f / 12.0f);
                        break;
                    }
                }
            }
        }
        break;
    case 1:
        if (path->hero->flags & 6) {
            Cone cone;
            unsigned int i;

            PlaySound(object, D_0021D620);
            Copy(&cone.forward, &D_0022CE18);
            Copy(&cone.right, &D_0022CE28);
            Copy(&cone.up, &D_0022CE08);
            Copy(&cone.position, &D_0023B4F8);
            cone.cosine = 0.7f;
            cone.speed_min = 0.0f;
            cone.speed_max = 2.5f;
            cone.sprite = D_003AEC60;
            Copy(&cone.velocity, &D_0022CDF8);
            func_108898(D_0021D61C, &cone, 50, 0.0f, 0.0f);
            object->state = 2;
            object->timer = 0.0f;
            for (i = 0; i < 6; i++) {
                func_1A43A0(path->pieces[i], &path->hero->position);
            }
        }
        break;
    case 2:
        object->timer += 1.0f;
        if (object->timer >= 30.0f) {
            Object *view;

            object->timer = 0.0f;
            view = func_003450();
            func_129388(&path->rotation, view);
            Sub(&path->step, &view->position, &object->position);
            Scale(&path->step, 1.0f / 15.0f);
            object->state = 3;
        }
        break;
    }
}
