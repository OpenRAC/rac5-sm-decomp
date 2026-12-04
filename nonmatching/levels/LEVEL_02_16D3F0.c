/* Retained reconstruction for LEVEL_02.REL [0x16D3F0, 0x16D728).
 *
 * The pinned SN link emitted 828 of 824 bytes. 190 words differ. First difference +0x4.
 *
 * Group pointer, full-width selection and center. The rejected primary advances the loop
 * after swapping in its last entry, unlike the related 167C30 path.
 *
 * Reconcile the accepted sibling's 0346E8 return contract and retest pointer-stride live
 * ranges and secondary placement flags.
 */

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    unsigned char pad00[0x30];
    Vec4 position;
} Object;

typedef struct {
    Object *object;
    void *limits;
    unsigned char pad08[0x10];
    unsigned char flags;
    unsigned char pad19[2];
    unsigned char group;
} Entry;

typedef struct {
    Entry entries[8];
    unsigned char padE0[0x2d];
    unsigned char choices[2];
} Group;

extern Vec4 D_003AB070[];
extern float atan2f(float, float);
extern void func_16DA40(float *, unsigned int, unsigned char *, float);
extern void func_16E5F8(Entry **, float, const float *, Vec4 *, unsigned int, const Vec4 *);
extern int func_0346E8(void *, Vec4 *);
extern int func_16D728(Entry *, float *, unsigned int, unsigned int, const Vec4 *, float);
extern unsigned char func_033F80(unsigned char *, float *, int, int);

void func_16D3F0(Group *group, unsigned long long selection, const Vec4 *center)
{
    float primary_angles[8], secondary_angles[8];
    Entry *primary[8], *secondary[8];
    unsigned int primary_count = 0, secondary_count = 0, i;
    Vec4 *positions = D_003AB070;

    for (i = 0; i < 8; ++i) {
        Entry *entry = &group->entries[i];
        Object *object = entry->object;
        if (object && entry->group == selection) {
            float dx = object->position.x - center->x;
            float dz = object->position.z - center->z;
            if (entry->flags & 2) {
                primary[primary_count] = entry;
                primary_angles[primary_count] = atan2f(dz, dx);
                ++primary_count;
            } else if (entry->flags & 1) {
                secondary[secondary_count] = entry;
                secondary_angles[secondary_count] = atan2f(dz, dx);
                ++secondary_count;
            }
        }
    }

    func_16DA40(primary_angles, primary_count, &group->choices[0], 0.52359879f);
    func_16E5F8(primary, 1.0f, primary_angles, positions, primary_count, center);
    for (i = 0; i < primary_count; ++i, ++positions) {
        Entry *entry = primary[i];
        if (func_0346E8(entry->limits, positions)) {
            func_033F80(entry->limits, &positions->x, (int)&entry->object->position, 0);
        } else if (!func_16D728(entry, primary_angles, primary_count, i, center, 1.0f)) {
            entry->flags &= ~2;
            secondary[secondary_count] = entry;
            secondary_angles[secondary_count] = primary_angles[i];
            ++secondary_count;
            --primary_count;
            primary[i] = primary[primary_count];
            primary_angles[i] = primary_angles[primary_count];
        }
    }

    if (secondary_count) {
        func_16DA40(secondary_angles, secondary_count, &group->choices[1], 0.261799395f);
        func_16E5F8(secondary, 3.0f, secondary_angles, D_003AB070, secondary_count, center);
        for (i = 0; i < secondary_count; ++i) {
            Entry *entry = secondary[i];
            Vec4 *position = &D_003AB070[i];
            if (func_0346E8(entry->limits, position)) {
                func_033F80(entry->limits, &position->x, (int)&entry->object->position, 0);
            } else if (!func_16D728(entry, secondary_angles, secondary_count, i, center, 3.0f)) {
                entry->flags |= 8;
                func_033F80(entry->limits, &position->x, (int)&entry->object->position, 0);
            }
        }
    }
}
