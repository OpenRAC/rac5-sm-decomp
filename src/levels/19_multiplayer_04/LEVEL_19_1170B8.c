/* RAC5 role
 * Symbol: func_1170B8
 * Name: ResetPlayerCamera
 * Kind: descriptive
 * Subsystem: Multiplayer / Camera
 * Confidence: high
 * Behavior: Places the camera of a player at once: it selects the viewport
 *   of the player, aims at a point 0.4 above the player position, turns to the
 *   player's facing and sets distance, blend and limit values with a priority
 *   of 1000.
 * Evidence: func_113490 returns the player of an index, func_002D68 snaps
 *   the camera target when its last argument is 1, func_0034B0 computes a
 *   heading with atan2f, and LEVEL_16:0x114300 calls it when a player
 *   respawns. The meaning of the values passed to func_0035C0, func_003590 and
 *   func_003568 is not established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x1170B8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x1170B8 */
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

extern void *func_113490(int index);
extern void func_037058(Player *player);
extern void func_003480(void *first, void *second, float x, float y);
extern void func_002D68(float rate, Vec3 *pos, int snap);
extern void func_0034B0(float *heading, void *first, void *second, float scale);
extern void func_0035C0(int a, float value, int b);
extern void func_003590(int a, float value, int b);
extern void func_003568(int a, float value, int b);
extern void func_037030(void *value);

static inline void AddScaled(Vec3 *out, Vec3 *a, Vec3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

void func_1170B8(int index)
{
    Player *player = (Player *)func_113490(index);
    Vec3 *forward = &player->forward;
    Vec3 target;

    func_037058(player);
    AddScaled(&target, &player->position, &player->up, 0.4f);
    func_003480((void *)1000, (void *)3, 0.4f, 1.0f);
    func_002D68(0.0f, &target, 1);
    func_0034B0(&forward->x, (void *)1000, (void *)3, 1.0f);
    func_0035C0(1000, 1.0f, 3);
    func_003590(1000, 1.0f, 3);
    func_003568(1000, 1.0f, 3);
    func_037030((void *)1);
}
