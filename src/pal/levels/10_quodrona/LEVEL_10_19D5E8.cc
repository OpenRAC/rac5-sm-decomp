/* RAC5 role
 * Symbol: func_19D5E8
 * Name: SetGiantState
 * Kind: descriptive
 * Subsystem: Quodrona / Boss
 * Confidence: medium
 * Behavior: Changes the state of a large enemy of Quodrona. Leaving the
 *   hidden state shows the enemy and its weapon object again and resets a 150
 *   unit timeout; the new state then selects the positional sound, the
 *   animation with its blend time and the counters. State 2 fires one shot
 *   from the left or right weapon matrix in turn, with a sound for the second
 *   one, state 7 drops six objects from offsets of each weapon matrix, and
 *   state 12 chooses a walking direction from the ground distance to the
 *   player, toward the player when far, away from the player when near and
 *   sideways between. The new state is stored in the byte at 0x45.
 * Evidence: LEVEL_10:0x19CC58 is the accepted initialiser of the same object
 *   and enters state 0 through this function. func_19D558 is the accepted
 *   sound switch, func_19D420 the accepted animation start, func_19FF60 and
 *   func_19FA30 the accepted spawners of the object class 0x4F2901B6,
 *   func_1A0F80 and func_1A0F90 the accepted getters of the two weapon
 *   matrices, and D_0023E540 is the player record. That the object is the end
 *   boss is inferred from its level and its calls.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x19EA98
 */

/* LEVEL_10.REL:0x19EA98 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    char pad_00[0x14];
    float near_distance;
    float far_distance;
    float volume;
    float pitch;
} Sound;

struct Voice;

typedef struct Object {
    Matrix transform;
    char pad_40[5];
    unsigned char state;
    unsigned char side;
    char pad_47[0xD];
    struct Settings *settings;
    struct State *data;
    char pad_5C[8];
    int flags;
    char pad_68[8];
    float timer;
} Object;

typedef struct Settings {
    char pad_00[0x2C];
    Object *linked;
} Settings;

typedef struct State {
    char pad_00[0x58];
    Object *weapon;
    int pad_5C;
    float timeout;
    int shots;
    char pad_68[8];
    int counter_70;
    int counter_74;
    char pad_78[4];
    Vec3 direction;
    char pad_88[0xC];
    float wait;
    float speed;
} State;

extern "C" {
extern Vec3 D_0022E2F8[6];
extern Vec3 D_0022E340[6];
extern Matrix D_0023E540;
extern Sound *D_003A02E0;

extern float sqrtf(float x);
extern void func_081000(Object *object, Sound *sound, Voice **voice, int loop, int context, int start, unsigned char priority, int fade, float near_distance, float far_distance, float volume, float pitch);
extern void func_0B3490(int active);
extern void func_1220E8(Matrix *matrix, float angle);
extern void func_123238(Matrix *out, Matrix *a, Matrix *b);
extern void func_123D68(Vec4 *out, const Matrix *matrix, const Vec3 *point);
extern void func_19D420(Object *object, int animation, float blend);
extern void func_19D558(Object *object, int mode);
extern Object *func_19FA30(Matrix *matrix, Object *source);
extern int func_19FF60(Matrix *matrix, Object *source);
extern Matrix *func_1A0F80(Object *weapon);
extern Matrix *func_1A0F90(Object *weapon);
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void CopyTransform(Matrix *out, const Matrix *in)
{
    out->forward.x = in->forward.x;
    out->forward.y = in->forward.y;
    out->forward.z = in->forward.z;
    out->forward.w = in->forward.w;
    out->right.x = in->right.x;
    out->right.y = in->right.y;
    out->right.z = in->right.z;
    out->right.w = in->right.w;
    out->up.x = in->up.x;
    out->up.y = in->up.y;
    out->up.z = in->up.z;
    out->up.w = in->up.w;
    out->position.x = in->position.x;
    out->position.y = in->position.y;
    out->position.z = in->position.z;
    out->position.w = in->position.w;
}

static inline void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline void Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float k;

    if (square < 2.384185791015625e-07f)
        return;
    length = Sqrt(square);
    k = 1.0f / length;
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static inline void GetDirection(Vec3 *out, const Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float k;

    if (square < 2.384185791015625e-07f)
        return;
    length = Sqrt(square);
    k = 1.0f / length;
    out->x = k * v->x;
    out->y = k * v->y;
    out->z = k * v->z;
}

static inline void Orthonormalize(Matrix *m)
{
    Normalize((Vec3 *)&m->forward);
    Cross((Vec3 *)&m->right, (Vec3 *)&m->up, (Vec3 *)&m->forward);
    m->right.w = 0.0f;
    Normalize((Vec3 *)&m->right);
    Cross((Vec3 *)&m->up, (Vec3 *)&m->forward, (Vec3 *)&m->right);
    m->up.w = 0.0f;
}

static inline void Subtract(Vec3 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Negate(Vec3 *out, const Vec3 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

extern "C" void func_19D5E8(Object *object, unsigned char state)
{
    Settings *settings = object->settings;
    State *data = object->data;

    switch (object->state) {
    case 0:
        object->flags &= ~0x20;
        data->weapon->flags &= ~0x20;
        data->timeout = 125.0f;
        func_0B3490(0);
        break;
    case 2:
    case 7:
        data->timeout = 125.0f;
        break;
    }

    switch (state) {
    case 0:
        func_19D558(object, 1);
        object->flags |= 0x20;
        data->weapon->flags |= 0x20;
        func_19D420(object, 25, 0.0f);
        break;
    case 1:
        func_19D558(object, 1);
        func_19D420(object, 25, 0.15000000596046448f);
        break;
    case 2:
        func_19D558(object, 1);
        if (object->state == 2) {
            object->side = 1 - object->side;
            data->shots--;
        } else {
            object->side = 0;
            data->shots = 12;
        }
        func_19D420(object, 27, 0.15000000596046448f);
        if (data->weapon && (unsigned int)data->shots <= 10) {
            if (object->side) {
                Matrix *hand = func_1A0F80(data->weapon);

                if (hand) {
                    Matrix muzzle;
                    Matrix turn;

                    CopyTransform(&muzzle, hand);
                    Orthonormalize(&muzzle);
                    func_1220E8(&turn, 1.5707963705062866f);
                    func_123238(&muzzle, &turn, &muzzle);
                    func_123D68(&muzzle.position, hand, D_0022E2F8);
                    func_19FF60(&muzzle, object);
                }
            } else {
                Matrix *hand = func_1A0F90(data->weapon);

                if (hand) {
                    Matrix muzzle;
                    Matrix turn;

                    CopyTransform(&muzzle, hand);
                    Orthonormalize(&muzzle);
                    func_1220E8(&turn, 1.5707963705062866f);
                    func_123238(&muzzle, &turn, &muzzle);
                    func_123D68(&muzzle.position, hand, D_0022E340);
                    if (func_19FF60(&muzzle, object)) {
                        Sound *sound = D_003A02E0;

                        if (sound)
                            func_081000(object, sound, 0, 0, 0, 0, 0, 1, sound->near_distance, sound->far_distance, sound->volume, sound->pitch);
                    }
                }
            }
        }
        break;
    case 3:
        func_19D558(object, 1);
        func_19D420(object, 26, 0.15000000596046448f);
        break;
    case 4:
        func_19D558(object, 1);
        data->wait = 50.0f;
        func_19D420(object, 28, 0.15000000596046448f);
        break;
    case 5:
        func_19D558(object, 1);
        func_19D420(object, 31, 0.15000000596046448f);
        func_19D558(object, 1);
        break;
    case 6:
        func_19D558(object, 0);
        if (object->state == 9)
            func_19D420(object, 30, 0.5f);
        else
            func_19D420(object, 30, 0.15000000596046448f);
        break;
    case 7:
        func_19D558(object, 0);
        func_19D420(object, 32, 0.15000000596046448f);
        if (data->weapon) {
            Matrix *hand = func_1A0F80(data->weapon);

            if (hand) {
                Matrix muzzle;
                Matrix turn;

                CopyTransform(&muzzle, hand);
                Orthonormalize(&muzzle);
                func_1220E8(&turn, 1.5707963705062866f);
                func_123238(&muzzle, &turn, &muzzle);
                for (int i = 0; i < 6; i++) {
                    func_123D68(&muzzle.position, hand, &D_0022E2F8[i]);
                    func_19FA30(&muzzle, object);
                }
            }
            hand = func_1A0F90(data->weapon);
            if (hand) {
                Matrix muzzle;
                Matrix turn;

                CopyTransform(&muzzle, hand);
                Orthonormalize(&muzzle);
                func_1220E8(&turn, 1.5707963705062866f);
                func_123238(&muzzle, &turn, &muzzle);
                for (int i = 0; i < 6; i++) {
                    func_123D68(&muzzle.position, hand, &D_0022E340[i]);
                    func_19FA30(&muzzle, object);
                }
            }
        }
        break;
    case 8:
        func_19D558(object, 0);
        data->wait = 50.0f;
        func_19D420(object, 33, 0.15000000596046448f);
        break;
    case 9:
        func_19D558(object, 0);
        data->wait = 50.0f;
        data->speed = (2.0f * STEP);
        func_19D420(object, 34, 0.15000000596046448f);
        object->timer = 25.0f;
        break;
    case 10:
        func_19D558(object, 0);
        func_19D420(object, 29, 0.15000000596046448f);
        data->counter_70 = 0;
        data->counter_74 = 0;
        break;
    case 11:
        func_19D558(object, 0);
        func_19D420(object, 30, 0.15000000596046448f);
        break;
    case 12: {
        Matrix *player;
        Vec3 offset;
        float distance;

        func_19D558(object, 0);
        func_19D420(object, 29, 0.15000000596046448f);
        object->timer = 25.0f;
        player = &D_0023E540;
        Subtract(&offset, &player->position, &object->transform.position);
        distance = offset.x * offset.x + offset.z * offset.z;
        if (distance > 1225.0f) {
            GetDirection(&data->direction, &offset);
        } else if (distance < 400.0f) {
            GetDirection(&data->direction, &offset);
            Negate(&data->direction, &data->direction);
        } else {
            Cross(&offset, (Vec3 *)&player->forward, &offset);
            if (offset.y > 0.0f)
                Copy(&data->direction, (Vec3 *)&player->right);
            else
                Negate(&data->direction, (Vec3 *)&player->right);
        }
        break;
    }
    case 13:
        object->flags &= ~0x200000;
        if (settings->linked)
            settings->linked->flags |= 0x200000;
        break;
    }
    object->state = state;
}
