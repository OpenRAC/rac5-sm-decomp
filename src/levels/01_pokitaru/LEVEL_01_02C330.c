/* RAC5 role
 * Symbol: func_02C330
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
 * Evidence: func_0252D8 reads a level value from the item record and the
 *   effects use one level less before frame 40. func_015CE0 formats and
 *   submits a text line for the item, and func_01A828 stores the requested
 *   state. Accepted neighbouring sources call this menu a sound test, so the
 *   purpose of the screen is still an interpretation.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x02C330; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x02C330 */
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

extern Menu D_002319B0;
extern Set D_0020D350[];
extern Emitter D_0020D668;
extern float D_0020D688[3];
extern Slot D_00231AF0[32];
extern unsigned char D_001F455C, D_001F455D;
extern int D_001F4558;
extern Sound *D_001F4564;
extern unsigned int D_001F3FB8;
extern unsigned char D_00235140[];
extern Matrix D_00217DC0;

extern void func_094098(float step);
extern void func_098C90(void);
extern int func_0252D8(int slot, int bank);
extern void func_09FE90(void);
extern void func_02E278(int handle, float *position, Emitter *emitter);
extern void func_015CE0(unsigned char *object, int id);
extern void func_108D30(void *slot);
extern void func_01A828(int mode, int argument);
extern int func_024EA0(int slot, int bank);
extern int func_02CAF8(Menu *menu, int id, int level);
extern void func_023838(void *record, int id, int variant, int index);
extern void func_02C6B0(unsigned int index, int style, int reset);
extern unsigned char func_07A7B8(const Slot *slot);
extern void func_02CEF8(void);
extern void func_0978C8(int first, int last);
extern void func_098E38(void);
extern void func_01B4F0(void);
extern void func_07B338(void *context);
extern float func_07C0B8(float angle);
extern void func_07B360(float angle_x, float angle_y, float near_z, float far_z);
extern void func_07BFE8(void);
extern void func_07B628(void *unused, const void *view, const void *projection, void *visibility);
extern void func_07B380(void *planes);
extern void func_02A6A8(float *first, float *second);
extern void func_098FD0(void *context, float *first, float *second, int mode);
extern void func_0979E8(int first, int last, int frame, int mode);
extern void func_099628(int frame);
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
        SND_PlayPositionalSound(*slot, &menu->m[12], 0.0f, 0, D_001F3FB8);
}

void func_02C330(void)
{
    unsigned int frame;
    unsigned int i;
    int level;
    float scale, value;
    float first[16], second[16];
    const float angle = 0.5497787594795227f;

    func_094098(0.033333335f);
    func_098C90();
    level = func_0252D8(D_002319B0.sound_id, -1);
    func_09FE90();
    D_002319B0.frame++;
    if (!D_001F455C && (float)D_002319B0.frame >= 40.0f - D_0020D668.a) {
        func_02E278(D_001F4558, D_0020D688, &D_0020D668);
        D_001F455C = 1;
    }
    frame = D_002319B0.frame;

    if (frame > 80) {
        Slot *slot;

        func_015CE0(D_00235140, D_002319B0.sound_id);
        D_002319B0.frame = 0;
        SND_StopPositionalSound(D_002319B0.sound, 1);
        slot = D_00231AF0;
        do {
            func_108D30(slot);
            ++slot;
        } while (slot < D_00231AF0 + 32);
        func_01A828(4, 0);
        return;
    }

    if (frame == 40) {
        D_001F455D = func_024EA0(D_002319B0.sound_id, -1);
        func_02CAF8(&D_002319B0, D_002319B0.sound_id, level);
        func_023838(D_002319B0.preview, D_002319B0.sound_id, -1, -1);
        value = D_0020D350[D_002319B0.selected].variants[D_001F455D].scale;
        scale = 1.0f;
        if (value != 0.0f)
            scale = value;
        D_002319B0.scale = scale;
        PlayPreview(&D_001F4564, &D_002319B0);
        for (i = 0; i < 16; ++i)
            func_02C6B0(i, level, 1);
    } else {
        Slot *slot = D_00231AF0;
        int slot_level = level - (frame < 40);
        for (i = 0; i < 16; ++i, ++slot) {
            if (func_07A7B8(slot))
                func_02C6B0(i, slot_level, 1);
        }
    }

    func_02CEF8();
    func_0978C8(30, 31);
    func_098E38();
    SND_LevelUpdate((const Matrix *)&D_002319B0, (const Matrix *)&D_002319B0);
    func_01B4F0();
    func_07B338(&D_00217DC0);
    func_07B360(func_07C0B8(angle), angle, 1.0f, 10000.0f);
    func_07BFE8();
    func_07B628(0, 0, 0, 0);
    func_07B380(0);
    func_02A6A8(first, second);
    func_098FD0(&D_00217DC0, first, second, 0);
    Gum_DirtyAllMatricies();
    func_0979E8(30, 31, 0, 0);
    func_099628(0);
}
