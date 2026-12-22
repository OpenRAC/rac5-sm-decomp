/* RAC5 role
 * Symbol: func_02CAF0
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
 * Evidence: func_025C38 reads a level value from the item record and the
 *   effects use one level less before frame 40. func_0168A8 formats and
 *   submits a text line for the item, and func_01B188 stores the requested
 *   state. Accepted neighbouring sources call this menu a sound test, so the
 *   purpose of the screen is still an interpretation.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x02CAF0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x02CAF0 */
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

extern Menu D_00248EB0;
extern Set D_002222D0[];
extern Emitter D_002225E8;
extern float D_00222608[3];
extern Slot D_00248FF0[32];
extern unsigned char D_002091DC, D_002091DD;
extern int D_002091D8;
extern Sound *D_002091E4;
extern unsigned int D_00208C38;
extern unsigned char D_0024C650[];
extern Matrix D_0022CD40;

extern void func_09A768(float step);
extern void func_09F360(void);
extern int func_025C38(int slot, int bank);
extern void func_0A6780(void);
extern void func_02EA38(int handle, float *position, Emitter *emitter);
extern void func_0168A8(unsigned char *object, int id);
extern void func_10EEE0(void *slot);
extern void func_01B188(int mode, int argument);
extern int func_025800(int slot, int bank);
extern int func_02D2B8(Menu *menu, int id, int level);
extern void func_024198(void *record, int id, int variant, int index);
extern void func_02CE70(unsigned int index, int style, int reset);
extern unsigned char func_0810A0(const Slot *slot);
extern void func_02D6B8(void);
extern void func_09DF98(int first, int last);
extern void func_09F508(void);
extern void func_01BE50(void);
extern void func_081C20(void *context);
extern float func_0829A0(float angle);
extern void func_081C48(float angle_x, float angle_y, float near_z, float far_z);
extern void func_0828D0(void);
extern void func_081F10(void *unused, const void *view, const void *projection, void *visibility);
extern void func_081C68(void *planes);
extern void func_02AE70(float *first, float *second);
extern void func_09F6A0(void *context, float *first, float *second, int mode);
extern void func_09E0B8(int first, int last, int frame, int mode);
extern void func_09FCF8(int frame);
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
        SND_PlayPositionalSound(*slot, &menu->m[12], 0.0f, 0, D_00208C38);
}

void func_02CAF0(void)
{
    unsigned int frame;
    unsigned int i;
    int level;
    float scale, value;
    float first[16], second[16];
    const float angle = 0.5497787594795227f;

    func_09A768(0.033333335f);
    func_09F360();
    level = func_025C38(D_00248EB0.sound_id, -1);
    func_0A6780();
    D_00248EB0.frame++;
    if (!D_002091DC && (float)D_00248EB0.frame >= 40.0f - D_002225E8.a) {
        func_02EA38(D_002091D8, D_00222608, &D_002225E8);
        D_002091DC = 1;
    }
    frame = D_00248EB0.frame;

    if (frame > 80) {
        Slot *slot;

        func_0168A8(D_0024C650, D_00248EB0.sound_id);
        D_00248EB0.frame = 0;
        SND_StopPositionalSound(D_00248EB0.sound, 1);
        slot = D_00248FF0;
        do {
            func_10EEE0(slot);
            ++slot;
        } while (slot < D_00248FF0 + 32);
        func_01B188(4, 0);
        return;
    }

    if (frame == 40) {
        D_002091DD = func_025800(D_00248EB0.sound_id, -1);
        func_02D2B8(&D_00248EB0, D_00248EB0.sound_id, level);
        func_024198(D_00248EB0.preview, D_00248EB0.sound_id, -1, -1);
        value = D_002222D0[D_00248EB0.selected].variants[D_002091DD].scale;
        scale = 1.0f;
        if (value != 0.0f)
            scale = value;
        D_00248EB0.scale = scale;
        PlayPreview(&D_002091E4, &D_00248EB0);
        for (i = 0; i < 16; ++i)
            func_02CE70(i, level, 1);
    } else {
        Slot *slot = D_00248FF0;
        int slot_level = level - (frame < 40);
        for (i = 0; i < 16; ++i, ++slot) {
            if (func_0810A0(slot))
                func_02CE70(i, slot_level, 1);
        }
    }

    func_02D6B8();
    func_09DF98(30, 31);
    func_09F508();
    SND_LevelUpdate((const Matrix *)&D_00248EB0, (const Matrix *)&D_00248EB0);
    func_01BE50();
    func_081C20(&D_0022CD40);
    func_081C48(func_0829A0(angle), angle, 1.0f, 10000.0f);
    func_0828D0();
    func_081F10(0, 0, 0, 0);
    func_081C68(0);
    func_02AE70(first, second);
    func_09F6A0(&D_0022CD40, first, second, 0);
    Gum_DirtyAllMatricies();
    func_09E0B8(30, 31, 0, 0);
    func_09FCF8(0);
}
