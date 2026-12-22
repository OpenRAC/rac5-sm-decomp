/* RAC5 role
 * Symbol: func_04DA10
 * Name: FindNextGrindRail
 * Kind: descriptive
 * Subsystem: Player / Grind rails
 * Confidence: medium
 * Behavior: Looks for another path that the player can move to. It checks up
 *   to 20 paths of the current path set (19 when the player is not on one
 *   yet), skips the current one and takes the closest point within 6 units.
 *   The point must be on the wanted side of the player (right for mode 1, left
 *   for mode 2), must not be on the last segment, and the path must run in the
 *   forward direction of the player. For the nearest such path it stores the
 *   index, the segment, the distance inside the segment, the length up to the
 *   segment and their sum, and returns 1; otherwise it returns 0.
 * Evidence: func_013060 finds the closest point of a path and func_04C8C0
 *   sums segment lengths. The set is read from an actor at 0xCA4 of the player
 *   and the results are the fields 0xC88 to 0xC94 and 0xCC8. Called by
 *   LEVEL_01:0x057F84. That the paths are grind rails is inferred from this
 *   use, not from a name.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x04DA10; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x04DA10 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 v;
    float w;
} Vec4;

typedef struct {
    int at_00;
    Vec4 *points;
    char pad_08[0xC];
    unsigned short count;
} Path;

typedef struct {
    char pad_00[0x18];
    Path *paths[20];
} RailSet;

typedef struct {
    char pad_00[0x54];
    RailSet *rails;
} RailActor;

typedef struct {
    Vec4 right;
    char pad_010[0x10];
    Vec4 forward;
    Vec4 position;
    char pad_040[0xC48];
    int segment;
    float along;
    float start;
    float distance;
    char pad_C98[0xC];
    RailActor *rail_actor;
    char pad_CA8[0x20];
    int rail;
    char pad_CCC[0x18];
    int side;
} Player;

extern int func_013060(Vec3 *out, Path *path, Vec3 *position, int *segment, float *along, Vec3 *direction, float *limit);
extern float func_04C8C0(Path *path, int segment, float start);

static __inline__ void Sub3(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ float Dot3(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

int func_04DA10(Player *player)
{
    RailSet *rails;
    int count;
    int i;
    int best;
    int best_segment;
    float best_along;
    Vec3 hit;
    Vec3 offset;
    Vec3 step;
    int segment;
    float along;
    float limit;

    if (player->rail_actor == 0)
        return 0;
    rails = player->rail_actor->rails;
    count = player->rail >= 0 ? 0x14 : 0x13;
    limit = 36.0f;
    best = -1;
    best_along = 1000000000.0f;
    best_segment = -1;
    for (i = 0; i < count; i++) {
        if (rails->paths[i] != 0 && i != player->rail
            && func_013060(&hit, rails->paths[i], &player->position.v, &segment, &along, &player->forward.v, &limit)) {
            Path *path = rails->paths[i];
            float side;

            Sub3(&offset, &hit, &player->position.v);
            side = 0.0f;
            if (player->side == 2)
                side = -Dot3(&offset, &player->right.v);
            else if (player->side == 1)
                side = Dot3(&offset, &player->right.v);
            if (side > 0.0f && segment != path->count - 1) {
                Sub3(&step, &path->points[segment + 1].v, &path->points[segment].v);
                if (!(Dot3(&step, &player->forward.v) <= 0.0f)) {
                    float squared = Dot3(&offset, &offset);

                    if (squared < limit) {
                        limit = squared;
                        best_segment = segment;
                        best_along = along;
                        best = i;
                    }
                }
            }
        }
    }
    if (best >= 0)
        i = best;
    else
        return 0;
    player->along = best_along;
    player->segment = best_segment;
    player->rail = i;
    player->start = func_04C8C0(rails->paths[i], best_segment, 0.0f);
    player->distance = player->start + player->along;
    return 1;
}
