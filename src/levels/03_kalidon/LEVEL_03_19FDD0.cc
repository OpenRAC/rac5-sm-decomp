/* RAC5 role
 * Symbol: func_19FDD0
 * Name: StartBossAction
 * Kind: descriptive
 * Subsystem: Bosses / Kalidon boss
 * Confidence: medium
 * Behavior: Starts an action of the boss, given by its number, and stores
 *   the number in the object. It does nothing when the action already runs. It
 *   first stops the running voice and undoes the raised hull of action 30. The
 *   actions start an animation with a blend of 0.125 in most cases and set
 *   what the update needs: a target point on the ground, a cleared mover, the
 *   armed flag, the side of the turrets, or a timer. Action 12 picks the
 *   nearest of ten parts as the target, action 27 becomes action 28 when the
 *   target is close, and action 36 places the fixed camera in front of the
 *   boss for the last scene. Actions 22 and 35 return without storing the
 *   number when they cannot start.
 * Evidence: LEVEL_03:0x1A0DE8 advances the phases of the same boss and calls
 *   this function with the action numbers 12, 18, 20 and 36. func_07CB08
 *   starts an animation, func_1A5AB0 sets up the six turrets of each side,
 *   func_083BE8 receives the chosen part, and D_003B1FD8 is a camera matrix
 *   built from the position and the forward vector of the object. The purpose
 *   of each single action is inferred from its settings only.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x19FDD0; one complete USA placement
 */

/* LEVEL_03.REL:0x19FDD0 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    float x, y;
} Vec2;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 pos;
} Matrix;

typedef struct {
    char pad00[0x14];
    float f14;
    float f18;
    float f1C;
    float f20;
} Sound;

typedef struct {
    char pad00[0x08];
    float offset;
} Shape;

typedef struct {
    int unk00;
    Shape *shape;
} Hull;

typedef struct {
    char pad00[0x0C];
    Hull *hull;
} Variant;

typedef struct {
    int unk00;
    Variant *variants;
} Class;

typedef struct {
    char pad00[0x08];
    float speed;
} Animator;

typedef struct {
    int unk00;
    Vec3 *pos;
} Anchor;

typedef struct {
    char pad00[0x0C];
    Anchor *anchor;
} TurretInfo;

typedef struct {
    Matrix matrix;
    char pad40[0x05];
    unsigned char action;
    char pad46[0x0E];
    TurretInfo *info;
    char pad58[0x18];
    float timer;
} Turret;

typedef struct {
    Vec2 target;
    Vec2 velocity;
    char pad10[0x0C];
    float speed;
    float turn;
    float time;
} Mover;

typedef struct {
    char pad00[0x08];
    float f08;
    float timer;
    Vec3 point;
    char pad1C[0x10];
    int link;
    char pad30[0x0C];
    char *voice;
    Vec3 axis;
    char pad4C[0x04];
    Mover mover;
    char pad78[0x14];
    Turret *spare;
    float flown;
    float range;
    float pace;
    unsigned char part;
    unsigned char selected;
    char pad9E;
    unsigned char side;
    char padA0[0x08];
    char *left;
    char *right;
    unsigned char armed;
    unsigned char arrived;
    char padB2;
    unsigned char mirrored;
    char padB4[0x04];
    Matrix *parts[10];
    Turret *turrets[2][6];
    int guns[2][6];
} Boss;

typedef struct {
    Matrix matrix;
    Class *cls;
    char pad44;
    unsigned char action;
    char pad46[2];
    Animator *animator;
    char pad4C[0x08];
    Boss *boss;
    char pad58[0x0C];
    unsigned int flags;
    char pad68[0x08];
    float timer;
} Object;

typedef struct {
    char pad00[0x30];
    float pitch;
    char pad34[4];
    float yaw;
    char pad3C[0x100 - 0x3C];
    short f100;
    short f102;
} Player;

typedef struct {
    char pad00[0x20];
} Hit;

extern "C" {
extern Sound *D_002216F4;
extern Vec4 D_0023F788[];
extern Player D_0024FFC0;
extern Matrix D_003B1FD8;
extern const Vec3 D_00230D88;
extern char D_00001398[];

extern int rand(void);
extern float sqrtf(float x);
extern void func_001088(int a, char *b, Matrix *c);
extern int func_0202D8(float *distance, Hit *hit, Vec3 *position, float drop, int mask, int flags);
extern void func_027360(int index, unsigned char set, unsigned char clear);
extern void func_03A360(void *value);
extern void func_03A3C0(void *value);
extern void func_0693C8(Player *player, int flag);
extern int func_069508(Player *player);
extern void func_078AE8(unsigned char value);
extern void func_07C938(Object *object, float time, unsigned int animation);
extern void func_07CB08(Object *object, unsigned int animation, float blend, int a, int b, float time);
extern void func_0807B0(Object *object, Sound *sound, char **voice, int a, int b, int c, int d, int e, float f0, float f1, float f2, float f3);
extern void func_080918(char *voice);
extern void func_083BE8(Matrix *part);
extern void func_087C40(unsigned int value);
extern void func_0B2118(void);
extern void func_1A24C0(Object *object);
extern int func_1A25C0(Object *object);
extern void func_1A2758(Object *object, Vec3 *out);
extern void func_1A2E90(char *arm, Object *object);
extern void func_1A5AB0(Turret *turret, int id, Object *object, int link);
extern void func_19FDD0(Object *object, int action);
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void Negate(Vec3 *d, const Vec3 *s)
{
    d->x = -s->x;
    d->y = -s->y;
    d->z = -s->z;
}

static inline void Sub(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static inline void Cross(Vec3 *r, const Vec3 *a, const Vec3 *b)
{
    r->x = a->y * b->z - a->z * b->y;
    r->y = a->z * b->x - a->x * b->z;
    r->z = a->x * b->y - a->y * b->x;
}

static inline void Normalize(Vec3 *v)
{
    float length = v->x * v->x + v->y * v->y + v->z * v->z;
    float k;

    if (length < 2.3841858e-07f)
        return;
    k = 1.0f / Sqrt(length);
    v->x = v->x * k;
    v->y = v->y * k;
    v->z = v->z * k;
}

static inline void Copy4(Vec4 *d, const Vec4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
}

static inline void FlatCopy(Vec2 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->z;
}

static inline void FlatAddScaled(Vec2 *d, const Vec3 *v, float k)
{
    d->x += v->x * k;
    d->y += v->z * k;
}

static inline void FlatSub(Vec2 *d, const Vec2 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->z;
}

static inline float FlatDistance(const Vec3 *a, const Vec3 *b)
{
    Vec3 d;

    d.x = a->x - b->x;
    d.z = a->z - b->z;
    return sqrtf(d.x * d.x + d.z * d.z);
}

static inline void Reset(Mover *mover)
{
    mover->speed = 0.0f;
    mover->time = 0.0f;
    mover->turn = 0.0f;
    mover->velocity.x = 0.0f;
    mover->velocity.y = 0.0f;
}

static inline void PlaySound(Object *object, Sound *sound, char **voice)
{
    if (sound)
        func_0807B0(object, sound, voice, 0, 0, 0, 0, 1, sound->f14, sound->f18, sound->f1C, sound->f20);
}

static inline void Offset(Vec3 *d, const Vec3 *v, float k)
{
    d->x += v->x * k;
    d->z += v->z * k;
}

static inline void LookAt(Matrix *m, const Vec3 *target, const Vec3 *up)
{
    Sub((Vec3 *)&m->forward, target, (Vec3 *)&m->pos);
    Normalize((Vec3 *)&m->forward);
    m->forward.w = 0.0f;
    Cross((Vec3 *)&m->right, up, (Vec3 *)&m->forward);
    m->right.w = 0.0f;
    Normalize((Vec3 *)&m->right);
    Cross((Vec3 *)&m->up, (Vec3 *)&m->forward, (Vec3 *)&m->right);
    m->up.w = 0.0f;
}

static inline void ResetColumn(Matrix *m)
{
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->forward.w = 0.0f;
    m->pos.w = 1.0f;
}

static inline Turret *GetSelected(Boss *boss)
{
    if (boss->side == 0)
        return boss->turrets[0][boss->selected];
    return boss->turrets[1][boss->selected];
}

extern "C" void func_19FDD0(Object *object, int action)
{
    Boss *boss = object->boss;

    if (action == object->action)
        return;
    if (boss->voice) {
        func_080918(boss->voice);
        boss->voice = 0;
    }
    if (object->action == 30)
        object->cls->variants->hull->shape->offset = -4.0f;

    switch (action) {
    case 0:
    case 1:
    case 33:
    case 34:
        break;
    case 2: {
        Turret *turret;

        func_078AE8(0);
        PlaySound(object, D_002216F4, &boss->voice);
        for (unsigned int i = 0; i < 6; i++) {
            func_1A5AB0(boss->turrets[0][i], boss->guns[0][i], object, boss->link);
            func_1A5AB0(boss->turrets[1][i], boss->guns[1][i], object, boss->link);
        }
        turret = boss->spare;
        if (turret) {
            Copy((Vec3 *)&turret->matrix.pos, turret->info->anchor->pos);
            turret->action = 1;
            turret->timer = 0.0f;
        }
        object->timer = 0.0f;
        break;
    }
    case 3:
        func_07CB08(object, 20, 0.125f, 0, 1, 0.0f);
        break;
    case 4:
        func_078AE8(1);
        boss->armed = 1;
        func_07CB08(object, 16, 0.125f, 0, 1, 0.0f);
        if (boss->left)
            func_1A2E90(boss->left, object);
        if (boss->right)
            func_1A2E90(boss->right, object);
        break;
    case 5:
        Reset(&boss->mover);
        func_07CB08(object, 19, 0.125f, 0, 1, 0.0f);
        break;
    case 6:
        Reset(&boss->mover);
        func_07CB08(object, 6, 0.125f, 0, 1, 0.0f);
        break;
    case 7:
        boss->timer = 0.0f;
        func_1A24C0(object);
        func_07CB08(object, 5, 0.125f, 0, 1, 0.0f);
        break;
    case 8:
        if (boss->timer >= 6.0f)
            boss->timer = 0.0f;
        func_07CB08(object, 3, 0.125f, 0, 1, 0.0f);
        object->animator->speed = boss->pace;
        break;
    case 10:
        func_07CB08(object, 15, 0.125f, 0, 1, 0.0f);
        object->animator->speed = 1.5f;
        break;
    case 11:
        boss->armed = 0;
        func_07CB08(object, 1, 0.125f, 0, 1, 0.0f);
        object->animator->speed = 1.5f;
        break;
    case 12: {
        float nearest = 1000.0f;
        int part = 0;

        func_1A24C0(object);
        Reset(&boss->mover);
        for (unsigned int i = 0; i < 10; i++) {
            float distance = FlatDistance((Vec3 *)&boss->parts[i]->pos, (Vec3 *)&object->matrix.pos);

            if (distance < nearest) {
                nearest = distance;
                part = i;
            }
        }
        Matrix *to = boss->parts[part];
        FlatCopy(&boss->mover.target, (Vec3 *)&to->pos);
        FlatAddScaled(&boss->mover.target, (Vec3 *)&to->forward, 4.0f);
        boss->part = part;
        func_07CB08(object, 5, 0.125f, 0, 1, 0.0f);
        break;
    }
    case 14:
        func_083BE8(boss->parts[boss->part]);
        func_07CB08(object, 14, 0.125f, 0, 1, 0.0f);
        break;
    case 15:
        boss->timer = 0.0f;
        func_1A24C0(object);
        object->timer = 0.0f;
        Reset(&boss->mover);
        func_07CB08(object, 17, 0.125f, 0, 1, 0.0f);
        break;
    case 16:
        func_07CB08(object, 23, 0.125f, 0, 1, 0.0f);
        break;
    case 17:
        if (boss->timer >= 6.0f)
            boss->timer = 0.0f;
        func_07CB08(object, 13, 0.125f, 0, 1, 0.0f);
        object->animator->speed = 0.75f;
        boss->armed = 0;
        break;
    case 18:
        func_07CB08(object, 13, 0.125f, 0, 1, 0.0f);
        break;
    case 19:
        boss->armed = 1;
        func_07CB08(object, 4, 0.125f, 0, 1, 0.0f);
        break;
    case 27: {
        Vec2 d;

        Reset(&boss->mover);
        FlatCopy(&boss->mover.target, (Vec3 *)&D_0023F788[boss->side]);
        FlatSub(&d, &boss->mover.target, (Vec3 *)&object->matrix.pos);
        if (d.x * d.x + d.y * d.y <= 0.2f) {
            func_19FDD0(object, 28);
            return;
        }
        func_07CB08(object, 5, 0.125f, 0, 1, 0.0f);
        break;
    }
    case 28:
        Reset(&boss->mover);
        func_07CB08(object, 21, 0.125f, 0, 1, 0.0f);
        break;
    case 29:
        func_07CB08(object, 10, 0.125f, 0, 1, 0.0f);
        boss->side = !boss->side;
        break;
    case 30:
        object->flags |= 0x400;
        object->cls->variants->hull->shape->offset = 20.0f;
        boss->armed = 0;
        boss->flown = boss->f08;
        boss->range = boss->point.z;
        func_07C938(object, 0.0f, 18);
        break;
    case 31:
        object->timer = 0.0f;
        func_07C938(object, 0.0f, 11);
        break;
    case 32:
        func_07CB08(object, 12, 0.125f, 0, 1, 0.0f);
        break;
    case 20:
        FlatCopy(&boss->mover.target, (Vec3 *)&D_0023F788[boss->side]);
        func_1A24C0(object);
        Reset(&boss->mover);
        func_07CB08(object, 5, 0.125f, 0, 1, 0.0f);
        break;
    case 13:
    case 21:
        Reset(&boss->mover);
        break;
    case 22:
        if (func_1A25C0(object))
            return;
        if (GetSelected(boss)->action != 6)
            return;
        boss->arrived = 0;
        func_07CB08(object, 8, 0.4f, 0, 1, 0.0f);
        object->animator->speed = 1.5f;
        break;
    case 23:
        if (boss->selected == 0xFF) {
            func_19FDD0(object, 22);
            return;
        }
        func_07CB08(object, 23, 0.125f, 0, 1, 0.0f);
        break;
    case 24:
        if (boss->selected == 0xFF) {
            func_19FDD0(object, 22);
            return;
        }
        func_07CB08(object, 9, 0.125f, 0, 1, 0.0f);
        break;
    case 25:
        object->timer = 0.0f;
        func_07CB08(object, 0, 0.125f, 0, 1, 0.0f);
        break;
    case 36: {
        Player *player = &D_0024FFC0;
        Matrix *camera;
        Vec4 target;

        if (func_069508(player))
            func_0693C8(player, 0);
        camera = &D_003B1FD8;
        func_001088(0, D_00001398, camera);
        func_087C40(0);
        func_027360(0x7F, 1, 0xFF);
        func_03A360(0);
        if (boss->side == 1)
            object->matrix.pos.z += 2.5f;
        Negate(&boss->axis, (Vec3 *)&object->matrix.up);
        boss->arrived = 0;
        Copy4(&camera->pos, &object->matrix.pos);
        camera->pos.y += 2.0f;
        Offset((Vec3 *)&camera->pos, (Vec3 *)&object->matrix.forward, 15.0f);
        Copy4(&target, &object->matrix.pos);
        target.y += 2.0f;
        LookAt(&D_003B1FD8, (Vec3 *)&target, &D_00230D88);
        ResetColumn(&D_003B1FD8);
        player->pitch = -73.0f;
        player->yaw = -90.0f;
        boss->armed = 1;
        object->timer = 0.0f;
        object->flags |= 0x400;
        func_07CB08(object, 7, 0.125f, 0, 1, 0.0f);
        func_03A3C0(0);
        player->f100 = 0;
        player->f102 = 0;
        func_0B2118();
        break;
    }
    case 9:
    case 26:
        func_07CB08(object, 2, 0.25f, 0, 1, 0.0f);
        break;
    case 35: {
        Vec3 point;
        Hit hit;
        float distance;

        boss->mirrored = (rand() >> 30) != 0;
        boss->timer = 0.0f;
        func_1A2758(object, &point);
        point.y += 0.1f;
        if (func_0202D8(&distance, &hit, &point, 0.15f, 0x68, 0)) {
            boss->mirrored = !boss->mirrored;
            func_1A2758(object, &point);
            if (!func_0202D8(&distance, &hit, &point, 0.15f, 0x68, 0))
                return;
        }
        point.y -= 0.1f;
        Copy(&boss->point, &point);
        func_1A24C0(object);
        break;
    }
    }
    object->action = action;
}
