/* USA LEVEL_16.REL at 0x171180. Initializes the multiplayer sentry behavior after rebasing both assets.
 * Measured with pinned / gnu-ee-trial and the default compiler flags.
 * Isolated link produces 320 of 372 bytes with 79 differing words. First difference at +0x30.
 * Recover the two inline fixup results and their shared guard so the imported memset returns to its retail site.
 */

typedef struct Item Item;

typedef struct {
    unsigned char pad[0x40];
    int valid;
} Asset;

typedef union {
    unsigned int offset;
    Asset *asset;
} AssetRef;

typedef struct {
    AssetRef primary;
    AssetRef secondary;
    unsigned char masks[3];
} Config;

typedef struct {
    unsigned char pad[0x28];
    float weight;
    unsigned char tail[8];
} Model;

typedef struct {
    unsigned char pad[4];
    Model *models;
} Class;

typedef struct {
    unsigned char pad[0xDC];
    void (*update)(Item *item);
} Callbacks;

typedef struct {
    unsigned char pad[8];
    unsigned short link_id;
    unsigned char kind;
    unsigned char pad0b;
    Item *owner;
    unsigned char pad10[0x18];
    float reach;
    unsigned char tail[0xC];
} State;

struct Item {
    unsigned char pad[0x40];
    Class *type;
    unsigned char index;
    unsigned char mode;
    unsigned char state;
    unsigned char pad47;
    Callbacks *callbacks;
    unsigned char pad4c[8];
    Config *config;
    State *data;
    unsigned char pad5c[8];
    unsigned int flags;
    unsigned char pad68[0xF];
    unsigned char opacity;
    unsigned int options;
};

extern unsigned char *D_001B48A4;
extern int func_112A88(int a, int b, int c);
extern void *memset(void *dst, int value, unsigned int size);
extern void func_06FBD0(Item *item, float dt, unsigned int index);
extern void func_171A90(Item *item);

int func_171180(Item *item)
{
    Config *config = item->config;
    State *data = item->data;
    Asset *asset;
    unsigned int offset;

    if (func_112A88(config->masks[0], config->masks[1], config->masks[2]))
        return -1;
    if (!config->primary.offset)
        return 0;
    config->primary.asset = (Asset *)(D_001B48A4 + config->primary.offset);
    offset = config->secondary.offset;
    if (!offset)
        return 0;
    asset = (Asset *)(D_001B48A4 + offset);
    if (!asset->valid) {
        config->secondary.asset = 0;
        return 0;
    }
    config->secondary.asset = asset;

    memset(data, 0, sizeof(*data));
    data->reach = 50.0f;
    item->opacity = 32;
    item->state = 0;
    data->kind = 2;
    data->owner = item;
    data->link_id = 0xFFFF;
    func_06FBD0(item, 0.0f, 0);
    item->mode = 0;
    item->flags |= 0x800;
    item->callbacks->update = func_171A90;
    item->type->models[item->index].weight = 0.3f;
    item->options = (item->options & 0xFFF0FFFFu) | 0x00020000u;
    return 1;
}
