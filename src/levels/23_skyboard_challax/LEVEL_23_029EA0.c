/* RAC5 role
 * Symbol: func_029EA0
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
 * Evidence: func_023320 reads a level value from the item record and the
 *   effects use one level less before frame 40. func_014DF0 formats and
 *   submits a text line for the item, and func_019338 stores the requested
 *   state. Accepted neighbouring sources call this menu a sound test, so the
 *   purpose of the screen is still an interpretation.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x029EA0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x029EA0 */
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

extern Menu D_001FEE30;
extern Set D_001E04D0[];
extern Emitter D_001E07E8;
extern float D_001E0808[3];
extern Slot D_001FEF70[32];
extern unsigned char D_001C795C, D_001C795D;
extern int D_001C7958;
extern Sound *D_001C7964;
extern unsigned int D_001C73B8;
extern unsigned char D_002025C0[];
extern Matrix D_001EAF40;

extern void func_089AB8(float step);
extern void func_08E618(void);
extern int func_023320(int slot, int bank);
extern void func_096BD8(void);
extern void func_02BDE8(int handle, float *position, Emitter *emitter);
extern void func_014DF0(unsigned char *object, int id);
extern void func_0FBC18(void *slot);
extern void func_019338(int mode, int argument);
extern int func_022F40(int slot, int bank);
extern int func_02A668(Menu *menu, int id, int level);
extern void func_0219E0(void *record, int id, int variant, int index);
extern void func_02A220(unsigned int index, int style, int reset);
extern unsigned char func_071A90(const Slot *slot);
extern void func_02AA68(void);
extern void func_08D250(int first, int last);
extern void func_08E7C0(void);
extern void func_01A000(void);
extern void func_072610(void *context);
extern float func_0734D8(float angle);
extern void func_072638(float angle_x, float angle_y, float near_z, float far_z);
extern void func_073408(void);
extern void func_072A48(void *unused, const void *view, const void *projection, void *visibility);
extern void func_072658(void *planes);
extern void func_028218(float *first, float *second);
extern void func_08E958(void *context, float *first, float *second, int mode);
extern void func_08D370(int first, int last, int frame, int mode);
extern void func_08EFB0(int frame);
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
        SND_PlayPositionalSound(*slot, &menu->m[12], 0.0f, 0, D_001C73B8);
}

void func_029EA0(void)
{
    unsigned int frame;
    unsigned int i;
    int level;
    float scale, value;
    float first[16], second[16];
    const float angle = 0.5497787594795227f;

    func_089AB8(0.033333335f);
    func_08E618();
    level = func_023320(D_001FEE30.sound_id, -1);
    func_096BD8();
    D_001FEE30.frame++;
    if (!D_001C795C && (float)D_001FEE30.frame >= 40.0f - D_001E07E8.a) {
        func_02BDE8(D_001C7958, D_001E0808, &D_001E07E8);
        D_001C795C = 1;
    }
    frame = D_001FEE30.frame;

    if (frame > 80) {
        Slot *slot;

        func_014DF0(D_002025C0, D_001FEE30.sound_id);
        D_001FEE30.frame = 0;
        SND_StopPositionalSound(D_001FEE30.sound, 1);
        slot = D_001FEF70;
        do {
            func_0FBC18(slot);
            ++slot;
        } while (slot < D_001FEF70 + 32);
        func_019338(4, 0);
        return;
    }

    if (frame == 40) {
        D_001C795D = func_022F40(D_001FEE30.sound_id, -1);
        func_02A668(&D_001FEE30, D_001FEE30.sound_id, level);
        func_0219E0(D_001FEE30.preview, D_001FEE30.sound_id, -1, -1);
        value = D_001E04D0[D_001FEE30.selected].variants[D_001C795D].scale;
        scale = 1.0f;
        if (value != 0.0f)
            scale = value;
        D_001FEE30.scale = scale;
        PlayPreview(&D_001C7964, &D_001FEE30);
        for (i = 0; i < 16; ++i)
            func_02A220(i, level, 1);
    } else {
        Slot *slot = D_001FEF70;
        int slot_level = level - (frame < 40);
        for (i = 0; i < 16; ++i, ++slot) {
            if (func_071A90(slot))
                func_02A220(i, slot_level, 1);
        }
    }

    func_02AA68();
    func_08D250(30, 31);
    func_08E7C0();
    SND_LevelUpdate((const Matrix *)&D_001FEE30, (const Matrix *)&D_001FEE30);
    func_01A000();
    func_072610(&D_001EAF40);
    func_072638(func_0734D8(angle), angle, 1.0f, 10000.0f);
    func_073408();
    func_072A48(0, 0, 0, 0);
    func_072658(0);
    func_028218(first, second);
    func_08E958(&D_001EAF40, first, second, 0);
    Gum_DirtyAllMatricies();
    func_08D370(30, 31, 0, 0);
    func_08EFB0(0);
}
