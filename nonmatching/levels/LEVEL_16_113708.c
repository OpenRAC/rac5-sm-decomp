/* LEVEL_16.REL USA 0x113708.
 * Isolated pinned route, GNU EE assembler. 200/212 linked bytes, 46 unequal words, first +0x10.
 * Recover the nested link and category types from allocation and reader callers, then test the original branch schedule.
 */
typedef struct {
    char pad00[0x24];
    unsigned int kind_id;
    char pad28[0x17];
    unsigned char kind;
} Descriptor;

typedef struct {
    char pad00[0xF4];
    unsigned int index;
    char padF8[0xED0];
    unsigned int category;
} Player;

typedef struct {
    char pad00[0x40];
    Descriptor *descriptor;
    char pad44[0x14];
    Player **link;
} Object;

extern unsigned int D_001B8310[];
extern unsigned int func_026668(void);

void func_113708(Object *object, unsigned int amount)
{
    Descriptor *descriptor;
    Player *player;
    int eligible;

    if (object == 0)
        return;

    descriptor = object->descriptor;
    if (descriptor->kind == 11)
        eligible = 0;
    else if (descriptor->kind == 13)
        eligible = 1;
    else
        eligible = descriptor->kind_id == 0x9412C3E8 || descriptor->kind_id == 0x7C7A2E3F;

    if (eligible) {
        player = *object->link;
        if (player != 0 && player->category < func_026668())
            D_001B8310[player->index - 1] += amount;
    }
}
