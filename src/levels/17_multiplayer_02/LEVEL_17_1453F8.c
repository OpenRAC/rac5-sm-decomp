/* RAC5 role
 * Symbol: func_1453F8
 * Name: ArrangeFollowerRings
 * Kind: inferred
 * Subsystem: Multiplayer / Follower formation
 * Confidence: medium
 * Behavior: Places the members of a group of up to twelve followers around a
 *   center. It sorts the members by a flag into an inner and an outer ring
 *   with their current angles, spreads the angles and writes a goal point on
 *   the ring radius for each member; the inner radius is increased while the
 *   player is in state 0x23. Inner members whose goal is not reachable lose
 *   the flag and move to the outer ring. The outer goals are then corrected
 *   for collisions and stored back.
 * Evidence: func_146AA0 writes center plus radius times cosine and sine of
 *   the angles into the goal points, func_02E100 tests a position and
 *   func_02E1D8 corrects it. func_145AC0 receives a spacing of 45 degrees for
 *   the inner and 22.5 degrees for the outer ring. The caller creates one
 *   member and calls this function. The kind of follower is unknown.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x1453F8; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x1453F8 */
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

typedef struct Point {
    float x;
    float z;
} Point;

typedef struct Body {
    char pad_00[0x30];
    Vec3 position_30;
} Body;

typedef struct Slot {
    Body *body_00;
    Point *goal_04;
    char pad_08[0x10];
    unsigned char flags_18;
    char pad_19[3];
} Slot;

typedef struct Group {
    Slot slots_000[12];
    char pad_150[0x400 - 0x150];
    int inner_400;
    int outer_404;
    unsigned char used_408;
} Group;

typedef struct Config {
    char pad_00[8];
    float inner_radius_08;
    float outer_radius_0C;
} Config;

typedef struct Player {
    char pad_000[0x100];
    short state_100;
} Player;

/* The used count of the group is copied into this local record and not read again. */
typedef struct Usage {
    unsigned int used;
    unsigned int limit;
} Usage;

extern Player D_001D5390;

extern float atan2f(float y, float x);
extern float func_05D418(Player *player);
extern void func_145AC0(float *angles, Slot **slots, unsigned int count, int *phase, float spacing);
extern void func_146AA0(Slot **slots, float *angles, unsigned int count, Vec3 *center, float radius);
extern int func_02E100(Point *goal, Vec4 *position, int check, float height);
extern int func_1457A8(Slot *slot, float *angles, unsigned int count, unsigned int index, Vec3 *center, float radius);
extern int func_02E1D8(Point *goal, Vec4 *position, int check);

static inline int IsRiding(const Player *player)
{
    return player->state_100 == 0x23;
}

void func_1453F8(Group *group, Config *config, int unused, Vec3 *center)
{
    Usage usage;
    float inner_angles[12];
    float used_angles[12];
    Slot *inner[12];
    float outer_angles[12];
    Slot *outer[12];
    Vec4 position;
    unsigned int inner_count = 0;
    unsigned int outer_count = 0;
    unsigned int i;
    unsigned int j;
    float radius;
    float angle;

    usage.used = group->used_408;
    for (i = 0; i < 12; i++) {
        Slot *slot = &group->slots_000[i];

        if (slot->body_00 != 0) {
            float dx = slot->body_00->position_30.x - center->x;
            float dz = slot->body_00->position_30.z - center->z;

            if (slot->flags_18 & 2) {
                inner[inner_count] = slot;
                angle = atan2f(dz, dx);
                inner_angles[inner_count] = angle;
                used_angles[inner_count] = angle;
                inner_count++;
            } else if (slot->flags_18 & 1) {
                outer[outer_count] = slot;
                outer_angles[outer_count] = atan2f(dz, dx);
                outer_count++;
            }
        }
    }
    radius = config->inner_radius_08 + (IsRiding(&D_001D5390) ? func_05D418(&D_001D5390) : 0.0f);
    func_145AC0(inner_angles, inner, inner_count, &group->inner_400, 0.785398185f);
    func_146AA0(inner, inner_angles, inner_count, center, radius);
    for (i = 0; i < inner_count; i++) {
        Slot *slot = inner[i];

        position.x = slot->goal_04->x;
        position.y = center->y;
        position.z = slot->goal_04->z;
        position.w = 0.0f;
        if (func_02E100(slot->goal_04, &position, 1, 2.1f) == 0 && func_1457A8(slot, inner_angles, inner_count, i, center, radius) == 0) {
            slot->flags_18 &= ~2;
            inner_count--;
            outer[outer_count] = slot;
            outer_angles[outer_count] = used_angles[i];
            outer_count++;
            inner[i] = inner[inner_count];
            inner_angles[i] = inner_angles[inner_count];
            used_angles[i] = used_angles[inner_count];
            i--;
        }
    }
    if (outer_count != 0) {
        func_145AC0(outer_angles, outer, outer_count, &group->outer_404, 0.392699093f);
        func_146AA0(outer, outer_angles, outer_count, center, config->outer_radius_0C);
        for (j = 0; j < outer_count; j++) {
            Slot *slot = outer[j];
            Point *goal = slot->goal_04;

            position.x = goal->x;
            position.z = goal->z;
            position.y = slot->body_00->position_30.y;
            func_02E1D8(slot->goal_04, &position, 1);
            goal->x = position.x;
            goal->z = position.z;
        }
    }
}
