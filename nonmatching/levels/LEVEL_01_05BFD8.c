/* Divpad GCC and SN link: 1580 of 1640 bytes, first differing word at
 * +0x00. Retry with qualified controls for the state branches and signed
 * remainders around the short-spray path.
 */

/* USA Pokitaru player transition state update. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 xyz;
    float w;
} Vec4;

typedef struct {
    char pad00[0x20];
    Vec3 direction;
    char pad2C[4];
    Vec3 position;
    char pad3C[0x584 - 0x3C];
    int state;
    float entry_timer;
    float travel_timer;
    float spray_timer;
} Player;

typedef struct {
    Vec4 rows[4];
} Transform;

typedef struct TransitionSettings TransitionSettings;
typedef struct Effect Effect;

struct Effect {
    void (*update)(Effect *);
    char pad04[0x58 - 4];
    float offset_x, offset_z;
};

extern Vec3 D_001F48A8;
extern TransitionSettings D_001F4840;
extern float D_00217DC0[16];

extern char *func_0011D8(void);
extern void func_05C678(Player *, const Vec3 *, const Vec3 *, const TransitionSettings *, float);
extern void func_05BF90(Effect *);
extern void func_0DC120(int, const Vec3 *, unsigned int, int, int, int, unsigned int,
                        float, float, float);
extern Effect *func_0E3820(int, const Vec3 *, const Vec4 *, unsigned int,
                           int, int, int, int, unsigned short, unsigned char,
                           float, float, float, float, float, float, float);
extern int rand(void);
extern float sqrtf(float);
extern void *memset(void *, int, unsigned int);

void func_05BFD8(Player *player)
{
    Vec3 position;
    Vec4 velocity;
    Effect *effect;
    float lifetime, fade_time;

    switch (player->state) {
    case 1:
        position.x = player->position.x + D_001F48A8.x;
        position.y = player->position.y + D_001F48A8.y;
        position.z = player->position.z + D_001F48A8.z;
        func_05C678(player, &position, &player->direction, &D_001F4840,
                    1.0f - (player->entry_timer / 90.001793f));
        player->entry_timer -= 1.0f;
        if (player->entry_timer <= 0.0f) {
            player->entry_timer = 0.0f;
            player->travel_timer = 30.000597f;
            player->state = 2;
        }
        if (!(player->entry_timer < 40.000797f) || rand() % 3 != 0)
            return;
        break;

    case 2:
        {
            const Transform *target;
            Vec3 delta;
            float distance_squared, remaining;

            position.x = player->position.x + D_001F48A8.x;
            position.y = player->position.y + D_001F48A8.y;
            position.z = player->position.z + D_001F48A8.z;
            remaining = player->travel_timer / 30.000597f;
            if (func_0011D8())
                target = (const Transform *)func_0011D8();
            else
                target = (const Transform *)D_00217DC0;

            delta.x = position.x - target->rows[3].xyz.x;
            delta.y = position.y - target->rows[3].xyz.y;
            delta.z = position.z - target->rows[3].xyz.z;
            distance_squared = (delta.x * delta.x + delta.y * delta.y) + delta.z * delta.z;
            if (!(distance_squared < 2.384185791e-7f)) {
                float factor = 2.0f / sqrtf(distance_squared);
                delta.x *= factor;
                delta.y *= factor;
                delta.z *= factor;
            }

            remaining = 1.0f - remaining;
            position.x += ((delta.x + target->rows[3].xyz.x) - position.x) * remaining;
            position.y += ((delta.y + target->rows[3].xyz.y) - position.y) * remaining;
            position.z += ((delta.z + target->rows[3].xyz.z) - position.z) * remaining;
            func_05C678(player, &position, &player->direction, &D_001F4840, 1.0f);

            player->travel_timer -= 1.0f;
            if (player->travel_timer <= 0.0f) {
                func_0DC120(0, 0, 0xFFFFFFFFu, 0, 7, 0, 0xFFFFFFFFu, 5.0f, 0.0f, 0.75f);
                player->state = 3;
                player->travel_timer = 0.0f;
                player->spray_timer = 50.000996f;
                return;
            }
            if (rand() % 2 != 0)
                return;
        }
        break;

    case 3:
        goto emit;

    default:
        return;
    }

    player->spray_timer = 4.0000796f;

emit:
    position = player->position;
    position.x += (float)rand() * 0.0000000004656612873f * 0.6f - 0.3f;
    position.z += (float)rand() * 0.0000000004656612873f * 0.6f - 0.3f;
    memset(&velocity, 0, sizeof(velocity));
    velocity.xyz.y = 0.015000001f;

    lifetime = (float)rand() * 0.0000000004656612873f * 70.001396f + 20.000399f;
    fade_time = lifetime - 10.000199f;
    effect = func_0E3820(1, &position, &velocity, 0xFFFF4020u, 3, 2, 1, 0, 0, 0,
                         0.05f, 0.0f, lifetime, fade_time, 0.050000004f, 0.0f, 1.0f);
    if (effect) {
        effect->update = func_05BF90;
        effect->offset_x = position.x - player->position.x;
        effect->offset_z = position.z - player->position.z;
    }

    effect = func_0E3820(0, &position, &velocity, 0x99FFC0A0u, 1, 39, 1, 0, 0, 0,
                         0.035f, 0.0f, lifetime, fade_time, -0.025000002f, 0.0f, 1.0f);
    if (effect) {
        effect->update = func_05BF90;
        effect->offset_x = position.x - player->position.x;
        effect->offset_z = position.z - player->position.z;
    }

    player->spray_timer -= 1.0f;
    if (player->spray_timer <= 0.0f) {
        player->spray_timer = 0.0f;
        player->state = 0;
    }
}
