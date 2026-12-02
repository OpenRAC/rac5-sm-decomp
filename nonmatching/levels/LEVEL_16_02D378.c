/* LEVEL_16.REL USA 0x02D378.
 * Isolated pinned route, GNU EE assembler. 372/368 linked bytes, 90 unequal words, first +0x0.
 * Prove the texture-slot bounds along all dedup paths, then recover the lifetimes across the seven-argument upload call.
 */
typedef struct {
    void *model;
    unsigned int slot;
} ModelRequest;

typedef struct {
    char *texture;
    unsigned int slot;
    unsigned char index;
    char pad09[3];
} TextureRequest;

typedef struct {
    char *texture;
    int size;
    unsigned int key;
} Texture;

typedef struct {
    char pad00[0x10];
    void *binding;
    char pad14[0x10];
    unsigned int keys[3];
    int model_size;
    int sizes[3];
} Slot;

typedef struct {
    char pad00[0x2D8];
    Slot *slots;
} Level;

extern ModelRequest D_001E1D20[];
extern TextureRequest D_001E1D88[];
extern int D_001E1F5C;
extern int D_001E1F60;
extern Level *D_001E00A8;
extern int func_108B30(void *binding, void *model, int count,
                       Texture *textures, int flag, int a5, int a6);

void func_02D378(void)
{
    ModelRequest *request;
    ModelRequest *end = D_001E1D20 + D_001E1F5C;
    Texture textures[5];

    textures[0].texture = 0;
    textures[0].size = 0;
    textures[0].key = 0xB9C25B73;
    textures[1].texture = 0;
    textures[1].size = 0;
    textures[1].key = 0xB51670D1;

    for (request = D_001E1D20; request < end; request++) {
        if (request->model != 0) {
            Slot *slot = &D_001E00A8->slots[request->slot];
            TextureRequest *item;
            TextureRequest *texture_end = D_001E1D88 + D_001E1F60;
            int count = 2;

            for (item = D_001E1D88; item < texture_end; item++) {
                if (item->texture != 0 && item->slot == request->slot) {
                    textures[count].texture = item->texture;
                    textures[count].size = slot->sizes[item->index];
                    textures[count].key = slot->keys[item->index];
                    count++;
                }
            }
            func_108B30(slot->binding, request->model, count, textures, 1, 0, 1);
        }
    }
}
