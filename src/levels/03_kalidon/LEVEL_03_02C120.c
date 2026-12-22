/* RAC5 role
 * Symbol: func_02C120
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
 * Evidence: func_0251A8 reads a level value from the item record and the
 *   effects use one level less before frame 40. func_015CC8 formats and
 *   submits a text line for the item, and func_01A590 stores the requested
 *   state. Accepted neighbouring sources call this menu a sound test, so the
 *   purpose of the screen is still an interpretation.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x02C120; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x02C120 */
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

extern Menu D_0024C830;
extern Set D_00226250[];
extern Emitter D_00226568;
extern float D_00226588[3];
extern Slot D_0024C970[32];
extern unsigned char D_0020CBDC, D_0020CBDD;
extern int D_0020CBD8;
extern Sound *D_0020CBE4;
extern unsigned int D_0020C638;
extern unsigned char D_0024FFC0[];
extern Matrix D_00230CC0;

extern void func_093CC8(float step);
extern void func_098A18(void);
extern int func_0251A8(int slot, int bank);
extern void func_09FC18(void);
extern void func_02E068(int handle, float *position, Emitter *emitter);
extern void func_015CC8(unsigned char *object, int id);
extern void func_1075C8(void *slot);
extern void func_01A590(int mode, int argument);
extern int func_024D70(int slot, int bank);
extern int func_02C8E8(Menu *menu, int id, int level);
extern void func_0235A0(void *record, int id, int variant, int index);
extern void func_02C4A0(unsigned int index, int style, int reset);
extern unsigned char func_07A5B0(const Slot *slot);
extern void func_02CCE8(void);
extern void func_097650(int first, int last);
extern void func_098BC0(void);
extern void func_01B258(void);
extern void func_07B130(void *context);
extern float func_07BEB0(float angle);
extern void func_07B158(float angle_x, float angle_y, float near_z, float far_z);
extern void func_07BDE0(void);
extern void func_07B420(void *unused, const void *view, const void *projection, void *visibility);
extern void func_07B178(void *planes);
extern void func_02A4A0(float *first, float *second);
extern void func_098D58(void *context, float *first, float *second, int mode);
extern void func_097770(int first, int last, int frame, int mode);
extern void func_0993B0(int frame);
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
        SND_PlayPositionalSound(*slot, &menu->m[12], 0.0f, 0, D_0020C638);
}

void func_02C120(void)
{
    unsigned int frame;
    unsigned int i;
    int level;
    float scale, value;
    float first[16], second[16];
    const float angle = 0.5497787594795227f;

    func_093CC8(0.033333335f);
    func_098A18();
    level = func_0251A8(D_0024C830.sound_id, -1);
    func_09FC18();
    D_0024C830.frame++;
    if (!D_0020CBDC && (float)D_0024C830.frame >= 40.0f - D_00226568.a) {
        func_02E068(D_0020CBD8, D_00226588, &D_00226568);
        D_0020CBDC = 1;
    }
    frame = D_0024C830.frame;

    if (frame > 80) {
        Slot *slot;

        func_015CC8(D_0024FFC0, D_0024C830.sound_id);
        D_0024C830.frame = 0;
        SND_StopPositionalSound(D_0024C830.sound, 1);
        slot = D_0024C970;
        do {
            func_1075C8(slot);
            ++slot;
        } while (slot < D_0024C970 + 32);
        func_01A590(4, 0);
        return;
    }

    if (frame == 40) {
        D_0020CBDD = func_024D70(D_0024C830.sound_id, -1);
        func_02C8E8(&D_0024C830, D_0024C830.sound_id, level);
        func_0235A0(D_0024C830.preview, D_0024C830.sound_id, -1, -1);
        value = D_00226250[D_0024C830.selected].variants[D_0020CBDD].scale;
        scale = 1.0f;
        if (value != 0.0f)
            scale = value;
        D_0024C830.scale = scale;
        PlayPreview(&D_0020CBE4, &D_0024C830);
        for (i = 0; i < 16; ++i)
            func_02C4A0(i, level, 1);
    } else {
        Slot *slot = D_0024C970;
        int slot_level = level - (frame < 40);
        for (i = 0; i < 16; ++i, ++slot) {
            if (func_07A5B0(slot))
                func_02C4A0(i, slot_level, 1);
        }
    }

    func_02CCE8();
    func_097650(30, 31);
    func_098BC0();
    SND_LevelUpdate((const Matrix *)&D_0024C830, (const Matrix *)&D_0024C830);
    func_01B258();
    func_07B130(&D_00230CC0);
    func_07B158(func_07BEB0(angle), angle, 1.0f, 10000.0f);
    func_07BDE0();
    func_07B420(0, 0, 0, 0);
    func_07B178(0);
    func_02A4A0(first, second);
    func_098D58(&D_00230CC0, first, second, 0);
    Gum_DirtyAllMatricies();
    func_097770(30, 31, 0, 0);
    func_0993B0(0);
}
