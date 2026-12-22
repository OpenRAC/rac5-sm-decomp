/* RAC5 role
 * Symbol: func_02AFE8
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
 * Evidence: func_024270 reads a level value from the item record and the
 *   effects use one level less before frame 40. func_016020 formats and
 *   submits a text line for the item, and func_019DC0 stores the requested
 *   state. Accepted neighbouring sources call this menu a sound test, so the
 *   purpose of the screen is still an interpretation.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x02AFE8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x02AFE8 */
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

extern Menu D_0021D6B0;
extern Set D_001FC250[];
extern Emitter D_001FC568;
extern float D_001FC588[3];
extern Slot D_0021D7F0[32];
extern unsigned char D_001E38DC, D_001E38DD;
extern int D_001E38D8;
extern Sound *D_001E38E4;
extern unsigned int D_001E3338;
extern unsigned char D_00220E40[];
extern Matrix D_00206CC0;

extern void func_091790(float step);
extern void func_0962F0(void);
extern int func_024270(int slot, int bank);
extern void func_09E448(void);
extern void func_02CF30(int handle, float *position, Emitter *emitter);
extern void func_016020(unsigned char *object, int id);
extern void func_106410(void *slot);
extern void func_019DC0(int mode, int argument);
extern int func_023E38(int slot, int bank);
extern int func_02B7B0(Menu *menu, int id, int level);
extern void func_0227D0(void *record, int id, int variant, int index);
extern void func_02B368(unsigned int index, int style, int reset);
extern unsigned char func_077EB0(const Slot *slot);
extern void func_02BBB0(void);
extern void func_094F28(int first, int last);
extern void func_096498(void);
extern void func_01AA88(void);
extern void func_078A30(void *context);
extern float func_079740(float angle);
extern void func_078A58(float angle_x, float angle_y, float near_z, float far_z);
extern void func_079670(void);
extern void func_078CB0(void *unused, const void *view, const void *projection, void *visibility);
extern void func_078A78(void *planes);
extern void func_029320(float *first, float *second);
extern void func_096630(void *context, float *first, float *second, int mode);
extern void func_095048(int first, int last, int frame, int mode);
extern void func_096C88(int frame);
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
        SND_PlayPositionalSound(*slot, &menu->m[12], 0.0f, 0, D_001E3338);
}

void func_02AFE8(void)
{
    unsigned int frame;
    unsigned int i;
    int level;
    float scale, value;
    float first[16], second[16];
    const float angle = 0.5497787594795227f;

    func_091790(0.033333335f);
    func_0962F0();
    level = func_024270(D_0021D6B0.sound_id, -1);
    func_09E448();
    D_0021D6B0.frame++;
    if (!D_001E38DC && (float)D_0021D6B0.frame >= 40.0f - D_001FC568.a) {
        func_02CF30(D_001E38D8, D_001FC588, &D_001FC568);
        D_001E38DC = 1;
    }
    frame = D_0021D6B0.frame;

    if (frame > 80) {
        Slot *slot;

        func_016020(D_00220E40, D_0021D6B0.sound_id);
        D_0021D6B0.frame = 0;
        SND_StopPositionalSound(D_0021D6B0.sound, 1);
        slot = D_0021D7F0;
        do {
            func_106410(slot);
            ++slot;
        } while (slot < D_0021D7F0 + 32);
        func_019DC0(4, 0);
        return;
    }

    if (frame == 40) {
        D_001E38DD = func_023E38(D_0021D6B0.sound_id, -1);
        func_02B7B0(&D_0021D6B0, D_0021D6B0.sound_id, level);
        func_0227D0(D_0021D6B0.preview, D_0021D6B0.sound_id, -1, -1);
        value = D_001FC250[D_0021D6B0.selected].variants[D_001E38DD].scale;
        scale = 1.0f;
        if (value != 0.0f)
            scale = value;
        D_0021D6B0.scale = scale;
        PlayPreview(&D_001E38E4, &D_0021D6B0);
        for (i = 0; i < 16; ++i)
            func_02B368(i, level, 1);
    } else {
        Slot *slot = D_0021D7F0;
        int slot_level = level - (frame < 40);
        for (i = 0; i < 16; ++i, ++slot) {
            if (func_077EB0(slot))
                func_02B368(i, slot_level, 1);
        }
    }

    func_02BBB0();
    func_094F28(30, 31);
    func_096498();
    SND_LevelUpdate((const Matrix *)&D_0021D6B0, (const Matrix *)&D_0021D6B0);
    func_01AA88();
    func_078A30(&D_00206CC0);
    func_078A58(func_079740(angle), angle, 1.0f, 10000.0f);
    func_079670();
    func_078CB0(0, 0, 0, 0);
    func_078A78(0);
    func_029320(first, second);
    func_096630(&D_00206CC0, first, second, 0);
    Gum_DirtyAllMatricies();
    func_095048(30, 31, 0, 0);
    func_096C88(0);
}
