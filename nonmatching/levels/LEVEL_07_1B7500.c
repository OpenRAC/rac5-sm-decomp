/* USA LEVEL_07.REL:0x1B7500, 192 bytes.
 * Pinned compiler with -fno-schedule-insns2, GNU EE assembler:
 * 192 linked bytes, 35 differing words, first at +0x04.
 * Revisit the first member loads and scheduling around the conditional branches.
 */
/* Resolve stored offsets in the level record and clear missing links. */
typedef struct {
    unsigned char prefix[0x40];
    int present;
} Target;

typedef struct {
    Target *targets[4];
    unsigned char *secondary;
    unsigned char *primary;
    Target *third;
    Target *fourth;
} Links;

typedef struct {
    unsigned char prefix[0x54];
    Links *links;
} Actor;

extern unsigned char *D_0021B094;

void func_1B7500(Actor *actor)
{
    Links *links = actor->links;
    Target *target;
    Target **entries;
    unsigned int i = 0;

    if (links->primary != 0)
        links->primary = D_0021B094 + (unsigned int)links->primary;
    if (links->secondary != 0)
        links->secondary = D_0021B094 + (unsigned int)links->secondary;
    if (links->third != 0) {
        target = (Target *)(D_0021B094 + (unsigned int)links->third);
        if (!target->present)
            links->third = 0;
        else
            links->third = target;
    }
    if (links->fourth != 0) {
        target = (Target *)(D_0021B094 + (unsigned int)links->fourth);
        if (!target->present)
            links->fourth = 0;
        else
            links->fourth = target;
    }
    entries = links->targets;
    do {
        if (*entries != 0) {
            target = (Target *)(D_0021B094 + (unsigned int)*entries);
            if (!target->present)
                *entries = 0;
            else
                *entries = target;
        }
        ++i;
        ++entries;
    } while (i < 4);
}
