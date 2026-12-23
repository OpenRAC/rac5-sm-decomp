/* RAC5 role
 * Symbol: func_0F4BE8
 * Name: PrepareSkinPreview
 * Kind: descriptive
 * Subsystem: Multiplayer / Skin selection
 * Confidence: high
 * Behavior: Fills a preview slot with the skin at the given index of the
 *   skin list. The skin with key 0xF0D4EEDD goes to func_0F4AA0 while it is
 *   locked. Otherwise it finds the model and the skin, sets a fixed pose
 *   matrix and scale, starts the animation and returns 1; it returns 0 when
 *   the model is missing.
 * Evidence: The keys come from D_00117308 and the lock test is
 *   MEMCARD_GetDanSkinUnlocked. The matrix is a copy of D_0012DD00 with 4 on
 *   its diagonal and -1 as depth, and the scale is D_0011F044. The roles of
 *   func_08D7E0 and func_06B440 are only partly known.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0F4BE8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0F4BE8 */
typedef struct {
    float m[16];
} Matrix;

typedef struct {
    char pad_00[0x20];
    unsigned int key;
    char pad_24[0x10];
} Skin;

typedef struct {
    char pad_00[4];
    Skin *skins;
    char pad_08[0x1C];
    unsigned int key;
    char pad_28[0x14];
    unsigned char skin_count;
    char pad_3D[7];
} Model;

typedef struct {
    char pad_00[0x34];
    Model *models;
    unsigned int model_count;
} Assets;

typedef struct {
    char pad_00[0x5C];
    Matrix matrix;
    int frame;
    unsigned int color;
    float scale;
    char flag_A8;
    char pad_A9;
    short word_AA;
    Skin *skin;
} Slot;

extern Assets *D_00116F80;
extern unsigned int D_00117308[];
extern Matrix D_0012DD00;
extern float D_0011F044[];

extern int MEMCARD_GetDanSkinUnlocked(void) __asm__("MEMCARD_GetDanSkinUnlocked__Fv");
extern int func_0F4AA0(Slot *slot);
extern int func_08D7E0(Slot *slot);
extern void func_06B440(Slot *slot, int mode);
extern void func_068600(Slot *slot);

static __inline__ Model *FindModel(unsigned int key)
{
    unsigned int i;

    for (i = 0; i < D_00116F80->model_count; i++) {
        if (D_00116F80->models[i].key == key)
            return &D_00116F80->models[i];
    }
    return 0;
}

static __inline__ void CopyMatrix(float *out, const float *in)
{
    out[8] = in[8];
    out[9] = in[9];
    out[10] = in[10];
    out[11] = in[11];
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
    out[3] = in[3];
    out[4] = in[4];
    out[5] = in[5];
    out[6] = in[6];
    out[7] = in[7];
    out[12] = in[12];
    out[13] = in[13];
    out[14] = in[14];
    out[15] = in[15];
}

int func_0F4BE8(Slot *slot, unsigned int index)
{
    Model *model;
    int i;

    if (D_00117308[index] == 0xF0D4EEDD && !MEMCARD_GetDanSkinUnlocked())
        return func_0F4AA0(slot);
    model = FindModel(0xC7358C6B);
    if (model == 0)
        return 0;
    slot->skin = model->skins;
    for (i = 0; i < model->skin_count; i++) {
        if (model->skins[i].key == D_00117308[index]) {
            slot->skin = &model->skins[i];
            break;
        }
    }
    slot->word_AA = 0;
    slot->flag_A8 = 0;
    slot->frame = 0;
    CopyMatrix(slot->matrix.m, D_0012DD00.m);
    slot->matrix.m[0] = 4.0f;
    slot->matrix.m[5] = 4.0f;
    slot->matrix.m[10] = 4.0f;
    slot->matrix.m[14] = -1.0f;
    slot->scale = D_0011F044[0];
    func_08D7E0(slot);
    func_06B440(slot, 1);
    func_068600(slot);
    return 1;
}
