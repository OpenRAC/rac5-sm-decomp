/* LEVEL_01.REL:0x16E110. Partition object slots by flags and place the groups. */
enum { SlotCount = 12 };

typedef struct {
    char pad00[0x30];
    float position[3];
} Obj;

typedef struct Slot {
    Obj *obj;
    float *proxy;
    char pad08[0x10];
    unsigned char flags;
    char pad19[3];
} Slot;

typedef struct {
    Slot slots[SlotCount];
    unsigned int first_order, second_order;
} Groups;

typedef struct {
    char pad00[0xc];
    float first_radius, second_radius;
} Params;

typedef struct {
    char pad00[0x100];
    short mode;
} Player;

extern Player D_00235140;
extern float atan2f(float y, float x);
extern float func_06AEA0(Player *player);
extern void func_16E7D8(float *angles, char **slots, unsigned int count,
                        unsigned int *order, float separation);
extern void func_16F310(float radius, char **slots, float *angles,
                        unsigned int count, float *center);
extern int func_16E4C0(Slot *slot, float *angles, unsigned int count,
                       unsigned int index, float *center, float radius);
extern int func_0309E0(unsigned char *proxy, float *position, int check, float limit);
extern int func_030AB8(void *proxy, float *position, int check);

void func_16E110(Groups *groups, const Params *params, float *center)
{
    float first_angles[SlotCount], original_angles[SlotCount], second_angles[SlotCount];
    char *first_slots[SlotCount], *second_slots[SlotCount];
    float position[4], first_radius;
    unsigned int first_count = 0, second_count = 0;
    unsigned int i;

    for (i = 0; i < SlotCount; ++i) {
        Slot *slot = &groups->slots[i];

        if (slot->obj != 0) {
            float x = slot->obj->position[0] - center[0];
            float z = slot->obj->position[2] - center[2];

            if (slot->flags & 2) {
                first_slots[first_count] = (char *)slot;
                first_angles[first_count] = atan2f(z, x);
                original_angles[first_count] = first_angles[first_count];
                ++first_count;
            } else if (slot->flags & 1) {
                second_slots[second_count] = (char *)slot;
                second_angles[second_count] = atan2f(z, x);
                ++second_count;
            }
        }
    }

    first_radius = params->first_radius;
    if (D_00235140.mode == 0x23)
        first_radius += func_06AEA0(&D_00235140);
    else
        first_radius += 0.0f;
    func_16E7D8(first_angles, first_slots, first_count, &groups->first_order, 0.785398185f);
    func_16F310(first_radius, first_slots, first_angles, first_count, center);

    for (i = 0; i < first_count;) {
        Slot *slot = (Slot *)first_slots[i];

        position[0] = slot->proxy[0];
        position[1] = center[1];
        position[2] = slot->proxy[1];
        position[3] = 0.0f;
        if (func_0309E0((unsigned char *)slot->proxy, position, 1, 2.1f) ||
            func_16E4C0(slot, first_angles, first_count, i, center, first_radius)) {
            ++i;
        } else {
            slot->flags &= ~2;
            second_slots[second_count] = (char *)slot;
            second_angles[second_count] = original_angles[i];
            ++second_count;
            --first_count;
            first_slots[i] = first_slots[first_count];
            first_angles[i] = first_angles[first_count];
            original_angles[i] = original_angles[first_count];
        }
    }

    if (second_count != 0) {
        func_16E7D8(second_angles, second_slots, second_count, &groups->second_order, 0.392699092f);
        func_16F310(params->second_radius, second_slots, second_angles, second_count, center);
        for (i = 0; i < second_count; ++i) {
            Slot *slot = (Slot *)second_slots[i];
            float *proxy = slot->proxy;

            position[0] = proxy[0];
            position[1] = slot->obj->position[1];
            position[2] = proxy[1];
            func_030AB8(proxy, position, 1);
            proxy[0] = position[0];
            proxy[1] = position[2];
        }
    }
}

/* Isolated link at LEVEL_01.REL 0x16E110 with pinned / gnu-ee-trial:
 * 884 of 940 bytes, 235 differing words, first at +0x0.
 * Recover the pointer lifetimes of the two angle/slot groups and the local
 * placement helper contracts. Account for the separate LEVEL_16 ABI and
 * table-layout variant before sharing source.
 */
