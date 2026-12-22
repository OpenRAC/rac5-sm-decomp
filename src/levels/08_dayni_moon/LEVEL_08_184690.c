/* RAC5 role
 * Symbol: func_184690
 * Name: PlaceGroupMembers
 * Kind: descriptive
 * Subsystem: AI / Group positions
 * Confidence: high
 * Behavior: Splits the twelve slots of a group by their flags into an inner
 *   and an outer circle around a point, starting from the angle of each
 *   member's actor, spreads the angles of each circle and stores the places. A
 *   member whose inner place is not usable and who finds no free angle moves
 *   to the outer circle. The outer places are then moved to allowed ground.
 * Evidence: The angles come from atan2f of actor minus center, func_184D58
 *   spreads angles with a minimum gap of 45 or 22.5 degrees, func_185758
 *   writes center plus radius times cosine and sine, func_184A40 looks for a
 *   free angle, and func_0311F0 and func_0312C8 test and correct a place. In
 *   mode 0x23 the inner radius also gets the value of func_0706E8, whose
 *   meaning is unknown.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x184690; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x184690 */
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
    char pad_00[0x30];
    Vec3 pos_30;
} Actor;

typedef struct {
    float x;
    float z;
} Place;

typedef struct {
    Actor *actor_00;
    Place *place_04;
    char pad_08[0x10];
    unsigned char flags_18;
    char pad_19[3];
} Slot;

typedef struct {
    Slot slots_000[12];
    int inner_leader_150;
    int outer_leader_154;
    unsigned char count_158;
} Group;

typedef struct {
    char pad_00[0xC];
    float inner_radius_0C;
    float outer_radius_10;
} Params;

typedef struct {
    char pad_000[0x100];
    short mode_100;
} Player;

typedef struct {
    unsigned int count;
    unsigned int placed;
} Total;

extern Player D_002843D0;

extern float atan2f(float y, float x);
extern float func_0706E8(Player *player);
extern void func_184D58(float *angles, Slot **slots, unsigned int count, int *leader, float gap);
extern void func_185758(Slot **slots, float *angles, unsigned int count, float *center, float radius);
extern int func_0311F0(Place *place, Vec4 *target, int check, float radius);
extern int func_184A40(Slot *slot, float *angles, unsigned int count, unsigned int selected, float *center,
                       float radius);
extern int func_0312C8(Place *place, Vec4 *pos, int check);

static __inline__ int IsInMode(Player *player, int mode)
{
    return player->mode_100 == mode;
}

static __inline__ float ModeOffset(Player *player)
{
    if (IsInMode(player, 0x23)) {
        return func_0706E8(player);
    }
    return 0.0f;
}

void func_184690(Group *group, Params *params, float *center)
{
    Total total;
    float inner_angles[12];
    float first_angles[12];
    Slot *inner[12];
    float outer_angles[12];
    Slot *outer[12];
    Vec4 pos;
    unsigned int inner_count = 0;
    unsigned int outer_count = 0;
    unsigned int i;
    unsigned int j;
    float radius;
    Slot *slot;

    total.count = group->count_158;
    for (i = 0; i < 12; i++) {
        slot = &group->slots_000[i];
        if (slot->actor_00 != 0) {
            float x = slot->actor_00->pos_30.x - center[0];
            float z = slot->actor_00->pos_30.z - center[2];

            if (slot->flags_18 & 2) {
                inner[inner_count] = slot;
                inner_angles[inner_count] = atan2f(z, x);
                first_angles[inner_count] = inner_angles[inner_count];
                inner_count++;
            } else if (slot->flags_18 & 1) {
                outer[outer_count] = slot;
                outer_angles[outer_count] = atan2f(z, x);
                outer_count++;
            }
        }
    }
    radius = params->inner_radius_0C;
    if (IsInMode(&D_002843D0, 0x23)) {
        radius += func_0706E8(&D_002843D0);
    } else {
        radius += 0.0f;
    }
    func_184D58(inner_angles, inner, inner_count, &group->inner_leader_150, 0.7853982f);
    func_185758(inner, inner_angles, inner_count, center, radius);
    for (i = 0; i < inner_count; i++) {
        slot = inner[i];
        pos.x = slot->place_04->x;
        pos.y = center[1];
        pos.z = slot->place_04->z;
        pos.w = 0.0f;
        if (!func_0311F0(slot->place_04, &pos, 1, 2.1f)) {
            if (!func_184A40(slot, inner_angles, inner_count, i, center, radius)) {
                slot->flags_18 &= ~2;
                inner_count--;
                outer[outer_count] = slot;
                outer_angles[outer_count] = first_angles[i];
                outer_count++;
                inner[i] = inner[inner_count];
                inner_angles[i] = inner_angles[inner_count];
                first_angles[i] = first_angles[inner_count];
                i--;
            }
        }
    }
    if (outer_count != 0) {
        func_184D58(outer_angles, outer, outer_count, &group->outer_leader_154, 0.3926991f);
        func_185758(outer, outer_angles, outer_count, center, params->outer_radius_10);
        for (j = 0; j < outer_count; j++) {
            Place *place;
            Slot *member;

            member = outer[j];
            place = member->place_04;
            pos.x = place->x;
            pos.z = place->z;
            pos.y = member->actor_00->pos_30.y;
            func_0312C8(member->place_04, &pos, 1);
            place->x = pos.x;
            place->z = pos.z;
        }
    }
}
