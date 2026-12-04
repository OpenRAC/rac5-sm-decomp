/* USA LEVEL_08.REL 0x1B48D8.
 * Profile gnu-ee-trial-divpad-blockmove linked 876/880 bytes.
 * 213 differing words, starting at +0x4.
 * Next trial. Test the lifetime of the stack displacement vector and timer read
 * around the two 0274E8 calls. The branch-scheduled sqrtf and the signed class-
 * lookup loop can be compared independently.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad0[0x24];
    unsigned int type;
    char pad28[0x1C];
} Class;

typedef struct {
    char pad0[0x34];
    Class *classes;
    unsigned int count;
} ClassTable;

typedef struct {
    Vec3 destination;
    Vec3 velocity;
} BombState;

typedef struct {
    Vec3 right;
    float right_w;
    Vec3 up;
    float up_w;
    Vec3 forward;
    float forward_w;
    Vec3 origin;
    float origin_w;
    char pad40[0x18];
    BombState *state;
    char pad5C[0x14];
    float flight_time;
} Bomb;

typedef struct {
    char pad0[0x14];
    float volume, pitch, near_dist, far_dist;
} Sound;

typedef struct {
    char pad0[0x14];
    Sound *launch;
} BombSounds;

typedef struct Obj Obj;
typedef struct Voice Voice;
extern ClassTable *D_0024FC50;
extern float D_00261A40[16];
extern Vec3 D_00261B08;
extern float D_0026F9B8;
extern BombSounds D_003E7BA0;
extern Bomb *func_0844E0(Class *, unsigned int, const float *, int);
extern float func_0274E8(void);
extern void func_088940(Obj *, int, Voice **, int, int, int, unsigned char, int,
                        float, float, float, float);
extern float sqrtf(float);

void func_1B48D8(Vec3 *origin, Vec3 *destination)
{
    ClassTable *table = D_0024FC50;
    Class *class = 0;
    unsigned int i;
    Bomb *bomb;
    BombState *state;
    Sound *sound;
    float dx, dy, dz;
    float time, inv, length2;

    for (i = 0; i < table->count; ++i) {
        if (table->classes[i].type == 0xB54329D2) {
            class = &table->classes[i];
            break;
        }
    }
    bomb = class ? func_0844E0(class, 0xB54329D2, D_00261A40, 0xFF) : 0;
    state = bomb->state;
    state->destination.x = destination->x;
    state->destination.y = destination->y;
    state->destination.z = destination->z;
    bomb->origin.x = origin->x;
    bomb->origin.y = origin->y;
    bomb->origin.z = origin->z;

    dz = destination->z - origin->z;
    dx = destination->x - origin->x;
    dy = destination->y - origin->y;
    time = D_0026F9B8 / func_0274E8();
    inv = 1.0f / time;
    state->velocity.y = dy / time + time * 0.005555556f;
    state->velocity.x = inv * dx;
    state->velocity.z = inv * dz;
    bomb->flight_time = D_0026F9B8 / func_0274E8();

    bomb->right.x = D_00261B08.y * state->velocity.z - D_00261B08.z * state->velocity.y;
    bomb->right.y = D_00261B08.z * state->velocity.x - D_00261B08.x * state->velocity.z;
    bomb->right.z = D_00261B08.x * state->velocity.y - D_00261B08.y * state->velocity.x;
    length2 = bomb->right.x * bomb->right.x + bomb->right.y * bomb->right.y
            + bomb->right.z * bomb->right.z;
    if (!(length2 < 2.384185791015625e-7f)) {
        inv = 1.0f / sqrtf(length2);
        bomb->right.x *= inv;
        bomb->right.z *= inv;
        bomb->right.y *= inv;
    }
    bomb->up.x = D_00261B08.x;
    bomb->up.y = D_00261B08.y;
    bomb->up.z = D_00261B08.z;
    bomb->forward.x = bomb->right.y * D_00261B08.z - bomb->right.z * D_00261B08.y;
    bomb->forward.y = bomb->right.z * D_00261B08.x - bomb->right.x * D_00261B08.z;
    bomb->forward.z = bomb->right.x * D_00261B08.y - bomb->right.y * D_00261B08.x;

    sound = D_003E7BA0.launch;
    if (sound != 0) {
        func_088940((Obj *)bomb, (int)sound, 0, 0, 0, 0, 0, 1,
                    sound->volume, sound->pitch, sound->near_dist, sound->far_dist);
    }
}
