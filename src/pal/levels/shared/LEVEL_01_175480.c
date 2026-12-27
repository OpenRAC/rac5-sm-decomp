/* RAC5 role
 * Symbol: func_175480
 * Name: AdvancePlaybackGroups
 * Kind: descriptive
 * Subsystem: Animation
 * Confidence: high
 * Behavior: Steps each element of every linked group by its rate times 1/25 second.
 *   Forward playback restarts at zero above the limit and reverse playback restarts at
 *   the limit below zero.
 * Evidence: The element type supplies its limit and direction. The group count is
 *   restored from the end pointer. The animated resource is unknown.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x1767D8
 */
typedef struct Info {
    char pad_00[4];
    float limit;
    char pad_08[5];
    unsigned char countdown;
} Info;

typedef struct Type {
    char pad_00[0x54];
    Info *info;
} Type;

typedef struct Elem {
    Type *type;
    float rate;
    char pad_08[8];
    float pos;
    char pad_14[8];
} Elem;

typedef struct Group {
    struct Group *next;
    char pad_04[4];
    char pad_08[4];
    Elem *elems;
    int count;
} Group;

typedef struct Owner {
    char pad_00[8];
    Group *groups;
} Owner;

void func_175480(Owner *o)
{
    Group *g;
    Elem *e;
    Elem *end;
    Info *info;

    for (g = o->groups; g != 0; g = g->next) {
        e = g->elems;
        end = e + g->count;
        do {
            info = e->type->info;
            if (info->countdown != 0) {
                e->pos = e->pos - e->rate * (1.0f / 25.0f);
                if (e->pos < 0.0f)
                    e->pos = info->limit;
            } else {
                e->pos = e->pos + e->rate * (1.0f / 25.0f);
                if (info->limit < e->pos)
                    e->pos = 0.0f;
            }
            e++;
        } while (e != end);
        g->count = end - g->elems;
    }
}
