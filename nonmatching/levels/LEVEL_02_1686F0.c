/* USA LEVEL_02.REL:0x1686F0, 604 bytes. Rank active slots by distance.
 * Pinned / gnu-ee-trial, -quiet -O2 -G0: 608 bytes, 126 differing
 * words, first at +0x04. The sqrtf call is displaced. Reopen with
 * evidence for the two stack cursors and the sqrt fallback schedule.
 */
typedef struct {
    char pad00[0x30];
    float pos[3];
} Object;

typedef struct {
    Object *object;
    char pad04[0x10];
    unsigned char flags;
    char pad15;
    unsigned char selector;
    char pad17;
} Slot;

typedef struct {
    float distance;
    unsigned int slot;
} RankedSlot;

extern float sqrtf(float);
extern void qsort(void *, unsigned int, unsigned int,
                   int (*compare)(const void *, const void *));
extern int func_168950(const void *, const void *);
extern void func_167C30(char *table, unsigned int selector, unsigned char *position);

void func_1686F0(char *owner, unsigned int selector, unsigned char *position)
{
    Slot *slots = (Slot *)owner;
    const float *pos = (const float *)position;
    unsigned char *limits = (unsigned char *)owner + 0xCC;
    unsigned char *preferred = (unsigned char *)owner + 0xDC;
    RankedSlot ranks[8];
    unsigned int count = 0;
    unsigned int i;
    Slot *slot = slots;

    selector &= 0xFF;
    for (i = 0; i < 8; i++, slot++) {
        if ((slot->flags & 2) != 0 && slot->selector == selector) {
            const float *center = slot->object->pos;
            float dx, dy, dz;

            ranks[count].slot = i;
            dx = center[0] - pos[0];
            dy = center[1] - pos[1];
            dz = center[2] - pos[2];
            ranks[count].distance = sqrtf(dx * dx + dy * dy + dz * dz);
            if ((slot->flags & 4) != 0) {
                ranks[count].distance -= 1.0f;
            }
            count++;
        }
    }
    if (*preferred < limits[selector]) {
        qsort(ranks, count, sizeof(ranks[0]), func_168950);
        for (i = 0; i < *preferred; i++) {
            slots[ranks[i].slot].flags |= 4;
        }
        for (i = *preferred; i < limits[selector]; i++) {
            slots[ranks[i].slot].flags &= ~4u;
        }
    } else {
        for (i = 0; i < limits[selector]; i++) {
            slots[ranks[i].slot].flags |= 4;
        }
    }
    func_167C30(owner, selector, position);
}
