/* RAC5 role
 * Symbol: func_115718
 * Name: ResetPlayerCamera
 * Kind: descriptive
 * Subsystem: Multiplayer / Camera
 * Confidence: high
 * Behavior: Places the camera of a player at once: it selects the viewport
 *   of the player, aims at a point 0.4 above the player position, turns to the
 *   player's facing and sets distance, blend and limit values with a priority
 *   of 1000.
 * Evidence: func_111AA0 returns the player of an index, func_002DD8 snaps
 *   the camera target when its last argument is 1, func_003520 computes a
 *   heading with atan2f, and LEVEL_16:0x114300 calls it when a player
 *   respawns. The meaning of the values passed to func_003630, func_003600 and
 *   func_0035D8 is not established.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x115718; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x115718 */
/* LEVEL_16.REL:0x116958 -- places the camera of a player at the player's position and turns it to the player's heading at once. */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad00[0x10];
    Vec3 up;
    char pad1C[4];
    Vec3 forward;
    char pad2C[4];
    Vec3 position;
} Player;

extern void *func_111AA0(int index);
extern void func_036608(Player *player);
extern void func_0034F0(void *first, void *second, float x, float y);
extern void func_002DD8(float rate, Vec3 *pos, int snap);
extern void func_003520(float *heading, void *first, void *second, float scale);
extern void func_003630(int a, float value, int b);
extern void func_003600(int a, float value, int b);
extern void func_0035D8(int a, float value, int b);
extern void func_0365E0(void *value);

static inline void AddScaled(Vec3 *out, Vec3 *a, Vec3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

void func_115718(int index)
{
    Player *player = (Player *)func_111AA0(index);
    Vec3 *forward = &player->forward;
    Vec3 target;

    func_036608(player);
    AddScaled(&target, &player->position, &player->up, 0.4f);
    func_0034F0((void *)1000, (void *)3, 0.4f, 1.0f);
    func_002DD8(0.0f, &target, 1);
    func_003520(&forward->x, (void *)1000, (void *)3, 1.0f);
    func_003630(1000, 1.0f, 3);
    func_003600(1000, 1.0f, 3);
    func_0035D8(1000, 1.0f, 3);
    func_0365E0((void *)1);
}
