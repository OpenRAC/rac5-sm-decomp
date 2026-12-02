/* USA LEVEL_16.REL at 0x14B280. Collects frame records and invokes the active items' callbacks.
 * Measured with pinned / gnu-ee-trial and the default compiler flags.
 * Isolated link produces 364 of 364 bytes with 73 differing words. First difference at +0x0.
 * Reconcile the caller buffer type and recover the cached output cursor around the indirect call.
 */

typedef struct Item Item;
typedef struct {
    unsigned char pad[0x1C];
    void (*update)(Item *item, float dt);
} Class;

struct Item {
    unsigned char pad[0x30];
    float pos[4];
    Class *type;
    unsigned char pad44[0x20];
    unsigned int flags;
};

typedef struct {
    Item *item;
    unsigned char pad04[0xC];
    float value_10;
    float value_14;
    unsigned char flags;
    unsigned char state;
    unsigned char tail[2];
} Slot;

typedef struct {
    unsigned char pad[8];
    int active;
    unsigned char tail[8];
} Pending;

typedef struct {
    Slot slots[12];
    unsigned char pad150[0x30];
    Pending pending[12];
    unsigned char pad270[0x199];
    unsigned char selected;
} St;

typedef struct {
    Slot *slot;
    float pos[4];
    float value;
    unsigned int flags;
    unsigned int index;
} FrameEntry;

static __inline__ void copy_position(float *out, const float *in)
{
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
    out[3] = in[3];
}

unsigned int func_14B280(float dt, St *st, FrameEntry *out, unsigned char *selected_index)
{
    unsigned char index = 0;
    unsigned int count = 0;
    FrameEntry *next = out;

    do {
        Slot *slot = &st->slots[index];
        Item *item = slot->item;
        if (index == st->selected)
            *selected_index = count;
        if (item != 0 && st->pending[index].active == 0) {
            copy_position(next->pos, item->pos);
            if (!(slot->flags & 8))
                item->type->update(item, dt);
            if (!(item->flags & 0xE)) {
                FrameEntry *entry = &out[count];
                entry->slot = slot;
                entry->index = index;
                entry->flags = 0;
                slot->state = 0;
                entry->value = (entry->slot->flags & 1) ? slot->value_10 : slot->value_14;
                ++next;
                ++count;
            }
        }
        ++index;
    } while (index < 12);
    return count;
}
