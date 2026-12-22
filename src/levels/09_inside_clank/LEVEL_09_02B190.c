/* RAC5 role
 * Symbol: func_02B190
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
 * Evidence: func_0245D0 reads a level value from the item record and the
 *   effects use one level less before frame 40. func_015EA0 formats and
 *   submits a text line for the item, and func_019C18 stores the requested
 *   state. Accepted neighbouring sources call this menu a sound test, so the
 *   purpose of the screen is still an interpretation.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x02B190; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x02B190 */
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

extern Menu D_00219130;
extern Set D_001F6F50[];
extern Emitter D_001F7268;
extern float D_001F7288[3];
extern Slot D_00219270[32];
extern unsigned char D_001DE35C, D_001DE35D;
extern int D_001DE358;
extern Sound *D_001DE364;
extern unsigned int D_001DDDB8;
extern unsigned char D_0021C8C0[];
extern Matrix D_002019C0;

extern void func_0907F0(float step);
extern void func_095540(void);
extern int func_0245D0(int slot, int bank);
extern void func_09D148(void);
extern void func_02D0D8(int handle, float *position, Emitter *emitter);
extern void func_015EA0(unsigned char *object, int id);
extern void func_104C10(void *slot);
extern void func_019C18(int mode, int argument);
extern int func_024198(int slot, int bank);
extern int func_02B958(Menu *menu, int id, int level);
extern void func_0229C8(void *record, int id, int variant, int index);
extern void func_02B510(unsigned int index, int style, int reset);
extern unsigned char func_0772C0(const Slot *slot);
extern void func_02BD58(void);
extern void func_094178(int first, int last);
extern void func_0956E8(void);
extern void func_01A8E0(void);
extern void func_077E40(void *context);
extern float func_078B50(float angle);
extern void func_077E68(float angle_x, float angle_y, float near_z, float far_z);
extern void func_078A80(void);
extern void func_0780C0(void *unused, const void *view, const void *projection, void *visibility);
extern void func_077E88(void *planes);
extern void func_029510(float *first, float *second);
extern void func_095880(void *context, float *first, float *second, int mode);
extern void func_094298(int first, int last, int frame, int mode);
extern void func_095ED8(int frame);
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
        SND_PlayPositionalSound(*slot, &menu->m[12], 0.0f, 0, D_001DDDB8);
}

void func_02B190(void)
{
    unsigned int frame;
    unsigned int i;
    int level;
    float scale, value;
    float first[16], second[16];
    const float angle = 0.5497787594795227f;

    func_0907F0(0.033333335f);
    func_095540();
    level = func_0245D0(D_00219130.sound_id, -1);
    func_09D148();
    D_00219130.frame++;
    if (!D_001DE35C && (float)D_00219130.frame >= 40.0f - D_001F7268.a) {
        func_02D0D8(D_001DE358, D_001F7288, &D_001F7268);
        D_001DE35C = 1;
    }
    frame = D_00219130.frame;

    if (frame > 80) {
        Slot *slot;

        func_015EA0(D_0021C8C0, D_00219130.sound_id);
        D_00219130.frame = 0;
        SND_StopPositionalSound(D_00219130.sound, 1);
        slot = D_00219270;
        do {
            func_104C10(slot);
            ++slot;
        } while (slot < D_00219270 + 32);
        func_019C18(4, 0);
        return;
    }

    if (frame == 40) {
        D_001DE35D = func_024198(D_00219130.sound_id, -1);
        func_02B958(&D_00219130, D_00219130.sound_id, level);
        func_0229C8(D_00219130.preview, D_00219130.sound_id, -1, -1);
        value = D_001F6F50[D_00219130.selected].variants[D_001DE35D].scale;
        scale = 1.0f;
        if (value != 0.0f)
            scale = value;
        D_00219130.scale = scale;
        PlayPreview(&D_001DE364, &D_00219130);
        for (i = 0; i < 16; ++i)
            func_02B510(i, level, 1);
    } else {
        Slot *slot = D_00219270;
        int slot_level = level - (frame < 40);
        for (i = 0; i < 16; ++i, ++slot) {
            if (func_0772C0(slot))
                func_02B510(i, slot_level, 1);
        }
    }

    func_02BD58();
    func_094178(30, 31);
    func_0956E8();
    SND_LevelUpdate((const Matrix *)&D_00219130, (const Matrix *)&D_00219130);
    func_01A8E0();
    func_077E40(&D_002019C0);
    func_077E68(func_078B50(angle), angle, 1.0f, 10000.0f);
    func_078A80();
    func_0780C0(0, 0, 0, 0);
    func_077E88(0);
    func_029510(first, second);
    func_095880(&D_002019C0, first, second, 0);
    Gum_DirtyAllMatricies();
    func_094298(30, 31, 0, 0);
    func_095ED8(0);
}
