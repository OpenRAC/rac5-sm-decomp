/* USA LEVEL_02.REL:0x16DE90, 620 bytes. Rank active slots by distance.
 * gnu-ee-trial-divpad / gnu-ee-trial, -quiet -O2 -G0: 624 bytes,
 * 128 differing words, first at +0x04. The sqrtf call is displaced.
 * Reopen with the slot walk and the original sqrt fallback schedule.
 */
typedef struct {
    char pad00[0x30];
    float pos[3];
} Object;

typedef struct {
    Object *object;
    char pad04[0x14];
    unsigned char flags;
    char pad19[2];
    unsigned char selector;
} Slot;

typedef struct {
    float distance;
    unsigned int slot;
} RankedSlot;

extern float sqrtf(float);
extern void qsort(void *, unsigned int, unsigned int,
                   int (*compare)(const void *, const void *));
extern int func_16E100(const void *, const void *);
extern void func_16D3F0(int table, int selector, void *position);

void func_16DE90(int owner, int selector, void *position)
{
    Slot *slots = (Slot *)owner;
    const float *pos = (const float *)position;
    unsigned char *limits = (unsigned char *)owner + 0x10A;
    unsigned char *preferred = (unsigned char *)owner + 0x109;
    RankedSlot ranks[8];
    unsigned int count = 0;
    unsigned int i;
    Slot *slot = slots;

    for (i = 0; i < 8; i++, slot++) {
        if ((slot->flags & 1) != 0 && slot->selector == selector) {
            const float *center = slot->object->pos;
            float dx, dy, dz;

            ranks[count].slot = i;
            dx = center[0] - pos[0];
            dy = center[1] - pos[1];
            dz = center[2] - pos[2];
            ranks[count].distance = sqrtf(dx * dx + dy * dy + dz * dz);
            if ((slot->flags & 2) != 0) {
                ranks[count].distance -= 1.0f;
            }
            slot->flags &= ~8u;
            count++;
        }
    }
    if (*preferred < limits[selector]) {
        qsort(ranks, count, sizeof(ranks[0]), func_16E100);
        for (i = 0; i < *preferred; i++) {
            slots[ranks[i].slot].flags |= 2;
        }
        for (i = *preferred; i < limits[selector]; i++) {
            slots[ranks[i].slot].flags &= ~2u;
        }
    } else {
        for (i = 0; i < limits[selector]; i++) {
            slots[ranks[i].slot].flags |= 2;
        }
    }
    func_16D3F0(owner, selector, position);
}
