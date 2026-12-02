/* USA LEVEL_09:181B50, measured with pinned.
 * Linked 912/904 bytes; 213 differing words at fixed offsets, first word at +0x0.
 * Reopen with evidence for the temporary vector lifetime across the animation and collision calls.
 */

/* USA LEVEL_09.REL:0x181B50. Advances the Lvl09Platform height and refreshes its node. */
typedef struct {
    unsigned char unknown_00[0xC];
    int option_0C, option_10, option_14;
    unsigned char unknown_18[0x1C];
} ModelEntry;

typedef struct {
    unsigned char unknown_00[4];
    ModelEntry *entries;
    unsigned char unknown_08[0x37];
    unsigned char mode;
} Model;

typedef struct Actor Actor;
typedef struct Voice Voice;
typedef struct Node Node;

struct Node {
    Node *next;
    unsigned char unknown_04[0xB];
    unsigned char pool;
    Actor *owner;
    Node **backlink;
    Voice *voice;
};

typedef struct {
    unsigned char unknown_00[0x68];
} Pool;

typedef struct {
    unsigned char unknown_00[0x14];
    float ratios[4];
} Sound;

struct Actor {
    unsigned char unknown_00[0x34];
    float height;
    unsigned char unknown_38[8];
    Model *model;
    unsigned char model_index;
    unsigned char unknown_45;
    unsigned char at_end;
    unsigned char unknown_47[0x11];
    Node *node;
    unsigned char unknown_5C[8];
    unsigned int flags;
    unsigned char unknown_68[8];
    float progress;
};

typedef struct {
    unsigned char unknown_000[0x100];
    short mode;
    unsigned char unknown_102[0x32];
    int field_134;
    unsigned char unknown_138[0x30];
    int field_168;
    unsigned char unknown_16C[0x1C8];
    Actor *platform;
    unsigned char unknown_338[0x628];
    unsigned long flags;
    unsigned char unknown_968[0x140];
    float platform_delta;
} Player;

extern Player D_0021C8C0;
extern Pool D_00216E78[];
extern Sound *D_001F2524;
extern int func_07E810(void *, void *, void *);
extern void func_091CC8(Pool *, Node *, float *, float *, unsigned int);
extern void func_07D5B8(char *);
extern void func_07D450(Actor *, int, Voice **, int, int, int, unsigned char, int,
                        float, float, float, float);

static __inline__ void unlink_node(Node *n)
{
    if (n->backlink != 0) {
        *n->backlink = n->next;
        if (n->next != 0)
            n->next->backlink = n->backlink;
        n->backlink = 0;
    }
}

int func_181B50(Actor *actor, int rising)
{
    Node *node = actor->node;
    float t = actor->progress + 0.013333334f;
    float old_height, ease, squared;
    float first[4], second[4];
    ModelEntry *entry;
    unsigned int flags, base;
    int far;
    Sound *sound;

    actor->progress = t;
    if (t > 1.0f) {
        if (node->voice != 0) {
            func_07D5B8((char *)node->voice);
            node->voice = 0;
        }
        actor->at_end = rising != 0;
        return 1;
    }

    old_height = actor->height;
    if (rising != 0) {
        if (t <= 0.0001f) {
            actor->height = 3.0f;
        } else if (0.999f <= t) {
            actor->height = 13.0f;
        } else {
            squared = t * t;
            ease = (squared * -2.0f) * t + squared * 3.0f;
            actor->height = ease * 10.0f + 3.0f;
        }
    } else {
        if (t <= 0.0001f) {
            actor->height = 13.0f;
        } else if (0.999f <= t) {
            actor->height = 3.0f;
        } else {
            squared = t * t;
            ease = (squared * -2.0f) * t + squared * 3.0f;
            actor->height = ease * -10.0f + 13.0f;
        }
    }

    if (D_0021C8C0.platform == actor) {
        D_0021C8C0.flags |= 0x0080000000000000UL;
        D_0021C8C0.platform_delta = actor->height - old_height;
        if (D_0021C8C0.mode == 0x18) {
            D_0021C8C0.mode = 4;
            D_0021C8C0.field_168 = 2;
            D_0021C8C0.field_134 = 0;
        }
    }

    entry = &actor->model->entries[actor->model_index];
    base = actor->flags & 0x1420;
    flags = base | 1;
    if (entry->option_0C != 0)
        flags = base | 0x81;
    if (entry->option_10 != 0)
        flags |= 0x100;
    if (entry->option_14 != 0)
        flags |= 0x200;
    if (actor->model->mode == 1)
        flags |= 0x800;
    if ((actor->flags >> 3) & 1)
        flags |= 0x400;
    if (func_07E810(first, second, node->owner) != 0) {
        far = second[0] - first[0] > 8.0f || second[2] - first[2] > 8.0f;
        unlink_node(node);
        node->pool = far;
        func_091CC8(&D_00216E78[far], node, first, second, flags);
    } else {
        unlink_node(node);
    }
    if (node->voice == 0) {
        sound = D_001F2524;
        if (sound != 0) {
            func_07D450(actor, (int)sound, &node->voice, 0, 0, 0, 0, 1,
                        sound->ratios[0], sound->ratios[1], sound->ratios[2], sound->ratios[3]);
        }
    }
    return 0;
}
