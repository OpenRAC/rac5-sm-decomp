/* RAC5 role
 * Symbol: func_0268C0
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
 * Evidence: func_0200B8 reads a level value from the item record and the
 *   effects use one level less before frame 40. func_013AE0 formats and
 *   submits a text line for the item, and func_016E40 stores the requested
 *   state. Accepted neighbouring sources call this menu a sound test, so the
 *   purpose of the screen is still an interpretation.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0268C0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0268C0 */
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

extern Menu D_001835B0;
extern Set D_0016A7D0[];
extern Emitter D_0016AAE8;
extern float D_0016AB08[3];
extern Slot D_001836F0[32];
extern unsigned char D_001538DC, D_001538DD;
extern int D_001538D8;
extern Sound *D_001538E4;
extern unsigned int D_00153338;
extern unsigned char D_00186D40[];
extern Matrix D_00175240;

extern void func_084E68(float step);
extern void func_089950(void);
extern int func_0200B8(int slot, int bank);
extern void func_08E510(void);
extern void func_028808(int handle, float *position, Emitter *emitter);
extern void func_013AE0(unsigned char *object, int id);
extern void func_0E7088(void *slot);
extern void func_016E40(int mode, int argument);
extern int func_01FCD8(int slot, int bank);
extern int func_027088(Menu *menu, int id, int level);
extern void func_01E778(void *record, int id, int variant, int index);
extern void func_026C40(unsigned int index, int style, int reset);
extern unsigned char func_06D178(const Slot *slot);
extern void func_027488(void);
extern void func_088588(int first, int last);
extern void func_089AF8(void);
extern void func_017B08(void);
extern void func_06DCF8(void *context);
extern float func_06EBC0(float angle);
extern void func_06DD20(float angle_x, float angle_y, float near_z, float far_z);
extern void func_06EAF0(void);
extern void func_06E130(void *unused, const void *view, const void *projection, void *visibility);
extern void func_06DD40(void *planes);
extern void func_024C40(float *first, float *second);
extern void func_089C90(void *context, float *first, float *second, int mode);
extern void func_0886A8(int first, int last, int frame, int mode);
extern void func_08A2E8(int frame);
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
        SND_PlayPositionalSound(*slot, &menu->m[12], 0.0f, 0, D_00153338);
}

void func_0268C0(void)
{
    unsigned int frame;
    unsigned int i;
    int level;
    float scale, value;
    float first[16], second[16];
    const float angle = 0.5497787594795227f;

    func_084E68(0.033333335f);
    func_089950();
    level = func_0200B8(D_001835B0.sound_id, -1);
    func_08E510();
    D_001835B0.frame++;
    if (!D_001538DC && (float)D_001835B0.frame >= 40.0f - D_0016AAE8.a) {
        func_028808(D_001538D8, D_0016AB08, &D_0016AAE8);
        D_001538DC = 1;
    }
    frame = D_001835B0.frame;

    if (frame > 80) {
        Slot *slot;

        func_013AE0(D_00186D40, D_001835B0.sound_id);
        D_001835B0.frame = 0;
        SND_StopPositionalSound(D_001835B0.sound, 1);
        slot = D_001836F0;
        do {
            func_0E7088(slot);
            ++slot;
        } while (slot < D_001836F0 + 32);
        func_016E40(4, 0);
        return;
    }

    if (frame == 40) {
        D_001538DD = func_01FCD8(D_001835B0.sound_id, -1);
        func_027088(&D_001835B0, D_001835B0.sound_id, level);
        func_01E778(D_001835B0.preview, D_001835B0.sound_id, -1, -1);
        value = D_0016A7D0[D_001835B0.selected].variants[D_001538DD].scale;
        scale = 1.0f;
        if (value != 0.0f)
            scale = value;
        D_001835B0.scale = scale;
        PlayPreview(&D_001538E4, &D_001835B0);
        for (i = 0; i < 16; ++i)
            func_026C40(i, level, 1);
    } else {
        Slot *slot = D_001836F0;
        int slot_level = level - (frame < 40);
        for (i = 0; i < 16; ++i, ++slot) {
            if (func_06D178(slot))
                func_026C40(i, slot_level, 1);
        }
    }

    func_027488();
    func_088588(30, 31);
    func_089AF8();
    SND_LevelUpdate((const Matrix *)&D_001835B0, (const Matrix *)&D_001835B0);
    func_017B08();
    func_06DCF8(&D_00175240);
    func_06DD20(func_06EBC0(angle), angle, 1.0f, 10000.0f);
    func_06EAF0();
    func_06E130(0, 0, 0, 0);
    func_06DD40(0);
    func_024C40(first, second);
    func_089C90(&D_00175240, first, second, 0);
    Gum_DirtyAllMatricies();
    func_0886A8(30, 31, 0, 0);
    func_08A2E8(0);
}
