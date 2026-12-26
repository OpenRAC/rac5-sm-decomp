/* RAC5 role
 * Symbol: func_0010F0
 * Name: PushCameraUpdate
 * Kind: descriptive
 * Subsystem: Camera
 * Confidence: high
 * Behavior: Puts an update callback and its context on top of the stack of one
 *   camera system. The stack holds four entries and the function does not check
 *   it: a fifth entry overwrites the count and the words after it.
 * Evidence: CAMERA_Update calls the entry that the count selects, and
 *   func_001138 takes the entry off again. CAMERA_SetSystemUpdate sets the count
 *   back to 0, so a push made before it must not be followed by a pop after it.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0010F0; 12 other modules have the same
 *   shape
 */

/* LEVEL_01:0x0010F0 -- appends a pair of words to one 0x30-byte group of
   the global table, indexed by the group's incremented count. */
typedef struct {
    int a;
    int b;
} Pair;

typedef struct {
    Pair pairs[4];
    int count;
    char pad24[0xC];
} Group;

typedef struct {
    char pad[0x90];
    Group groups[1];
} Table;

typedef struct {
    Table *table;
} Globals;

extern Globals D_001EF248;

void func_0010F0(int index, int a, int b)
{
    int n = ++D_001EF248.table->groups[index].count;

    D_001EF248.table->groups[index].pairs[n].a = a;
    D_001EF248.table->groups[index].pairs[n].b = b;
}
