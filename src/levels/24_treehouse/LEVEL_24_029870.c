/* RAC5 role
 * Symbol: func_029870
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
 * Evidence: func_023058 reads a level value from the item record and the
 *   effects use one level less before frame 40. func_014D78 formats and
 *   submits a text line for the item, and func_018E18 stores the requested
 *   state. Accepted neighbouring sources call this menu a sound test, so the
 *   purpose of the screen is still an interpretation.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x029870; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x029870 */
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

extern Menu D_001FD8B0;
extern Set D_001DE0D0[];
extern Emitter D_001DE3E8;
extern float D_001DE408[3];
extern Slot D_001FD9F0[32];
extern unsigned char D_001C51DC, D_001C51DD;
extern int D_001C51D8;
extern Sound *D_001C51E4;
extern unsigned int D_001C4C38;
extern unsigned char D_00201040[];
extern Matrix D_001E8B40;

extern void func_08CE98(float step);
extern void func_091BE8(void);
extern int func_023058(int slot, int bank);
extern void func_099710(void);
extern void func_02B7B8(int handle, float *position, Emitter *emitter);
extern void func_014D78(unsigned char *object, int id);
extern void func_100940(void *slot);
extern void func_018E18(int mode, int argument);
extern int func_022C78(int slot, int bank);
extern int func_02A038(Menu *menu, int id, int level);
extern void func_0215B0(void *record, int id, int variant, int index);
extern void func_029BF0(unsigned int index, int style, int reset);
extern unsigned char func_074F20(const Slot *slot);
extern void func_02A438(void);
extern void func_090820(int first, int last);
extern void func_091D90(void);
extern void func_019AE0(void);
extern void func_075AA0(void *context);
extern float func_0767B0(float angle);
extern void func_075AC8(float angle_x, float angle_y, float near_z, float far_z);
extern void func_0766E0(void);
extern void func_075D20(void *unused, const void *view, const void *projection, void *visibility);
extern void func_075AE8(void *planes);
extern void func_027BE8(float *first, float *second);
extern void func_091F28(void *context, float *first, float *second, int mode);
extern void func_090940(int first, int last, int frame, int mode);
extern void func_092580(int frame);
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
        SND_PlayPositionalSound(*slot, &menu->m[12], 0.0f, 0, D_001C4C38);
}

void func_029870(void)
{
    unsigned int frame;
    unsigned int i;
    int level;
    float scale, value;
    float first[16], second[16];
    const float angle = 0.5497787594795227f;

    func_08CE98(0.033333335f);
    func_091BE8();
    level = func_023058(D_001FD8B0.sound_id, -1);
    func_099710();
    D_001FD8B0.frame++;
    if (!D_001C51DC && (float)D_001FD8B0.frame >= 40.0f - D_001DE3E8.a) {
        func_02B7B8(D_001C51D8, D_001DE408, &D_001DE3E8);
        D_001C51DC = 1;
    }
    frame = D_001FD8B0.frame;

    if (frame > 80) {
        Slot *slot;

        func_014D78(D_00201040, D_001FD8B0.sound_id);
        D_001FD8B0.frame = 0;
        SND_StopPositionalSound(D_001FD8B0.sound, 1);
        slot = D_001FD9F0;
        do {
            func_100940(slot);
            ++slot;
        } while (slot < D_001FD9F0 + 32);
        func_018E18(4, 0);
        return;
    }

    if (frame == 40) {
        D_001C51DD = func_022C78(D_001FD8B0.sound_id, -1);
        func_02A038(&D_001FD8B0, D_001FD8B0.sound_id, level);
        func_0215B0(D_001FD8B0.preview, D_001FD8B0.sound_id, -1, -1);
        value = D_001DE0D0[D_001FD8B0.selected].variants[D_001C51DD].scale;
        scale = 1.0f;
        if (value != 0.0f)
            scale = value;
        D_001FD8B0.scale = scale;
        PlayPreview(&D_001C51E4, &D_001FD8B0);
        for (i = 0; i < 16; ++i)
            func_029BF0(i, level, 1);
    } else {
        Slot *slot = D_001FD9F0;
        int slot_level = level - (frame < 40);
        for (i = 0; i < 16; ++i, ++slot) {
            if (func_074F20(slot))
                func_029BF0(i, slot_level, 1);
        }
    }

    func_02A438();
    func_090820(30, 31);
    func_091D90();
    SND_LevelUpdate((const Matrix *)&D_001FD8B0, (const Matrix *)&D_001FD8B0);
    func_019AE0();
    func_075AA0(&D_001E8B40);
    func_075AC8(func_0767B0(angle), angle, 1.0f, 10000.0f);
    func_0766E0();
    func_075D20(0, 0, 0, 0);
    func_075AE8(0);
    func_027BE8(first, second);
    func_091F28(&D_001E8B40, first, second, 0);
    Gum_DirtyAllMatricies();
    func_090940(30, 31, 0, 0);
    func_092580(0);
}
