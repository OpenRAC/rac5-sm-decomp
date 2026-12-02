/* Searches the active record array for a nearby eligible entry.
 * USA LEVEL_17.REL at 0x14DFC0. pinned/gnu-ee-trial with -O2 -G0.
 * LEVEL_17.REL at 0x14DFC0, 428/408 bytes, 105 differing words, first at
 * +0x0.
 * The two distance thresholds are 36 and 81 squared units. The second mode
 * query remains a separate call. Reopen after recovering the loop-end reload
 * and the live range of the two position pointers.
 */
typedef struct {
    float x, y, z;
} Vector;

typedef struct {
    char pad0[0x30];
    Vector position;
    char pad3C[0xC0];
    int id;
} Player;

typedef struct {
    char pad0[0x30];
    Vector position;
    char pad3C[0x1C];
    void *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[0x18];
} Entry;

typedef struct {
    Player *player;
} State;

typedef struct {
    char pad0[0x58];
    State *state;
} Object;

extern Entry *D_001B11A4;
extern Entry *D_001B11A8;
extern int func_16A818(char *entry);
extern int func_16A7D0(char *entry);
extern unsigned int func_1125C8(void);
extern int func_16A720(Entry *entry);
extern void func_14E158(Object *object, Entry *entry);

static __inline__ float DistanceSquared(const Vector *a, const Vector *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;
    return x * x + y * y + z * z;
}

int func_14DFC0(Object *object)
{
    Player *player = object->state->player;
    Entry *entry;

    if (player == 0)
        return 0;

    for (entry = D_001B11A4; entry != D_001B11A8; ++entry) {
        if ((entry->flags & 1) == 0)
            continue;
        if ((func_16A818((char *)entry) == 0 &&
             DistanceSquared(&entry->position, &player->position) < 36.0f) ||
            (func_16A818((char *)entry) != 0 &&
             DistanceSquared(&entry->position, &player->position) < 81.0f)) {
            if (func_16A7D0((char *)entry) == player->id &&
                func_1125C8() != 0 && func_16A720(entry)) {
                func_14E158(object, entry);
                return 1;
            }
        }
    }
    return 0;
}
