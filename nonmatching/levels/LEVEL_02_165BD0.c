/* USA LEVEL_02.REL 0x165BD0, 340-byte candidate.
 * pinned / gnu-ee-trial, -quiet -O2 -G0.
 * Linked 312 bytes, 80 differing words, first at +0x0.
 * The hit-handler branch and stack distance temporary differ. LEVEL_08
 * also requires translated local symbols.
 * Reopening requires reproduce the shared distance helper and review all
 * seven callback ABI carriers against the indirect dispatch and both
 * placements.
 */

typedef struct {
    float x, y, z, w;
} Vector;

typedef struct {
    char pad[0x24];
    unsigned int type;
    char gap[0x17];
    unsigned char category;
} Class;

typedef struct {
    char pad[0x10];
    float first, second;
} Settings;

typedef struct {
    char pad[0x54];
    Settings *settings;
} Link;

typedef struct {
    char pad[0x18];
    Link *link;
} State;

typedef struct {
    char pad[0x30];
    Vector position;
    Class *class_data;
    char gap[1];
    unsigned char mode;
    char gap2[0x12];
    State *state;
} Object;

typedef struct Player Player;
extern Player D_0024C650;
extern void func_0835F8(Object *object, unsigned int index, float x, int a, int b, float y);
extern int func_06A000(Player *player, int source, float first, float second);

int func_165BD0(Object *object, int element, int hit_class, float *position,
                char *direction, Object *source, float damage)
{
    unsigned int mode = object->mode;
    Class *source_class;
    Vector *player_position;
    float dx, dy, dz;

    if (mode == 3 || source == 0)
        return 1;
    source_class = source->class_data;
    if (source_class->category == 9 || source_class->category == 1) {
        object->mode = 3;
        func_0835F8(object, 3, 0.15f, 0, 1, 0.0f);
        return 3;
    }
    if (source_class->type != 0x9707d8e6u || mode == 2)
        return 1;

    object->mode = 2;
    func_0835F8(object, 2, 0.15f, 0, 1, 0.0f);
    player_position = (Vector *)((char *)&D_0024C650 + 0x30);
    dx = object->position.x - player_position->x;
    dy = object->position.y - player_position->y;
    dz = object->position.z - player_position->z;
    if (dx * dx + dy * dy + dz * dz <= 6.25f) {
        Settings *settings = object->state->link->settings;
        func_06A000(&D_0024C650, (int)object, settings->first, settings->second);
    }
    return 1;
}
