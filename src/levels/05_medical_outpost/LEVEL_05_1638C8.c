/* RAC5 role
 * Symbol: func_1638C8
 * Name: HitExplodeSprout
 * Kind: descriptive
 * Subsystem: Moby / ExplodeSprout
 * Confidence: medium
 * Behavior: Damage callback of the exploding sprout. It returns 1 when the
 *   sprout is already in state 4, and enters state 4 and returns 3 when there
 *   is no attacker or the attacker is of kind 9 or 1. Otherwise, for damage
 *   kinds other than 6 and 7 and a hit close to its center in the horizontal
 *   plane, it enters state 2, starts one of two animations by the side of the
 *   player, and either starts an effect at a point of the model or throws an
 *   object. The throw goes to a configured target within a cone around the
 *   player's view, along that view, or along the velocity of the attacker.
 * Evidence: The address stands in the class data next to the ExplodeSprout
 *   callbacks LEVEL_02:0x1845C0 and LEVEL_02:0x1847D0. func_121920 transforms
 *   a model point, func_070288 starts the effect with a matrix at that point,
 *   and func_1317F0 is empty in this level, where nothing is thrown; the same
 *   function creates and throws the object in LEVEL_02. The meaning of the
 *   attacker name 0x9707D8E6 is not known.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x1638C8; one complete USA placement
 */

/* LEVEL_05.REL:0x1638C8 */
extern float sqrtf(float x);

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float z;
} Vec2;

typedef struct {
    Vec3 right;
    float w0;
    Vec3 up;
    float w1;
    Vec3 front;
    float w2;
    Vec3 pos;
    float w3;
} Matrix;

typedef struct {
    char pad_00[4];
    char *joints;
} Skeleton;

typedef struct {
    char pad_00[0x10];
    Skeleton *skeleton;
    char pad_14[0x20];
} Model;

typedef struct {
    char pad_00[4];
    Model *models;
    char pad_08[0x1C];
    unsigned int name;
    char pad_28[0x17];
    unsigned char kind;
} Info;

typedef struct Object Object;

typedef struct {
    Object *owner;
} Link;

typedef struct {
    Object *targets[2];
    int pad_08;
    float angle;
} Config;

struct Object {
    Matrix matrix;
    Info *info;
    unsigned char model;
    unsigned char state;
    char pad_46[0xE];
    void *data;
    char pad_58[0x1C];
    unsigned short timer;
};

typedef struct {
    char pad_0000[0x1C6C];
    int mode;
} Game;

extern Matrix D_00220E40;
extern Vec3 D_0020ED40;
extern char D_00225A50[];
extern char D_001FE130[];
extern unsigned short D_001F6888;
extern Game *D_001E332C;

extern void func_121920(Vec3 *out, Matrix *matrix, Vec3 *point);
extern void func_07A398(Object *object, unsigned int animation, float x, int a, int b, float y);
extern float func_07A118(void *object);
extern void func_1B7230(Object *object, Vec3 *out);
extern void func_1317F0(Object *thrower, Vec3 *pos, Vec2 *dir, float angle);
extern void func_17BF40(Object *thrower, Vec3 *pos, Vec2 *dir, float angle, Object *target);
extern void func_070288(Matrix *matrix, char *a, char *b);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float Dot(const Vec2 *a, const Vec2 *b)
{
    return a->x * b->x + a->z * b->z;
}

static inline void Normalize(Vec2 *v)
{
    float square = v->x * v->x + v->z * v->z;
    float k = 1.0f;

    if (square < 2.384185791015625e-07f)
        return;
    square = k / Sqrt(square);
    v->x = square * v->x;
    v->z = square * v->z;
}

static inline void SubXZ(Vec2 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->z = a->z - b->z;
}

static inline void SetMatrix(Matrix *d, float fx, float fy, float fz, float fw, float rx, float ry, float rz, float rw, float ux, float uy, float uz, float uw, float px, float py, float pz, float pw)
{
    d->front.x = fx;
    d->front.y = fy;
    d->front.z = fz;
    d->w2 = fw;
    d->right.x = rx;
    d->right.y = ry;
    d->right.z = rz;
    d->w0 = rw;
    d->up.x = ux;
    d->up.y = uy;
    d->up.z = uz;
    d->w1 = uw;
    d->w3 = pw;
    d->pos.x = px;
    d->pos.y = py;
    d->pos.z = pz;
}

static inline void Explode(Object *object, const Vec3 *pos)
{
    Matrix matrix;

    SetMatrix(&matrix, object->matrix.front.x, object->matrix.front.y, object->matrix.front.z, object->matrix.w2, object->matrix.right.x, object->matrix.right.y, object->matrix.right.z, object->matrix.w0, object->matrix.up.x, object->matrix.up.y, object->matrix.up.z, object->matrix.w1, pos->x, pos->y, pos->z, object->matrix.w3);
    func_070288(&matrix, D_00225A50, D_001FE130);
}

static inline void SetXZ(Vec2 *d, float x, float z)
{
    d->x = x;
    d->z = z;
}

int func_1638C8(Object *object, int kind, int a2, Vec3 *hit, int a4, Object *attacker)
{
    Vec3 center;
    Vec2 to_player;
    Vec3 hand;
    int state;
    Matrix *player;

    if (object->state == 4)
        return 1;
    if (attacker == 0 || attacker->info->kind == 9 || attacker->info->kind == 1) {
        object->state = 4;
        func_07A398(object, 4, 0.15f, 0, 1, 0.0f);
        return 3;
    }
    if (kind == 6 || kind == 7)
        return 0;
    func_121920(&center, &object->matrix, (Vec3 *)(object->info->models[object->model].skeleton->joints + 0x2C));
    if ((hit->x - center.x) * (hit->x - center.x) + (hit->z - center.z) * (hit->z - center.z) <= 2.25f) {
        state = object->state;
        object->timer = D_001F6888;
        object->state = 2;
        player = &D_00220E40;
        SubXZ(&to_player, &player->pos, &object->matrix.pos);
        if (object->matrix.front.z * to_player.x - object->matrix.front.x * to_player.z < 0.0f)
            func_07A398(object, 1, 0.15f, 0, 1, 0.0f);
        else
            func_07A398(object, 2, 0.15f, 0, 1, 0.0f);
        func_121920(&hand, &object->matrix, &D_0020ED40);
        if (attacker->info->name != 0x9707D8E6 || state == 2 || state == 3) {
            Explode(object, &hand);
        } else {
            Link *link = object->data;
            Vec2 dir;
            unsigned int i;

            if (func_07A118(attacker) <= 0.26666668f) {
                Vec2 *aim;

                SetXZ(&dir, player->front.x, player->front.z);
                for (i = 0; i < 2; i++) {
                    Object *target = ((Config *)link->owner->data)->targets[i];

                    if (target != 0) {
                        Vec2 to_target;

                        SubXZ(&to_target, &target->matrix.pos, &hand);
                        Normalize(&to_target);
                        if (Dot(&to_target, &dir) >= 0.7f) {
                            dir.x = to_target.x;
                            dir.z = to_target.z;
                            break;
                        }
                    }
                }
                aim = &dir;
                if (D_001E332C->mode == 5)
                    func_17BF40(object, &hand, aim, ((Config *)link->owner->data)->angle, ((Config *)link->owner->data)->targets[0]);
                else
                    func_1317F0(object, &hand, aim, ((Config *)link->owner->data)->angle);
            } else {
                Vec3 velocity;

                func_1B7230(attacker, &velocity);
                dir.x = velocity.x;
                dir.z = velocity.z;
                Normalize(&dir);
                if (D_001E332C->mode == 5)
                    func_17BF40(object, &hand, &dir, ((Config *)link->owner->data)->angle, ((Config *)link->owner->data)->targets[0]);
                else
                    func_1317F0(object, &hand, &dir, ((Config *)link->owner->data)->angle);
            }
        }
    }
    return 0;
}
