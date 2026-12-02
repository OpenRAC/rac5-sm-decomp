/* LEVEL_15:0x0F6120, 420 bytes. Routes Giant Clank marker records to their handlers. */
struct Marker {
    char pad00[0xC];
    const float *value;
};

struct MarkerList {
    char pad00[4];
    const struct Marker *markers;
    char pad08[0xC];
    unsigned short count;
};

struct HandlerSlot {
    char pad00[0x34];
    void *handlers;
};

extern unsigned char D_002A8B58[];
extern unsigned char D_002C2B90[];

struct HandlerA;
struct HandlerB;
struct HandlerC;
struct HandlerD;
struct Rec;
extern struct HandlerA *func_0F5F68(void);
extern struct HandlerB *func_0F5FD0(void);
extern struct HandlerC *func_0F6040(void);
extern struct HandlerD *func_0F60D8(void);
extern struct Rec *func_0F5EF8(void *entry);
extern float floorf(float value);

static __inline__ void prepend_handler(struct HandlerSlot *slot, void *handler)
{
    *(void **)handler = slot->handlers;
    slot->handlers = handler;
}

void func_0F6120(void *slots, void *list)
{
    const struct MarkerList *input = list;
    struct HandlerSlot *handlers = *(struct HandlerSlot **)slots;
    const struct Marker *markers = input->markers;
    int count = input->count;
    int i;

    for (i = 0; i < count; ++i) {
        const struct Marker *marker = &markers[i];
        struct HandlerSlot *slot = &handlers[i];
        int index;

        if (!marker->value)
            continue;
        switch ((int)floorf(*marker->value + 0.5f)) {
        case -1000:
            prepend_handler(slot, func_0F5F68());
            break;
        case -999:
            prepend_handler(slot, func_0F5FD0());
            break;
        case -998:
            prepend_handler(slot, func_0F6040());
            break;
        case -997:
            *(int *)(D_002A8B58 + 0x44170) = i;
            continue;
        case -996:
            prepend_handler(slot, func_0F60D8());
            break;
        default:
            index = (int)*marker->value;
            if (index > 1023)
                index = 1023;
            if (index < 0)
                index = 0;
            if (index == 0 || *(int *)(D_002A8B58 + 0x4103C + 12 * index) == -1)
                continue;
            prepend_handler(slot, func_0F5EF8(D_002C2B90 + 156 * index));
            break;
        }
    }
}

/* Pinned GNU EE links 396 of 420 bytes. The first difference at +0x2C
   is the branch to the end of the marker loop. Reopen with evidence for
   the original clamp and the split base-address calculations. */
