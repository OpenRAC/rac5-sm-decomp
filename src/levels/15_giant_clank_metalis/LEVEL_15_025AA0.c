/* RAC5 role
 * Symbol: func_025AA0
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
 * Evidence: func_01F5E8 reads a level value from the item record and the
 *   effects use one level less before frame 40. func_0138C8 formats and
 *   submits a text line for the item, and func_016A10 stores the requested
 *   state. Accepted neighbouring sources call this menu a sound test, so the
 *   purpose of the screen is still an interpretation.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x025AA0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_15.REL:0x025AA0 */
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

extern Menu D_00179B30;
extern Set D_00161AD0[];
extern Emitter D_00161DE8;
extern float D_00161E08[3];
extern Slot D_00179C70[32];
extern unsigned char D_001491DC, D_001491DD;
extern int D_001491D8;
extern Sound *D_001491E4;
extern unsigned int D_00148C38;
extern unsigned char D_0017D2C0[];
extern Matrix D_0016C540;

extern void func_077F58(float step);
extern void func_07CC28(void);
extern int func_01F5E8(int slot, int bank);
extern void func_0807D0(void);
extern void func_0279E8(int handle, float *position, Emitter *emitter);
extern void func_0138C8(unsigned char *object, int id);
extern void func_0D2078(void *slot);
extern void func_016A10(int mode, int argument);
extern int func_01F208(int slot, int bank);
extern int func_026268(Menu *menu, int id, int level);
extern void func_01DCC0(void *record, int id, int variant, int index);
extern void func_025E20(unsigned int index, int style, int reset);
extern unsigned char func_05F600(const Slot *slot);
extern void func_026668(void);
extern void func_07B860(int first, int last);
extern void func_07CDD0(void);
extern void func_0176D8(void);
extern void func_060180(void *context);
extern float func_060E90(float angle);
extern void func_0601A8(float angle_x, float angle_y, float near_z, float far_z);
extern void func_060DC0(void);
extern void func_060400(void *unused, const void *view, const void *projection, void *visibility);
extern void func_0601C8(void *planes);
extern void func_023E80(float *first, float *second);
extern void func_07CF68(void *context, float *first, float *second, int mode);
extern void func_07B980(int first, int last, int frame, int mode);
extern void func_07D560(int frame);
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
        SND_PlayPositionalSound(*slot, &menu->m[12], 0.0f, 0, D_00148C38);
}

void func_025AA0(void)
{
    unsigned int frame;
    unsigned int i;
    int level;
    float scale, value;
    float first[16], second[16];
    const float angle = 0.5497787594795227f;

    func_077F58(0.033333335f);
    func_07CC28();
    level = func_01F5E8(D_00179B30.sound_id, -1);
    func_0807D0();
    D_00179B30.frame++;
    if (!D_001491DC && (float)D_00179B30.frame >= 40.0f - D_00161DE8.a) {
        func_0279E8(D_001491D8, D_00161E08, &D_00161DE8);
        D_001491DC = 1;
    }
    frame = D_00179B30.frame;

    if (frame > 80) {
        Slot *slot;

        func_0138C8(D_0017D2C0, D_00179B30.sound_id);
        D_00179B30.frame = 0;
        SND_StopPositionalSound(D_00179B30.sound, 1);
        slot = D_00179C70;
        do {
            func_0D2078(slot);
            ++slot;
        } while (slot < D_00179C70 + 32);
        func_016A10(4, 0);
        return;
    }

    if (frame == 40) {
        D_001491DD = func_01F208(D_00179B30.sound_id, -1);
        func_026268(&D_00179B30, D_00179B30.sound_id, level);
        func_01DCC0(D_00179B30.preview, D_00179B30.sound_id, -1, -1);
        value = D_00161AD0[D_00179B30.selected].variants[D_001491DD].scale;
        scale = 1.0f;
        if (value != 0.0f)
            scale = value;
        D_00179B30.scale = scale;
        PlayPreview(&D_001491E4, &D_00179B30);
        for (i = 0; i < 16; ++i)
            func_025E20(i, level, 1);
    } else {
        Slot *slot = D_00179C70;
        int slot_level = level - (frame < 40);
        for (i = 0; i < 16; ++i, ++slot) {
            if (func_05F600(slot))
                func_025E20(i, slot_level, 1);
        }
    }

    func_026668();
    func_07B860(30, 31);
    func_07CDD0();
    SND_LevelUpdate((const Matrix *)&D_00179B30, (const Matrix *)&D_00179B30);
    func_0176D8();
    func_060180(&D_0016C540);
    func_0601A8(func_060E90(angle), angle, 1.0f, 10000.0f);
    func_060DC0();
    func_060400(0, 0, 0, 0);
    func_0601C8(0);
    func_023E80(first, second);
    func_07CF68(&D_0016C540, first, second, 0);
    Gum_DirtyAllMatricies();
    func_07B980(30, 31, 0, 0);
    func_07D560(0);
}
