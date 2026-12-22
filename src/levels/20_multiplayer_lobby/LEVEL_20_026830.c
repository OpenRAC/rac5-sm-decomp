/* RAC5 role
 * Symbol: func_026830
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
 * Evidence: func_01F8D0 reads a level value from the item record and the
 *   effects use one level less before frame 40. func_013508 formats and
 *   submits a text line for the item, and func_016950 stores the requested
 *   state. Accepted neighbouring sources call this menu a sound test, so the
 *   purpose of the screen is still an interpretation.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x026830; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x026830 */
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

extern Menu D_00138030;
extern Set D_00123398[];
extern Emitter D_001236B0;
extern float D_001236D0[3];
extern Slot D_00138170[32];
extern unsigned char D_0010476C, D_0010476D;
extern int D_00104768;
extern Sound *D_00104774;
extern unsigned int D_001041C4;
extern unsigned char D_0013BA10[];
extern Matrix D_0012DD00;

extern void func_072B28(float step);
extern void func_076FB0(void);
extern int func_01F8D0(int slot, int bank);
extern void func_079A50(void);
extern void func_028778(int handle, float *position, Emitter *emitter);
extern void func_013508(unsigned char *object, int id);
extern void func_0C7760(void);
extern void func_016950(int mode, int argument);
extern int func_01F568(int slot, int bank);
extern int func_026FF8(Menu *menu, int id, int level);
extern void func_01E008(void *record, int id, int variant, int index);
extern void func_026BB0(unsigned int index, int style, int reset);
extern unsigned char func_05A7E8(const Slot *slot);
extern void func_0273F8(void);
extern void func_075BD8(int first, int last);
extern void func_077158(void);
extern void func_017918(void);
extern void func_05D6D8(void *context);
extern float func_05E3B0(float angle);
extern void func_05D700(float angle_x, float angle_y, float near_z, float far_z);
extern void func_05E2E0(void);
extern void func_05D920(void *unused, const void *view, const void *projection, void *visibility);
extern void func_05D720(void *planes);
extern void func_024BF8(float *first, float *second);
extern void func_0772F0(void *context, float *first, float *second, int mode);
extern void func_075CF8(int first, int last, int frame, int mode);
extern void func_0778E8(int frame);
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
        SND_PlayPositionalSound(*slot, &menu->m[12], 0.0f, 0, D_001041C4);
}

void func_026830(void)
{
    unsigned int frame;
    unsigned int i;
    int level;
    float scale, value;
    float first[16], second[16];
    const float angle = 0.5497787594795227f;

    func_072B28(0.033333335f);
    func_076FB0();
    level = func_01F8D0(D_00138030.sound_id, -1);
    func_079A50();
    D_00138030.frame++;
    if (!D_0010476C && (float)D_00138030.frame >= 40.0f - D_001236B0.a) {
        func_028778(D_00104768, D_001236D0, &D_001236B0);
        D_0010476C = 1;
    }
    frame = D_00138030.frame;

    if (frame > 80) {
        Slot *slot;

        func_013508(D_0013BA10, D_00138030.sound_id);
        D_00138030.frame = 0;
        SND_StopPositionalSound(D_00138030.sound, 1);
        slot = D_00138170;
        do {
            ((void (*)(void *slot))func_0C7760)(slot);
            ++slot;
        } while (slot < D_00138170 + 32);
        func_016950(4, 0);
        return;
    }

    if (frame == 40) {
        D_0010476D = func_01F568(D_00138030.sound_id, -1);
        func_026FF8(&D_00138030, D_00138030.sound_id, level);
        func_01E008(D_00138030.preview, D_00138030.sound_id, -1, -1);
        value = D_00123398[D_00138030.selected].variants[D_0010476D].scale;
        scale = 1.0f;
        if (value != 0.0f)
            scale = value;
        D_00138030.scale = scale;
        PlayPreview(&D_00104774, &D_00138030);
        for (i = 0; i < 16; ++i)
            func_026BB0(i, level, 1);
    } else {
        Slot *slot = D_00138170;
        int slot_level = level - (frame < 40);
        for (i = 0; i < 16; ++i, ++slot) {
            if (func_05A7E8(slot))
                func_026BB0(i, slot_level, 1);
        }
    }

    func_0273F8();
    func_075BD8(30, 31);
    func_077158();
    SND_LevelUpdate((const Matrix *)&D_00138030, (const Matrix *)&D_00138030);
    func_017918();
    func_05D6D8(&D_0012DD00);
    func_05D700(func_05E3B0(angle), angle, 1.0f, 10000.0f);
    func_05E2E0();
    func_05D920(0, 0, 0, 0);
    func_05D720(0);
    func_024BF8(first, second);
    func_0772F0(&D_0012DD00, first, second, 0);
    Gum_DirtyAllMatricies();
    func_075CF8(30, 31, 0, 0);
    func_0778E8(0);
}
