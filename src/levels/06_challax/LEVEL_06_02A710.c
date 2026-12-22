/* RAC5 role
 * Symbol: func_02A710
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
 * Evidence: func_0239E0 reads a level value from the item record and the
 *   effects use one level less before frame 40. func_015328 formats and
 *   submits a text line for the item, and func_019028 stores the requested
 *   state. Accepted neighbouring sources call this menu a sound test, so the
 *   purpose of the screen is still an interpretation.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x02A710; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x02A710 */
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

extern Menu D_0021E730;
extern Set D_001FC1D0[];
extern Emitter D_001FC4E8;
extern float D_001FC508[3];
extern Slot D_0021E870[32];
extern unsigned char D_001E345C, D_001E345D;
extern int D_001E3458;
extern Sound *D_001E3464;
extern unsigned int D_001E2EB8;
extern unsigned char D_00221EC0[];
extern Matrix D_00206C40;

extern void func_08CCE8(float step);
extern void func_0919A0(void);
extern int func_0239E0(int slot, int bank);
extern void func_09A668(void);
extern void func_02C658(int handle, float *position, Emitter *emitter);
extern void func_015328(unsigned char *object, int id);
extern void func_101DF0(void *slot);
extern void func_019028(int mode, int argument);
extern int func_0235A8(int slot, int bank);
extern int func_02AED8(Menu *menu, int id, int level);
extern void func_021DD8(void *record, int id, int variant, int index);
extern void func_02AA90(unsigned int index, int style, int reset);
extern unsigned char func_073C40(const Slot *slot);
extern void func_02B2D8(void);
extern void func_0905D8(int first, int last);
extern void func_091B48(void);
extern void func_019CF0(void);
extern void func_074F30(void *context);
extern float func_075CB0(float angle);
extern void func_074F58(float angle_x, float angle_y, float near_z, float far_z);
extern void func_075BE0(void);
extern void func_075220(void *unused, const void *view, const void *projection, void *visibility);
extern void func_074F78(void *planes);
extern void func_028A90(float *first, float *second);
extern void func_091CE0(void *context, float *first, float *second, int mode);
extern void func_0906F8(int first, int last, int frame, int mode);
extern void func_092338(int frame);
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
        SND_PlayPositionalSound(*slot, &menu->m[12], 0.0f, 0, D_001E2EB8);
}

void func_02A710(void)
{
    unsigned int frame;
    unsigned int i;
    int level;
    float scale, value;
    float first[16], second[16];
    const float angle = 0.5497787594795227f;

    func_08CCE8(0.033333335f);
    func_0919A0();
    level = func_0239E0(D_0021E730.sound_id, -1);
    func_09A668();
    D_0021E730.frame++;
    if (!D_001E345C && (float)D_0021E730.frame >= 40.0f - D_001FC4E8.a) {
        func_02C658(D_001E3458, D_001FC508, &D_001FC4E8);
        D_001E345C = 1;
    }
    frame = D_0021E730.frame;

    if (frame > 80) {
        Slot *slot;

        func_015328(D_00221EC0, D_0021E730.sound_id);
        D_0021E730.frame = 0;
        SND_StopPositionalSound(D_0021E730.sound, 1);
        slot = D_0021E870;
        do {
            func_101DF0(slot);
            ++slot;
        } while (slot < D_0021E870 + 32);
        func_019028(4, 0);
        return;
    }

    if (frame == 40) {
        D_001E345D = func_0235A8(D_0021E730.sound_id, -1);
        func_02AED8(&D_0021E730, D_0021E730.sound_id, level);
        func_021DD8(D_0021E730.preview, D_0021E730.sound_id, -1, -1);
        value = D_001FC1D0[D_0021E730.selected].variants[D_001E345D].scale;
        scale = 1.0f;
        if (value != 0.0f)
            scale = value;
        D_0021E730.scale = scale;
        PlayPreview(&D_001E3464, &D_0021E730);
        for (i = 0; i < 16; ++i)
            func_02AA90(i, level, 1);
    } else {
        Slot *slot = D_0021E870;
        int slot_level = level - (frame < 40);
        for (i = 0; i < 16; ++i, ++slot) {
            if (func_073C40(slot))
                func_02AA90(i, slot_level, 1);
        }
    }

    func_02B2D8();
    func_0905D8(30, 31);
    func_091B48();
    SND_LevelUpdate((const Matrix *)&D_0021E730, (const Matrix *)&D_0021E730);
    func_019CF0();
    func_074F30(&D_00206C40);
    func_074F58(func_075CB0(angle), angle, 1.0f, 10000.0f);
    func_075BE0();
    func_075220(0, 0, 0, 0);
    func_074F78(0);
    func_028A90(first, second);
    func_091CE0(&D_00206C40, first, second, 0);
    Gum_DirtyAllMatricies();
    func_0906F8(30, 31, 0, 0);
    func_092338(0);
}
