/* RAC5 role
 * Symbol: func_170E58
 * Name: MiniTurret_Update
 * Kind: descriptive
 * Subsystem: Gadgets / MiniTurret
 * Confidence: high
 * Behavior: Runs one frame of a mini turret. States 0 and 1 are left to the
 *   deployment step. Later the life timer runs down and removes the turret at
 *   zero. With a target in view the turret turns toward it, fires when the
 *   reload time is over and is removed after its last shot when it has no shot
 *   counter. Without a target it searches the area again, and while idle it
 *   turns to random points and fires at them after a random pause. In state 4
 *   it tries up to ten random spots around its target and moves to the first
 *   one that is free and has ground below.
 * Evidence: The module names this callback MiniTurret::update; func_172D88
 *   returns the closest target of the group, func_171450 turns the matrix
 *   toward a point and reports whether it is still turning, func_1731B0
 *   creates the projectile, func_1088C8 and func_01E7C0 test the segment and
 *   the ground, and func_076D68 removes the object. What sets state 4 is
 *   unknown, and the state names are descriptive.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x170E58; one complete USA placement
 */

/* LEVEL_24.REL:0x170E58 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    char pad00[0xF8];
    int slot;
} Player;

typedef struct Moby Moby;

typedef struct {
    Player *player;
    Moby *target;
    void *group;
    char pad0C[4];
    float reload;
    char pad14[8];
    int shots;
    Vec3 look;
    float wait;
} Turret;

struct Moby {
    Matrix matrix;
    char pad40[5];
    unsigned char state;
    unsigned char idle;
    char pad47[0x11];
    Turret *data;
    char pad5C[0x14];
    float timer;
};

typedef struct {
    Vec3 from;
    Vec3 to;
    Vec3 delta;
} Segment;

typedef struct {
    char data[0x20];
} Contact;

typedef struct {
    char pad00[0x0C];
    float floor;
} World;

extern Vec3 D_001E8C08;
extern Vec4 D_001F1920;
extern World D_001FB5F8;

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern int func_01E7C0(float range, float *drop, Contact *contact, Vec3 *from, int mask, int flags);
extern int func_022C78(int slot, int bank);
extern void func_076D68(Moby *moby, int notify);
extern void func_07AE90(Moby *moby, Vec4 *out, int follow, int drift);
extern int func_1088C8(Segment *segment, int *hit);
extern void func_11BC98(Vec4 *out, Matrix *matrix, Vec4 *in);
extern int func_12B958(void);
extern int func_171450(Matrix *matrix, Vec4 *target, float step, float limit);
extern void func_171938(Moby *moby);
extern int func_171A38(Moby *moby);
extern void func_171A78(Moby *moby);
extern Moby *func_172D88(void *group, Moby *moby, float range, float limit);
extern void *func_1731B0(Matrix *matrix, float delay, Player *player);

static __inline__ void CopyMatrix(float *out, const float *in)
{
    out[8] = in[8];
    out[9] = in[9];
    out[10] = in[10];
    out[11] = in[11];
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
    out[3] = in[3];
    out[4] = in[4];
    out[5] = in[5];
    out[6] = in[6];
    out[7] = in[7];
    out[12] = in[12];
    out[13] = in[13];
    out[14] = in[14];
    out[15] = in[15];
}

static __inline__ void Copy3(Vec4 *out, Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddScaled(Vec3 *v, Vec3 *a, float scale)
{
    v->x += a->x * scale;
    v->y += a->y * scale;
    v->z += a->z * scale;
}

static __inline__ void SetSegment(Segment *segment, Vec4 *from, Vec3 *to)
{
    segment->from.x = from->x;
    segment->from.y = from->y;
    segment->from.z = from->z;
    segment->to.x = to->x;
    segment->to.y = to->y;
    segment->to.z = to->z;
    segment->delta.x = to->x - from->x;
    segment->delta.y = to->y - from->y;
    segment->delta.z = to->z - from->z;
}

static __inline__ void CountDown(float *timer)
{
    if (*timer != 0.0f) {
        *timer -= 1.0f;
        if (*timer < 0.0f)
            *timer = 0.0f;
    }
}

static __inline__ float RandomUnit(void)
{
    return (float)rand() * 4.656612873077393e-10f;
}

static __inline__ float RandomBetween(float low, float high)
{
    float span = high - low;

    return low + span * RandomUnit();
}

static __inline__ float RandomScaled(float scale)
{
    return (float)rand() * scale;
}

static __inline__ void SpotAround(Vec3 *spot, Vec4 *center, float radius)
{
    float y = 0.0f;
    float angle = RandomScaled(4.656612873077393e-10f) * 2.0f * 3.1415927f;

    spot->x = cosf(angle);
    spot->z = sinf(angle);
    spot->y = y;
    spot->x *= radius;
    spot->y *= radius;
    spot->z *= radius;
    spot->x = center->x + spot->x;
    spot->y = center->y + spot->y;
    spot->z = center->z + spot->z;
}

void func_170E58(Moby *moby)
{
    Turret *turret = moby->data;

    if (moby->state < 2) {
        func_171A78(moby);
        return;
    }
    moby->timer -= 1.0f;
    if (moby->timer <= 0.0f) {
        func_076D68(moby, 1);
        return;
    }
    CountDown(&turret->reload);
    if (moby->state == 4) {
        {
            Vec4 center;
            Vec3 spot;
            Segment segment;
            Contact contact;
            int hit;
            float drop;
            unsigned int i;

            func_07AE90(turret->target, &center, 0, 0);
            center.w = 1.0f;
            for (i = 0; i < 10; i++) {
                SpotAround(&spot, &center, 1.8f);
                SetSegment(&segment, &center, &spot);
                if (func_1088C8(&segment, &hit) == -1
                    && (unsigned char)func_01E7C0(spot.y - D_001FB5F8.floor, &drop, &contact, &spot, 0x38, 0)) {
                    AddScaled(&spot, &D_001E8C08, -drop + 0.7f);
                    Copy3(&moby->matrix.position, &spot);
                    moby->state = 3;
                    return;
                }
            }
            moby->state = 2;
        }
    } else if (!turret->target || !func_171A38(moby)) {
        moby->state = 2;
        turret->target = func_172D88(turret->group, moby, 10.0f, 0.9f);
        if (turret->target) {
            moby->state = 3;
            return;
        }
    } else {
        {
            Vec4 point;

            moby->state = 3;
            func_07AE90(turret->target, &point, 0, 0);
            point.w = 1.0f;
            if (func_171450(&moby->matrix, &point, 0.2f, 0.988f))
                return;
            if (turret->reload == 0.0f) {
                Matrix muzzle;

                CopyMatrix(&muzzle.right.x, &moby->matrix.right.x);
                func_11BC98(&muzzle.position, &moby->matrix, &D_001F1920);
                if (func_022C78(0xE, turret->player->slot))
                    func_1731B0(&muzzle, 0.0f, turret->player);
                else
                    ((void (*)(Matrix *matrix, Player *player, float delay))func_12B958)(&muzzle, turret->player, 0.0f);
                turret->reload = 10.0f;
                if (turret->shots == 0)
                    func_076D68(moby, 1);
            }
            return;
        }
    }
    if (moby->state == 2) {
        switch (moby->idle) {
        case 1: {
            {
                Vec4 point;

                Copy3(&point, &turret->look);
                point.w = 1.0f;
                if (!func_171450(&moby->matrix, &point, 0.05f, 0.999f)) {
                    Matrix muzzle;

                    CopyMatrix(&muzzle.right.x, &moby->matrix.right.x);
                    func_11BC98(&muzzle.position, &moby->matrix, &D_001F1920);
                    func_1731B0(&muzzle, 0.0f, turret->player);
                    turret->wait = RandomBetween(12.0f, 25.0f);
                    func_171938(moby);
                    moby->idle = 0;
                }
            }
            break;
        }
        case 0:
            turret->wait -= 1.0f;
            if (turret->wait <= 0.0f)
                moby->idle = 1;
            break;
        }
    }
}
