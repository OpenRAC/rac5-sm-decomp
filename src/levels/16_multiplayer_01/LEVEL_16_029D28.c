/* RAC5 role
 * Symbol: func_029D28
 * Name: UpdateItemUpgradeScreen
 * Kind: inferred
 * Subsystem: Menu / Item presentation
 * Confidence: medium
 * Behavior: Advances the screen by one frame. The emitter effect starts
 *   shortly before frame 40, and at frame 40 the shown item changes from its
 *   previous level to its current level with a sound and restarted effects.
 *   After frame 80 it prints the item message, stops the sound, clears 32
 *   effect slots and requests state 4. On every other frame it restarts
 *   finished effects and draws the view.
 * Evidence: func_022C28 reads a level value from the item record and the
 *   effects use one level less before frame 40. func_0153A8 formats and
 *   submits a text line for the item, and func_018B98 stores the requested
 *   state. Accepted neighbouring sources call this menu a sound test, so the
 *   purpose of the screen is still an interpretation.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x029D28; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x029D28 */
typedef struct GDE_Sound Sound;
typedef struct PositionalSound PositionalSound;

typedef struct {
    float m[16];
} Matrix;

typedef struct {
    float m[16];
    unsigned char pad40[0x60];
    float scale;
    unsigned char preview[0x58];
    PositionalSound *sound;
    int sound_id;
    int selected;
    unsigned int frame;
} Menu;

typedef struct {
    float x;
    float y;
    float scale;
    float offset;
    unsigned char rotate;
    unsigned char pad11[3];
} Row;

typedef struct {
    Row variants[2];
} Set;

typedef struct {
    unsigned char record[0x50];
    unsigned char enabled;
    unsigned char pad51[0xB];
} Slot;

typedef struct {
    float a;
    float b;
    float vector[3];
    unsigned int word[3];
} Emitter;

extern Menu D_001E06B0;
extern Set D_001C2318[];
extern Emitter D_001C2630;
extern float D_001C2650[3];
extern Slot D_001E07F0[32];
extern unsigned char D_001A208C, D_001A208D;
extern int D_001A2088;
extern Sound *D_001A2094;
extern unsigned int D_001A1AE4;
extern unsigned char D_001E4090[];
extern Matrix D_001CCC80;

extern void func_0852F0(float step);
extern void func_089810(void);
extern int func_022C28(int slot, int bank);
extern void func_08F148(void);
extern void func_02BC70(int handle, float *position, Emitter *emitter);
extern void func_0153A8(unsigned char *object, int id);
extern void func_0EC960(void *slot);
extern void func_018B98(int mode, int argument);
extern int func_022868(int slot, int bank);
extern int func_02A4F0(Menu *menu, int id, int level);
extern void func_0211E8(void *record, int id, int variant, int index);
extern void func_02A0A8(unsigned int index, int style, int reset);
extern unsigned char func_06B5D8(const Slot *slot);
extern void func_02A8F0(void);
extern void func_088438(int first, int last);
extern void func_0899B8(void);
extern void func_019B60(void);
extern void func_06E4C8(void *context);
extern float func_06F3A8(float angle);
extern void func_06E4F0(float angle_x, float angle_y, float near_z, float far_z);
extern void func_06F2D8(void);
extern void func_06E918(void *unused, const void *view, const void *projection, void *visibility);
extern void func_06E510(void *planes);
extern void func_0280F0(float *first, float *second);
extern void func_089B50(void *context, float *first, float *second, int mode);
extern void func_088558(int first, int last, int frame, int mode);
extern void func_08A1A8(int frame);
extern void SND_StopPositionalSound(PositionalSound *sound, int immediate)
    __asm__("SND_StopPositionalSound__FP14SND_Positionalb");
extern void SND_PlayPositionalSound(Sound *sound, const float *position, float volume,
                                     PositionalSound **out, unsigned int id)
    __asm__("SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi");
extern void SND_LevelUpdate(const Matrix *view, const Matrix *listener)
    __asm__("SND_LevelUpdate__FPC7MATRIX4T0");
extern void Gum_DirtyAllMatricies(void)
    __asm__("DirtyAllMatricies__Q34scee3Psp3Gumv");

static __inline__ void PlayPreview(Sound *const *slot, Menu *menu)
{
    if (*slot)
        SND_PlayPositionalSound(*slot, &menu->m[12], 0.0f, 0, D_001A1AE4);
}

void func_029D28(void)
{
    unsigned int frame;
    unsigned int i;
    int level;
    float scale, value;
    float first[16], second[16];
    const float angle = 0.5497787594795227f;

    func_0852F0(0.033333335f);
    func_089810();
    level = func_022C28(D_001E06B0.sound_id, -1);
    func_08F148();
    D_001E06B0.frame++;
    if (!D_001A208C && (float)D_001E06B0.frame >= 40.0f - D_001C2630.a) {
        func_02BC70(D_001A2088, D_001C2650, &D_001C2630);
        D_001A208C = 1;
    }
    frame = D_001E06B0.frame;

    if (frame > 80) {
        Slot *slot;

        func_0153A8(D_001E4090, D_001E06B0.sound_id);
        D_001E06B0.frame = 0;
        SND_StopPositionalSound(D_001E06B0.sound, 1);
        slot = D_001E07F0;
        do {
            func_0EC960(slot);
            ++slot;
        } while (slot < D_001E07F0 + 32);
        func_018B98(4, 0);
        return;
    }

    if (frame == 40) {
        D_001A208D = func_022868(D_001E06B0.sound_id, -1);
        func_02A4F0(&D_001E06B0, D_001E06B0.sound_id, level);
        func_0211E8(D_001E06B0.preview, D_001E06B0.sound_id, -1, -1);
        value = D_001C2318[D_001E06B0.selected].variants[D_001A208D].scale;
        scale = 1.0f;
        if (value != 0.0f)
            scale = value;
        D_001E06B0.scale = scale;
        PlayPreview(&D_001A2094, &D_001E06B0);
        for (i = 0; i < 16; ++i)
            func_02A0A8(i, level, 1);
    } else {
        Slot *slot = D_001E07F0;
        int slot_level = level - (frame < 40);
        for (i = 0; i < 16; ++i, ++slot) {
            if (func_06B5D8(slot))
                func_02A0A8(i, slot_level, 1);
        }
    }

    func_02A8F0();
    func_088438(30, 31);
    func_0899B8();
    SND_LevelUpdate((const Matrix *)&D_001E06B0, (const Matrix *)&D_001E06B0);
    func_019B60();
    func_06E4C8(&D_001CCC80);
    func_06E4F0(func_06F3A8(angle), angle, 1.0f, 10000.0f);
    func_06F2D8();
    func_06E918(0, 0, 0, 0);
    func_06E510(0);
    func_0280F0(first, second);
    func_089B50(&D_001CCC80, first, second, 0);
    Gum_DirtyAllMatricies();
    func_088558(30, 31, 0, 0);
    func_08A1A8(0);
}
