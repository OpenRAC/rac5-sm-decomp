/* RAC5 role
 * Symbol: func_02D378
 * Name: BindQueuedSkinTextures
 * Kind: descriptive
 * Subsystem: Core / Hero skins
 * Confidence: high
 * Behavior: Walks the queued models. For each model that was loaded it
 *   builds a texture list of two fixed keys without data, followed by every
 *   queued texture that was loaded for the same skin with its size and key,
 *   and passes the skin's binding, the model and the list to the binder.
 *   Returns nothing.
 * Evidence: The routine at 0x02D048 fills the same queues D_001E1D20 and
 *   D_001E1D88 with loaded data and counts them in D_001E1F5C and D_001E1F60;
 *   func_108B30 binds model textures from a list of data, size and key. The
 *   list has room for three textures of one skin, which is not checked here.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x02D378; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x02D378 */
typedef struct {
    char *data;
    int index;
} ModelRequest;

typedef struct {
    char *data;
    int index;
    unsigned char slot;
} TextureRequest;

typedef struct {
    char *data;
    int size;
    unsigned int key;
} Texture;

typedef struct {
    int id;
    int ids[3];
    void *binding;
    char pad14[0x10];
    unsigned int keys[3];
    int size;
    int sizes[3];
} Skin;

typedef struct {
    char pad00[0x2D8];
    Skin *skins;
} Level;

extern int D_001E1F5C;
extern int D_001E1F60;
extern Level *D_001E00A8;
extern ModelRequest D_001E1D20[];
extern TextureRequest D_001E1D88[];

extern int func_108B30(void *binding, void *model, int count, Texture *textures, int flag, int a5, int a6);

void func_02D378(void)
{
    Texture textures[5];
    ModelRequest *model;
    ModelRequest *model_end;
    TextureRequest *request;
    TextureRequest *request_end;
    Skin *skin;
    int count;

    textures[0].data = 0;
    textures[0].size = 0;
    textures[0].key = 0xB9C25B73;
    textures[1].data = 0;
    textures[1].size = 0;
    textures[1].key = 0xB51670D1;
    model = D_001E1D20;
    model_end = model + D_001E1F5C;
    for (; model < model_end; model++) {
        if (model->data != 0) {
            skin = &D_001E00A8->skins[model->index];
            count = 2;
            request = D_001E1D88;
            request_end = request + D_001E1F60;
            for (; request < request_end; request++) {
                if (request->data != 0 && request->index == model->index) {
                    textures[count].data = request->data;
                    textures[count].size = skin->sizes[request->slot];
                    textures[count].key = skin->keys[request->slot];
                    count++;
                }
            }
            func_108B30(skin->binding, model->data, count, textures, 1, 0, 1);
        }
    }
}
