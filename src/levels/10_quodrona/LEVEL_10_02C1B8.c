/* RAC5 role
 * Symbol: func_02C1B8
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
 * Evidence: func_024C40 reads a level value from the item record and the
 *   effects use one level less before frame 40. func_015EB8 formats and
 *   submits a text line for the item, and func_019EA8 stores the requested
 *   state. Accepted neighbouring sources call this menu a sound test, so the
 *   purpose of the screen is still an interpretation.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x02C1B8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x02C1B8 */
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

extern Menu D_0023ADB0;
extern Set D_002162D0[];
extern Emitter D_002165E8;
extern float D_00216608[3];
extern Slot D_0023AEF0[32];
extern unsigned char D_001FD55C, D_001FD55D;
extern int D_001FD558;
extern Sound *D_001FD564;
extern unsigned int D_001FCFB8;
extern unsigned char D_0023E540[];
extern Matrix D_00220D40;

extern void func_094408(float step);
extern void func_099158(void);
extern int func_024C40(int slot, int bank);
extern void func_0A0F70(void);
extern void func_02E100(int handle, float *position, Emitter *emitter);
extern void func_015EB8(unsigned char *object, int id);
extern void func_108F08(void *slot);
extern void func_019EA8(int mode, int argument);
extern int func_024808(int slot, int bank);
extern int func_02C980(Menu *menu, int id, int level);
extern void func_023038(void *record, int id, int variant, int index);
extern void func_02C538(unsigned int index, int style, int reset);
extern unsigned char func_07AE58(const Slot *slot);
extern void func_02CD80(void);
extern void func_097D90(int first, int last);
extern void func_099300(void);
extern void func_01AB70(void);
extern void func_07B9D8(void *context);
extern float func_07C6E8(float angle);
extern void func_07BA00(float angle_x, float angle_y, float near_z, float far_z);
extern void func_07C618(void);
extern void func_07BC58(void *unused, const void *view, const void *projection, void *visibility);
extern void func_07BA20(void *planes);
extern void func_02A480(float *first, float *second);
extern void func_099498(void *context, float *first, float *second, int mode);
extern void func_097EB0(int first, int last, int frame, int mode);
extern void func_099AF0(int frame);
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
        SND_PlayPositionalSound(*slot, &menu->m[12], 0.0f, 0, D_001FCFB8);
}

void func_02C1B8(void)
{
    unsigned int frame;
    unsigned int i;
    int level;
    float scale, value;
    float first[16], second[16];
    const float angle = 0.5497787594795227f;

    func_094408(0.033333335f);
    func_099158();
    level = func_024C40(D_0023ADB0.sound_id, -1);
    func_0A0F70();
    D_0023ADB0.frame++;
    if (!D_001FD55C && (float)D_0023ADB0.frame >= 40.0f - D_002165E8.a) {
        func_02E100(D_001FD558, D_00216608, &D_002165E8);
        D_001FD55C = 1;
    }
    frame = D_0023ADB0.frame;

    if (frame > 80) {
        Slot *slot;

        func_015EB8(D_0023E540, D_0023ADB0.sound_id);
        D_0023ADB0.frame = 0;
        SND_StopPositionalSound(D_0023ADB0.sound, 1);
        slot = D_0023AEF0;
        do {
            func_108F08(slot);
            ++slot;
        } while (slot < D_0023AEF0 + 32);
        func_019EA8(4, 0);
        return;
    }

    if (frame == 40) {
        D_001FD55D = func_024808(D_0023ADB0.sound_id, -1);
        func_02C980(&D_0023ADB0, D_0023ADB0.sound_id, level);
        func_023038(D_0023ADB0.preview, D_0023ADB0.sound_id, -1, -1);
        value = D_002162D0[D_0023ADB0.selected].variants[D_001FD55D].scale;
        scale = 1.0f;
        if (value != 0.0f)
            scale = value;
        D_0023ADB0.scale = scale;
        PlayPreview(&D_001FD564, &D_0023ADB0);
        for (i = 0; i < 16; ++i)
            func_02C538(i, level, 1);
    } else {
        Slot *slot = D_0023AEF0;
        int slot_level = level - (frame < 40);
        for (i = 0; i < 16; ++i, ++slot) {
            if (func_07AE58(slot))
                func_02C538(i, slot_level, 1);
        }
    }

    func_02CD80();
    func_097D90(30, 31);
    func_099300();
    SND_LevelUpdate((const Matrix *)&D_0023ADB0, (const Matrix *)&D_0023ADB0);
    func_01AB70();
    func_07B9D8(&D_00220D40);
    func_07BA00(func_07C6E8(angle), angle, 1.0f, 10000.0f);
    func_07C618();
    func_07BC58(0, 0, 0, 0);
    func_07BA20(0);
    func_02A480(first, second);
    func_099498(&D_00220D40, first, second, 0);
    Gum_DirtyAllMatricies();
    func_097EB0(30, 31, 0, 0);
    func_099AF0(0);
}
