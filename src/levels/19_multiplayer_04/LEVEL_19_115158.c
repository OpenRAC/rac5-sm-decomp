/* RAC5 role
 * Symbol: func_115158
 * Name: PickSpawnSlot
 * Kind: descriptive
 * Subsystem: Multiplayer / Spawn slots
 * Confidence: high
 * Behavior: Chooses a usable slot for a player. In one game mode it draws
 *   random slots until one is usable. Otherwise it measures for every usable
 *   slot the horizontal distance to the nearest other active player, collects
 *   the slots more than 25 units away and returns a random one of them.
 *   Returns the slot index, or 0xFABCED00 when no slot is far enough.
 * Evidence: func_115568 tests whether a slot belongs to the team of the
 *   player, func_113490 returns the two players and func_113610 selects the
 *   mode. The accepted LEVEL_16:114BB8 is the variant that returns the
 *   farthest slot. The start value D_001D0A58 of the search is a large
 *   distance.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x115158; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x115158 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Player {
    char pad_00[0x30];
    Vec3 pos;
    char pad_3C[0xB8];
    int active;
} Player;

typedef struct Slot {
    char pad_00[0x30];
    Vec3 pos;
    char pad_3C[0xC];
} Slot;

extern int rand(void);
extern int func_113610(void);
extern int func_115568(Player *player, int index);
extern Player *func_113490(int index);
extern unsigned int D_002DFAE0;
extern Slot D_002DF808[];
extern const float D_001D0A58;

static __inline__ float DistSq2(const Vec3 *a, const Vec3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

int func_115158(Player *player)
{
    int list[10];
    int count = 0;
    unsigned int i;

    if (func_113610()) {
        int n = D_002DFAE0;
        int index = n != 0 ? rand() % n : 0;

        while (!func_115568(player, index)) {
            n = D_002DFAE0;
            index = n != 0 ? rand() % n : 0;
        }
        return index;
    }
    for (i = 0; i < D_002DFAE0; i++) {
        if (func_115568(player, i)) {
            Slot *slot = &D_002DF808[i];
            float nearest = D_001D0A58;
            unsigned int j;

            for (j = 0; j < 2; j++) {
                Player *other = func_113490(j);

                if (other != 0 && other->active && other != player) {
                    float distance = DistSq2(&slot->pos, &other->pos);

                    if (distance < nearest)
                        nearest = distance;
                }
            }
            if (nearest > 625.0f)
                list[count++] = i;
        }
    }
    if (count != 0)
        return list[rand() % count];
    return 0xFABCED00;
}
