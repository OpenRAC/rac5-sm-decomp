/* RAC5 role
 * Symbol: func_029E80
 * Name: BindQueuedSkinTextures
 * Kind: descriptive
 * Subsystem: Core / Hero skins
 * Confidence: high
 * Behavior: Walks the queued models. For each model that was loaded it
 *   builds a texture list of two fixed keys without data, followed by every
 *   queued texture that was loaded for the same skin with its size and key,
 *   and passes the skin's binding, the model and the list to the binder.
 *   Returns nothing.
 * Evidence: The routine at 0x02D048 fills the same queues D_001396A0 and
 *   D_00139708 with loaded data and counts them in D_001398DC and D_001398E0;
 *   func_0E0878 binds model textures from a list of data, size and key. The
 *   list has room for three textures of one skin, which is not checked here.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x029E80; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x029E80 */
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

extern int D_001398DC;
extern int D_001398E0;
extern Level *D_00137A28;
extern ModelRequest D_001396A0[];
extern TextureRequest D_00139708[];

extern int func_0E0878(void *binding, void *model, int count, Texture *textures, int flag, int a5, int a6);

void func_029E80(void)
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
    model = D_001396A0;
    model_end = model + D_001398DC;
    for (; model < model_end; model++) {
        if (model->data != 0) {
            skin = &D_00137A28->skins[model->index];
            count = 2;
            request = D_00139708;
            request_end = request + D_001398E0;
            for (; request < request_end; request++) {
                if (request->data != 0 && request->index == model->index) {
                    textures[count].data = request->data;
                    textures[count].size = skin->sizes[request->slot];
                    textures[count].key = skin->keys[request->slot];
                    count++;
                }
            }
            func_0E0878(skin->binding, model->data, count, textures, 1, 0, 1);
        }
    }
}
