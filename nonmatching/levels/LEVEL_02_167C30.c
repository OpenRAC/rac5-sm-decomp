/* Retained reconstruction for LEVEL_02.REL [0x167C30, 0x167F58).
 *
 * The pinned SN link emitted 848 of 808 bytes. 165 words differ. First difference +0x0.
 *
 * Group pointer in a0, low-byte selection in a1 and center in a2. Both atan2f import
 * relocations are checked. The first pass retries the replacement slot when a primary entry
 * moves to the secondary list.
 *
 * Recover the original angular list and pointer lifetimes across the classification and
 * swap-remove loops.
 */

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    unsigned char pad00[0x30];
    Vec4 position;
} Object;

typedef struct {
    float x, z;
} PlanarPoint;

typedef struct {
    Object *object;
    PlanarPoint *point;
    unsigned char pad08[0x0c];
    unsigned char flags;
    unsigned char pad15;
    unsigned char group;
    unsigned char pad17;
} Entry;

typedef struct {
    Entry entries[8];
    void *owner;
    unsigned int choices[2];
    unsigned char padcc[8];
    float primary_radius;
    float secondary_radius;
} Group;

extern float atan2f(float, float);
extern void func_168278(float *, Entry **, unsigned int, unsigned int *, float);
extern void func_168A50(float, Entry **, float *, unsigned int, const Vec4 *);
extern int func_031128(PlanarPoint *, Vec4 *, int, float);
extern int func_167F58(Entry *, float *, unsigned int, unsigned int, const Vec4 *, float);
extern int func_031200(PlanarPoint *, Vec4 *, int);

void func_167C30(Group *group, unsigned char selection, const Vec4 *center)
{
    float primary_angles[8], original_angles[8];
    Entry *primary[8];
    float secondary_angles[8];
    Entry *secondary[8];
    Vec4 test;
    unsigned int primary_count = 0, secondary_count = 0, i;

    for (i = 0; i < 8; ++i) {
        Entry *entry = &group->entries[i];
        Object *object = entry->object;
        if (object && entry->group == selection) {
            float dx = object->position.x - center->x;
            float dz = object->position.z - center->z;
            if (entry->flags & 4) {
                primary[primary_count] = entry;
                original_angles[primary_count] = primary_angles[primary_count] = atan2f(dz, dx);
                ++primary_count;
            } else if (entry->flags & 2) {
                secondary[secondary_count] = entry;
                secondary_angles[secondary_count] = atan2f(dz, dx);
                ++secondary_count;
            }
        }
    }

    func_168278(primary_angles, primary, primary_count, &group->choices[0], 0.785398185f);
    func_168A50(group->primary_radius, primary, primary_angles, primary_count, center);
    for (i = 0; i < primary_count;) {
        Entry *entry = primary[i];
        test.x = entry->point->x;
        test.y = center->y;
        test.z = entry->point->z;
        test.w = 0.0f;
        if (func_031128(entry->point, &test, 1, 0.75f) ||
            func_167F58(entry, primary_angles, primary_count, i, center, group->primary_radius)) {
            ++i;
        } else {
            entry->flags &= ~4;
            secondary[secondary_count] = entry;
            secondary_angles[secondary_count] = original_angles[i];
            ++secondary_count;
            --primary_count;
            primary[i] = primary[primary_count];
            primary_angles[i] = primary_angles[primary_count];
            original_angles[i] = original_angles[primary_count];
        }
    }

    if (secondary_count) {
        func_168278(secondary_angles, secondary, secondary_count, &group->choices[1], 0.392699093f);
        func_168A50(group->secondary_radius, secondary, secondary_angles, secondary_count, center);
        for (i = 0; i < secondary_count; ++i) {
            Entry *entry = secondary[i];
            PlanarPoint *point = entry->point;
            test.x = point->x;
            test.z = point->z;
            test.y = entry->object->position.y;
            func_031200(entry->point, &test, 1);
            point->x = test.x;
            point->z = test.z;
        }
    }
}
