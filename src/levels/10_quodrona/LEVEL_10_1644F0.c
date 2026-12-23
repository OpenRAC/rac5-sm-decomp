/* RAC5 role
 * Symbol: func_1644F0
 * Name: UpdateObjectState
 * Kind: inferred
 * Subsystem: Moby / State
 * Confidence: medium
 * Behavior: Runs one step of a nine-state behaviour. State 1 waits for a
 *   timer, state 2 returns while the player is outside a volume and otherwise
 *   starts an attack when the cooldown is over and the object faces him, or
 *   leaves the state when he is more than 7 units away. State 3 ends when he
 *   is closer than 5 units, states 4, 5, 6 and 8 wait for the end of the
 *   animation, and state 7 moves the body until the collision routine reports
 *   a hit.
 * Evidence: The state byte at 0x45 selects the case and func_164290 is the
 *   state change routine of the same object. func_019938 copies the player
 *   position, func_084D08 tests a point against a volume, func_07D0E8 reports
 *   the end of the animation and func_1D2060 moves the body with collision.
 *   The class of the object and the original state names are unknown.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1644F0; one complete USA placement
 */

/* LEVEL_10.REL:0x1644F0 */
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

typedef struct Settings {
    char pad00[0x2C];
    void *volume;
} Settings;

typedef struct Data {
    char pad00[0x30];
    char mover[0x20];
    float cooldown;
    float facing;
    char pad58[4];
    int animation;
} Data;

typedef struct Moby {
    char pad00[0x30];
    Vec3 position;
    char pad3C[9];
    unsigned char state;
    char pad46[0xE];
    Settings *settings;
    Data *data;
    char pad5C[0x14];
    float timer;
} Moby;

extern float sqrtf(float value);
extern void func_019938(Vec4 *out);
extern int func_084D08(void *volume, Vec4 *point);
extern int func_07D0E8(Moby *moby, int next);
extern void func_164290(Moby *moby, unsigned char state);
extern void func_1651D8(Moby *moby, int animation, float blend);
extern int func_1D2060(char *mover, Moby *moby, float height);

static __inline__ void Subtract(Vec4 *v, Vec3 *other)
{
    v->x -= other->x;
    v->y -= other->y;
    v->z -= other->z;
}

static __inline__ float Normalize(Vec4 *v)
{
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (squared < 2.3841858e-07f)
        return 0.0f;
    length = sqrtf(squared);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
    return length;
}

static __inline__ float PlayerOffset(Vec3 *position, Vec4 *offset)
{
    func_019938(offset);
    Subtract(offset, position);
    return Normalize(offset);
}

void func_1644F0(Moby *moby)
{
    Settings *settings = moby->settings;
    Data *data = moby->data;
    Vec4 player;

    switch (moby->state) {
    case 0:
        func_164290(moby, 1);
        break;
    case 1:
        moby->timer -= 1.0f;
        if (moby->timer <= 0.0f)
            func_164290(moby, 3);
        break;
    case 2:
        func_019938(&player);
        if (func_084D08(settings->volume, &player)) {
            if (data->cooldown <= 0.0f && data->facing > 0.75f) {
                func_164290(moby, 4);
            } else {
                Vec4 offset;

                if (PlayerOffset(&moby->position, &offset) > 7.0f)
                    func_164290(moby, 3);
            }
        }
        break;
    case 3:
        if (PlayerOffset(&moby->position, &player) < 5.0f)
            func_164290(moby, 2);
        break;
    case 4:
        PlayerOffset(&moby->position, &player);
        if (func_07D0E8(moby, 0))
            func_164290(moby, 5);
        break;
    case 5:
        if (func_07D0E8(moby, 0))
            func_164290(moby, 6);
        break;
    case 6:
        PlayerOffset(&moby->position, &player);
        if (func_07D0E8(moby, 0))
            func_164290(moby, 2);
        break;
    case 7:
        if (data->animation == 7 && func_07D0E8(moby, 0))
            func_1651D8(moby, 8, 0.0f);
        if (func_1D2060(data->mover, moby, 0.5f))
            func_164290(moby, 8);
        break;
    case 8:
        if (func_07D0E8(moby, 0))
            func_164290(moby, 9);
        break;
    }
}
