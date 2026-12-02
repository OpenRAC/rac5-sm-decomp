/* USA LEVEL_16:0x14C320. Separate nearby placement slots by angle.
 *
 * Revisit the in-place removal loop once both placement helper contracts
 * have been checked in the multiplayer copies and the single-player leads.
 * Both tested profiles emit 904 of 940 bytes, with 234 differing words from +0x0.
 */
typedef struct Object {
    char pad0[0x30];
    float position[3];
} Object;

typedef struct Slot {
    Object *object;
    float *position_xz;
    char pad8[0x10];
    unsigned char flags;
    char pad19[3];
} Slot;

typedef struct Manager {
    Slot slots[12];
    char pad150[0x2B0];
    int primary_index;
    int secondary_index;
} Manager;

typedef struct Config {
    char pad0[8];
    float primary_radius;
    float secondary_radius;
} Config;

extern char D_001E4090[];
extern float atan2f(float y, float x);
extern float func_05D9E8(int state);
extern void func_14C9E8(float *angles, Slot **slots, unsigned int count, int *index,
                        float separation);
extern void func_14D9C8(float radius, char **slots, float *angles,
                       unsigned int count, float *center);
extern int func_02E890(unsigned char *placement, float *point, int check, float distance);
extern int func_14C6D0(Slot *slot, float *angles, unsigned int count,
                        unsigned int index, float *origin, float radius);
extern int func_02E968(void *placement, float *point, int check);

void func_14C320(Manager *manager, Config *config, Object *placed, float *center)
{
    float primary_angles[12], original_angles[12], secondary_angles[12];
    Slot *primary[12], *secondary[12];
    unsigned int primary_count = 0, secondary_count = 0;
    Slot *slot;
    float radius;
    float point[4];
    unsigned int i;

    for (slot = manager->slots; slot < manager->slots + 12; ++slot) {
        if (slot->object) {
            float dz = slot->object->position[2] - center[2];
            float dx = slot->object->position[0] - center[0];

            if (slot->flags & 2) {
                primary[primary_count] = slot;
                primary_angles[primary_count] = atan2f(dz, dx);
                original_angles[primary_count] = primary_angles[primary_count];
                ++primary_count;
            } else if (slot->flags & 1) {
                secondary[secondary_count] = slot;
                secondary_angles[secondary_count] = atan2f(dz, dx);
                ++secondary_count;
            }
        }
    }

    radius = config->primary_radius;
    if (*(short *)(D_001E4090 + 0x100) == 0x23)
        radius += func_05D9E8((int)D_001E4090);
    else
        radius += 0.0f;
    func_14C9E8(primary_angles, primary, primary_count, &manager->primary_index,
                0.785398185253143310546875f);
    func_14D9C8(radius, (char **)primary, primary_angles, primary_count, center);

    i = 0;
    while (i < primary_count) {
        slot = primary[i];
        point[0] = slot->position_xz[0];
        point[1] = center[1];
        point[2] = slot->position_xz[1];
        point[3] = 0.0f;
        if (func_02E890((unsigned char *)slot->position_xz, point, 1, 2.1f) ||
            func_14C6D0(slot, primary_angles, primary_count, i, center, radius)) {
            ++i;
        } else {
            slot->flags &= ~2;
            secondary[secondary_count] = slot;
            secondary_angles[secondary_count] = original_angles[i];
            ++secondary_count;
            --primary_count;
            primary[i] = primary[primary_count];
            primary_angles[i] = primary_angles[primary_count];
            original_angles[i] = original_angles[primary_count];
        }
    }

    if (secondary_count) {
        func_14C9E8(secondary_angles, secondary, secondary_count, &manager->secondary_index,
                    0.3926990926265716552734375f);
        func_14D9C8(config->secondary_radius, (char **)secondary,
                    secondary_angles, secondary_count, center);
        for (i = 0; i < secondary_count; ++i) {
            float *placement = secondary[i]->position_xz;

            point[0] = placement[0];
            point[2] = placement[1];
            point[1] = secondary[i]->object->position[1];
            func_02E968(placement, point, 1);
            placement[0] = point[0];
            placement[1] = point[2];
        }
    }
}
