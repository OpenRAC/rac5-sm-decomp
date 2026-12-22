/* RAC5 role
 * Symbol: func_0292D8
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
 * Evidence: func_022270 reads a level value from the item record and the
 *   effects use one level less before frame 40. func_014BC0 formats and
 *   submits a text line for the item, and func_0181E0 stores the requested
 *   state. Accepted neighbouring sources call this menu a sound test, so the
 *   purpose of the screen is still an interpretation.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0292D8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0292D8 */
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

extern Menu D_001E0A30;
extern Set D_001C3898[];
extern Emitter D_001C3BB0;
extern float D_001C3BD0[3];
extern Slot D_001E0B70[32];
extern unsigned char D_001A350C, D_001A350D;
extern int D_001A3508;
extern Sound *D_001A3514;
extern unsigned int D_001A2F64;
extern unsigned char D_001E4410[];
extern Matrix D_001CE200;

extern void func_084C38(float step);
extern void func_089158(void);
extern int func_022270(int slot, int bank);
extern void func_08E160(void);
extern void func_02B220(int handle, float *position, Emitter *emitter);
extern void func_014BC0(unsigned char *object, int id);
extern void func_0EA720(void *slot);
extern void func_0181E0(int mode, int argument);
extern int func_021EB0(int slot, int bank);
extern int func_029AA0(Menu *menu, int id, int level);
extern void func_020830(void *record, int id, int variant, int index);
extern void func_029658(unsigned int index, int style, int reset);
extern unsigned char func_06AD10(const Slot *slot);
extern void func_029EA0(void);
extern void func_087D80(int first, int last);
extern void func_089300(void);
extern void func_0191A8(void);
extern void func_06DC00(void *context);
extern float func_06EA70(float angle);
extern void func_06DC28(float angle_x, float angle_y, float near_z, float far_z);
extern void func_06E9A0(void);
extern void func_06DFE0(void *unused, const void *view, const void *projection, void *visibility);
extern void func_06DC48(void *planes);
extern void func_0276A0(float *first, float *second);
extern void func_089498(void *context, float *first, float *second, int mode);
extern void func_087EA0(int first, int last, int frame, int mode);
extern void func_089AF0(int frame);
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
        SND_PlayPositionalSound(*slot, &menu->m[12], 0.0f, 0, D_001A2F64);
}

void func_0292D8(void)
{
    unsigned int frame;
    unsigned int i;
    int level;
    float scale, value;
    float first[16], second[16];
    const float angle = 0.5497787594795227f;

    func_084C38(0.033333335f);
    func_089158();
    level = func_022270(D_001E0A30.sound_id, -1);
    func_08E160();
    D_001E0A30.frame++;
    if (!D_001A350C && (float)D_001E0A30.frame >= 40.0f - D_001C3BB0.a) {
        func_02B220(D_001A3508, D_001C3BD0, &D_001C3BB0);
        D_001A350C = 1;
    }
    frame = D_001E0A30.frame;

    if (frame > 80) {
        Slot *slot;

        func_014BC0(D_001E4410, D_001E0A30.sound_id);
        D_001E0A30.frame = 0;
        SND_StopPositionalSound(D_001E0A30.sound, 1);
        slot = D_001E0B70;
        do {
            func_0EA720(slot);
            ++slot;
        } while (slot < D_001E0B70 + 32);
        func_0181E0(4, 0);
        return;
    }

    if (frame == 40) {
        D_001A350D = func_021EB0(D_001E0A30.sound_id, -1);
        func_029AA0(&D_001E0A30, D_001E0A30.sound_id, level);
        func_020830(D_001E0A30.preview, D_001E0A30.sound_id, -1, -1);
        value = D_001C3898[D_001E0A30.selected].variants[D_001A350D].scale;
        scale = 1.0f;
        if (value != 0.0f)
            scale = value;
        D_001E0A30.scale = scale;
        PlayPreview(&D_001A3514, &D_001E0A30);
        for (i = 0; i < 16; ++i)
            func_029658(i, level, 1);
    } else {
        Slot *slot = D_001E0B70;
        int slot_level = level - (frame < 40);
        for (i = 0; i < 16; ++i, ++slot) {
            if (func_06AD10(slot))
                func_029658(i, slot_level, 1);
        }
    }

    func_029EA0();
    func_087D80(30, 31);
    func_089300();
    SND_LevelUpdate((const Matrix *)&D_001E0A30, (const Matrix *)&D_001E0A30);
    func_0191A8();
    func_06DC00(&D_001CE200);
    func_06DC28(func_06EA70(angle), angle, 1.0f, 10000.0f);
    func_06E9A0();
    func_06DFE0(0, 0, 0, 0);
    func_06DC48(0);
    func_0276A0(first, second);
    func_089498(&D_001CE200, first, second, 0);
    Gum_DirtyAllMatricies();
    func_087EA0(30, 31, 0, 0);
    func_089AF0(0);
}
