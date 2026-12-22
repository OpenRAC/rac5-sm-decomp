/* RAC5 role
 * Symbol: func_02BFD0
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
 * Evidence: func_024F58 reads a level value from the item record and the
 *   effects use one level less before frame 40. func_015BD8 formats and
 *   submits a text line for the item, and func_01A4A8 stores the requested
 *   state. Accepted neighbouring sources call this menu a sound test, so the
 *   purpose of the screen is still an interpretation.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x02BFD0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x02BFD0 */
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

extern Menu D_0024C1B0;
extern Set D_00226CD0[];
extern Emitter D_00226FE8;
extern float D_00227008[3];
extern Slot D_0024C2F0[32];
extern unsigned char D_0020D6DC, D_0020D6DD;
extern int D_0020D6D8;
extern Sound *D_0020D6E4;
extern unsigned int D_0020D138;
extern unsigned char D_0024F950[];
extern Matrix D_00231740;

extern void func_097190(float step);
extern void func_09BD98(void);
extern int func_024F58(int slot, int bank);
extern void func_0A50A8(void);
extern void func_02DF18(int handle, float *position, Emitter *emitter);
extern void func_015BD8(unsigned char *object, int id);
extern void func_114E68(void *slot);
extern void func_01A4A8(int mode, int argument);
extern int func_024B20(int slot, int bank);
extern int func_02C798(Menu *menu, int id, int level);
extern void func_0234B8(void *record, int id, int variant, int index);
extern void func_02C350(unsigned int index, int style, int reset);
extern unsigned char func_07D4C0(const Slot *slot);
extern void func_02CB98(void);
extern void func_09A9D0(int first, int last);
extern void func_09BF40(void);
extern void func_01B170(void);
extern void func_07E7B0(void *context);
extern float func_07F530(float angle);
extern void func_07E7D8(float angle_x, float angle_y, float near_z, float far_z);
extern void func_07F460(void);
extern void func_07EAA0(void *unused, const void *view, const void *projection, void *visibility);
extern void func_07E7F8(void *planes);
extern void func_02A150(float *first, float *second);
extern void func_09C0D8(void *context, float *first, float *second, int mode);
extern void func_09AAF0(int first, int last, int frame, int mode);
extern void func_09C730(int frame);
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
        SND_PlayPositionalSound(*slot, &menu->m[12], 0.0f, 0, D_0020D138);
}

void func_02BFD0(void)
{
    unsigned int frame;
    unsigned int i;
    int level;
    float scale, value;
    float first[16], second[16];
    const float angle = 0.5497787594795227f;

    func_097190(0.033333335f);
    func_09BD98();
    level = func_024F58(D_0024C1B0.sound_id, -1);
    func_0A50A8();
    D_0024C1B0.frame++;
    if (!D_0020D6DC && (float)D_0024C1B0.frame >= 40.0f - D_00226FE8.a) {
        func_02DF18(D_0020D6D8, D_00227008, &D_00226FE8);
        D_0020D6DC = 1;
    }
    frame = D_0024C1B0.frame;

    if (frame > 80) {
        Slot *slot;

        func_015BD8(D_0024F950, D_0024C1B0.sound_id);
        D_0024C1B0.frame = 0;
        SND_StopPositionalSound(D_0024C1B0.sound, 1);
        slot = D_0024C2F0;
        do {
            func_114E68(slot);
            ++slot;
        } while (slot < D_0024C2F0 + 32);
        func_01A4A8(4, 0);
        return;
    }

    if (frame == 40) {
        D_0020D6DD = func_024B20(D_0024C1B0.sound_id, -1);
        func_02C798(&D_0024C1B0, D_0024C1B0.sound_id, level);
        func_0234B8(D_0024C1B0.preview, D_0024C1B0.sound_id, -1, -1);
        value = D_00226CD0[D_0024C1B0.selected].variants[D_0020D6DD].scale;
        scale = 1.0f;
        if (value != 0.0f)
            scale = value;
        D_0024C1B0.scale = scale;
        PlayPreview(&D_0020D6E4, &D_0024C1B0);
        for (i = 0; i < 16; ++i)
            func_02C350(i, level, 1);
    } else {
        Slot *slot = D_0024C2F0;
        int slot_level = level - (frame < 40);
        for (i = 0; i < 16; ++i, ++slot) {
            if (func_07D4C0(slot))
                func_02C350(i, slot_level, 1);
        }
    }

    func_02CB98();
    func_09A9D0(30, 31);
    func_09BF40();
    SND_LevelUpdate((const Matrix *)&D_0024C1B0, (const Matrix *)&D_0024C1B0);
    func_01B170();
    func_07E7B0(&D_00231740);
    func_07E7D8(func_07F530(angle), angle, 1.0f, 10000.0f);
    func_07F460();
    func_07EAA0(0, 0, 0, 0);
    func_07E7F8(0);
    func_02A150(first, second);
    func_09C0D8(&D_00231740, first, second, 0);
    Gum_DirtyAllMatricies();
    func_09AAF0(30, 31, 0, 0);
    func_09C730(0);
}
