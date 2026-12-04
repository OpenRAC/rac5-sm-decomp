/* LEVEL_05:0x1627D0 -- claims the first free slot of the object's eight-entry table (actor, callback, two vectors, a state and a busy word), flags the owner and returns the slot index, or 0xFF when the table is full. */
typedef struct V3 {
    float x;
    float y;
    float z;
} V3;

typedef void (*StateCallback)(char *actor, unsigned char state);

typedef struct Rec {
    char pad_00[0x64];
    unsigned int flags;
} Rec;

typedef struct Slot {
    Rec *owner;
    StateCallback callback;
    V3 p;
    V3 q;
    unsigned char state;
    char pad_21[3];
    int busy;
} Slot;

static __inline__ void CopyV3(V3 *d, const V3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

unsigned char func_1627D0(void *table_owner, void *actor, unsigned char state,
                         const V3 *position, const V3 *direction,
                         StateCallback callback, int busy)
{
    Rec *owner = actor;
    Slot *s;
    unsigned int i;

    s = *(Slot **)((char *)table_owner + 0x58);
    for (i = 0; i < 8; i++) {
        if (s->owner == 0) {
            s->callback = callback;
            s->state = state;
            s->busy = busy;
            s->owner = owner;
            CopyV3(&s->p, position);
            CopyV3(&s->q, direction);
            owner->flags |= 0x20;
            s->owner->flags |= 0x10;
            return i;
        }
        s++;
    }
    return 0xFF;
}
