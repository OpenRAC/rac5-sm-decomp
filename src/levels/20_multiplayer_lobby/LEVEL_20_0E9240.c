/* RAC5 role
 * Symbol: func_0E9240
 * Name: ResetPlayerCamera
 * Kind: descriptive
 * Subsystem: Multiplayer / Camera
 * Confidence: high
 * Behavior: Places the camera of a player at once: it selects the viewport
 *   of the player, aims at a point 0.4 above the player position, turns to the
 *   player's facing and sets distance, blend and limit values with a priority
 *   of 1000.
 * Evidence: func_0E5858 returns the player of an index, func_002D28 snaps
 *   the camera target when its last argument is 1, func_003470 computes a
 *   heading with atan2f, and LEVEL_16:0x114300 calls it when a player
 *   respawns. The meaning of the values passed to func_003580, func_003550 and
 *   func_003528 is not established.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0E9240; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0E9240 */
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

extern void *func_0E5858(int index);
extern void func_032060(Player *player);
extern void func_003440(void *first, void *second, float x, float y);
extern void func_002D28(float rate, Vec3 *pos, int snap);
extern void func_003470(float *heading, void *first, void *second, float scale);
extern void func_003580(int a, float value, int b);
extern void func_003550(int a, float value, int b);
extern void func_003528(int a, float value, int b);
extern void func_032038(void *value);

static inline void AddScaled(Vec3 *out, Vec3 *a, Vec3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

void func_0E9240(int index)
{
    Player *player = (Player *)func_0E5858(index);
    Vec3 *forward = &player->forward;
    Vec3 target;

    func_032060(player);
    AddScaled(&target, &player->position, &player->up, 0.4f);
    func_003440((void *)1000, (void *)3, 0.4f, 1.0f);
    func_002D28(0.0f, &target, 1);
    func_003470(&forward->x, (void *)1000, (void *)3, 1.0f);
    func_003580(1000, 1.0f, 3);
    func_003550(1000, 1.0f, 3);
    func_003528(1000, 1.0f, 3);
    func_032038((void *)1);
}
