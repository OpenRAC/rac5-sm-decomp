struct Sub {
    int first;
    char pad0[0x14 - 4];
    float f14;
    char pad1[0x1C - 0x18];
    unsigned char b1c;
    char pad2[0x1E - 0x1D];
    unsigned char b1e;
};

struct Obj {
    char pad[0x58];
    struct Sub *sub;
};

extern char D_001C9668[];
extern char D_001C9680[];
extern void func_0A7488(int index, char *previous, int id);

#define CALL_0A7488(index, previous, id) do { func_0A7488(index, previous, id); } while (0) /* FAKEMATCH: the do { } while (0) of this macro, which holds a single statement, only steers the compiler; without it the code is 4 bytes shorter */

void func_16ACE8(struct Obj *a0)
{
    struct Sub *s1;
    int i;

    s1 = a0->sub;
    if (s1->b1e)
        return;
    if (s1->b1c == 0)
        return;
    if (s1->f14 < 41.25f) {
        for (i = 0; i < 2; i++) {
            if (s1->first != 0) {
                CALL_0A7488(i, D_001C9668, 0x68D);
            } else {
                CALL_0A7488(i, D_001C9680, 0x68C);
            }
        }
        s1->b1e = 1;
    }
}

/* RAC5 role
 * Symbol: func_16ACE8
 * Name: WarnSpawnBuildingCritical
 * Kind: descriptive
 * Subsystem: Objects / SpawnBuilding
 * Confidence: high
 * Behavior: Warns both players once when a spawn building is about to fall.
 *   When the health of a building of the kind with a force field is below
 *   41.25, a third of its start value, they hear and read the critical
 *   message of the blue or the red team, and a mark keeps the warning from
 *   coming again.
 * Evidence: The damage handler of the class SpawnBuilding,
 *   LEVEL_17:0x16A650, calls it after it has lowered the health, and the
 *   activation at LEVEL_17:0x16A318 sets the health to 125 and the kind of
 *   building. The strings are mp41_blue_critical and mp40_red_critical.
 *   func_0A7488 plays a voice file and shows a text on the hint line of a
 *   player.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x16ACE8; one complete USA placement
 */
