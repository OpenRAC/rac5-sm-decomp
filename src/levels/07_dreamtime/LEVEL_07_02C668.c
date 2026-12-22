/* RAC5 role
 * Symbol: func_02C668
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
 * Evidence: func_0258A0 reads a level value from the item record and the
 *   effects use one level less before frame 40. func_0164D8 formats and
 *   submits a text line for the item, and func_01AEE8 stores the requested
 *   state. Accepted neighbouring sources call this menu a sound test, so the
 *   purpose of the screen is still an interpretation.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x02C668; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x02C668 */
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

extern Menu D_002472B0;
extern Set D_00222050[];
extern Emitter D_00222368;
extern float D_00222388[3];
extern Slot D_002473F0[32];
extern unsigned char D_0020885C, D_0020885D;
extern int D_00208858;
extern Sound *D_00208864;
extern unsigned int D_002082B8;
extern unsigned char D_0024AA40[];
extern Matrix D_0022CAC0;

extern void func_095F20(float step);
extern void func_09AC70(void);
extern int func_0258A0(int slot, int bank);
extern void func_0A1E70(void);
extern void func_02E5B0(int handle, float *position, Emitter *emitter);
extern void func_0164D8(unsigned char *object, int id);
extern void func_10C268(void *slot);
extern void func_01AEE8(int mode, int argument);
extern int func_025468(int slot, int bank);
extern int func_02CE30(Menu *menu, int id, int level);
extern void func_023C98(void *record, int id, int variant, int index);
extern void func_02C9E8(unsigned int index, int style, int reset);
extern unsigned char func_07C9A8(const Slot *slot);
extern void func_02D230(void);
extern void func_0998A8(int first, int last);
extern void func_09AE18(void);
extern void func_01BBB0(void);
extern void func_07D528(void *context);
extern float func_07E238(float angle);
extern void func_07D550(float angle_x, float angle_y, float near_z, float far_z);
extern void func_07E168(void);
extern void func_07D7A8(void *unused, const void *view, const void *projection, void *visibility);
extern void func_07D570(void *planes);
extern void func_02A9E8(float *first, float *second);
extern void func_09AFB0(void *context, float *first, float *second, int mode);
extern void func_0999C8(int first, int last, int frame, int mode);
extern void func_09B608(int frame);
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
        SND_PlayPositionalSound(*slot, &menu->m[12], 0.0f, 0, D_002082B8);
}

void func_02C668(void)
{
    unsigned int frame;
    unsigned int i;
    int level;
    float scale, value;
    float first[16], second[16];
    const float angle = 0.5497787594795227f;

    func_095F20(0.033333335f);
    func_09AC70();
    level = func_0258A0(D_002472B0.sound_id, -1);
    func_0A1E70();
    D_002472B0.frame++;
    if (!D_0020885C && (float)D_002472B0.frame >= 40.0f - D_00222368.a) {
        func_02E5B0(D_00208858, D_00222388, &D_00222368);
        D_0020885C = 1;
    }
    frame = D_002472B0.frame;

    if (frame > 80) {
        Slot *slot;

        func_0164D8(D_0024AA40, D_002472B0.sound_id);
        D_002472B0.frame = 0;
        SND_StopPositionalSound(D_002472B0.sound, 1);
        slot = D_002473F0;
        do {
            func_10C268(slot);
            ++slot;
        } while (slot < D_002473F0 + 32);
        func_01AEE8(4, 0);
        return;
    }

    if (frame == 40) {
        D_0020885D = func_025468(D_002472B0.sound_id, -1);
        func_02CE30(&D_002472B0, D_002472B0.sound_id, level);
        func_023C98(D_002472B0.preview, D_002472B0.sound_id, -1, -1);
        value = D_00222050[D_002472B0.selected].variants[D_0020885D].scale;
        scale = 1.0f;
        if (value != 0.0f)
            scale = value;
        D_002472B0.scale = scale;
        PlayPreview(&D_00208864, &D_002472B0);
        for (i = 0; i < 16; ++i)
            func_02C9E8(i, level, 1);
    } else {
        Slot *slot = D_002473F0;
        int slot_level = level - (frame < 40);
        for (i = 0; i < 16; ++i, ++slot) {
            if (func_07C9A8(slot))
                func_02C9E8(i, slot_level, 1);
        }
    }

    func_02D230();
    func_0998A8(30, 31);
    func_09AE18();
    SND_LevelUpdate((const Matrix *)&D_002472B0, (const Matrix *)&D_002472B0);
    func_01BBB0();
    func_07D528(&D_0022CAC0);
    func_07D550(func_07E238(angle), angle, 1.0f, 10000.0f);
    func_07E168();
    func_07D7A8(0, 0, 0, 0);
    func_07D570(0);
    func_02A9E8(first, second);
    func_09AFB0(&D_0022CAC0, first, second, 0);
    Gum_DirtyAllMatricies();
    func_0999C8(30, 31, 0, 0);
    func_09B608(0);
}
