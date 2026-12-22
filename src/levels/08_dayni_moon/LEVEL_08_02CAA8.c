/* RAC5 role
 * Symbol: func_02CAA8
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
 * Evidence: func_025B58 reads a level value from the item record and the
 *   effects use one level less before frame 40. func_016740 formats and
 *   submits a text line for the item, and func_01B1A0 stores the requested
 *   state. Accepted neighbouring sources call this menu a sound test, so the
 *   purpose of the screen is still an interpretation.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x02CAA8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x02CAA8 */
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

extern Menu D_00280C30;
extern Set D_00256FD0[];
extern Emitter D_002572E8;
extern float D_00257308[3];
extern Slot D_00280D70[32];
extern unsigned char D_0023D0DC, D_0023D0DD;
extern int D_0023D0D8;
extern Sound *D_0023D0E4;
extern unsigned int D_0023CB38;
extern unsigned char D_002843D0[];
extern Matrix D_00261A40;

extern void func_09BFB8(float step);
extern void func_0A0D30(void);
extern int func_025B58(int slot, int bank);
extern void func_0AA790(void);
extern void func_02E9F0(int handle, float *position, Emitter *emitter);
extern void func_016740(unsigned char *object, int id);
extern void func_1199B8(void *slot);
extern void func_01B1A0(int mode, int argument);
extern int func_025720(int slot, int bank);
extern int func_02D270(Menu *menu, int id, int level);
extern void func_023F50(void *record, int id, int variant, int index);
extern void func_02CE28(unsigned int index, int style, int reset);
extern unsigned char func_082040(const Slot *slot);
extern void func_02D670(void);
extern void func_09F968(int first, int last);
extern void func_0A0ED8(void);
extern void func_01BE68(void);
extern void func_083330(void *context);
extern float func_084040(float angle);
extern void func_083358(float angle_x, float angle_y, float near_z, float far_z);
extern void func_083F70(void);
extern void func_0835B0(void *unused, const void *view, const void *projection, void *visibility);
extern void func_083378(void *planes);
extern void func_02AC20(float *first, float *second);
extern void func_0A1070(void *context, float *first, float *second, int mode);
extern void func_09FA88(int first, int last, int frame, int mode);
extern void func_0A16C8(int frame);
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
        SND_PlayPositionalSound(*slot, &menu->m[12], 0.0f, 0, D_0023CB38);
}

void func_02CAA8(void)
{
    unsigned int frame;
    unsigned int i;
    int level;
    float scale, value;
    float first[16], second[16];
    const float angle = 0.5497787594795227f;

    func_09BFB8(0.033333335f);
    func_0A0D30();
    level = func_025B58(D_00280C30.sound_id, -1);
    func_0AA790();
    D_00280C30.frame++;
    if (!D_0023D0DC && (float)D_00280C30.frame >= 40.0f - D_002572E8.a) {
        func_02E9F0(D_0023D0D8, D_00257308, &D_002572E8);
        D_0023D0DC = 1;
    }
    frame = D_00280C30.frame;

    if (frame > 80) {
        Slot *slot;

        func_016740(D_002843D0, D_00280C30.sound_id);
        D_00280C30.frame = 0;
        SND_StopPositionalSound(D_00280C30.sound, 1);
        slot = D_00280D70;
        do {
            func_1199B8(slot);
            ++slot;
        } while (slot < D_00280D70 + 32);
        func_01B1A0(4, 0);
        return;
    }

    if (frame == 40) {
        D_0023D0DD = func_025720(D_00280C30.sound_id, -1);
        func_02D270(&D_00280C30, D_00280C30.sound_id, level);
        func_023F50(D_00280C30.preview, D_00280C30.sound_id, -1, -1);
        value = D_00256FD0[D_00280C30.selected].variants[D_0023D0DD].scale;
        scale = 1.0f;
        if (value != 0.0f)
            scale = value;
        D_00280C30.scale = scale;
        PlayPreview(&D_0023D0E4, &D_00280C30);
        for (i = 0; i < 16; ++i)
            func_02CE28(i, level, 1);
    } else {
        Slot *slot = D_00280D70;
        int slot_level = level - (frame < 40);
        for (i = 0; i < 16; ++i, ++slot) {
            if (func_082040(slot))
                func_02CE28(i, slot_level, 1);
        }
    }

    func_02D670();
    func_09F968(30, 31);
    func_0A0ED8();
    SND_LevelUpdate((const Matrix *)&D_00280C30, (const Matrix *)&D_00280C30);
    func_01BE68();
    func_083330(&D_00261A40);
    func_083358(func_084040(angle), angle, 1.0f, 10000.0f);
    func_083F70();
    func_0835B0(0, 0, 0, 0);
    func_083378(0);
    func_02AC20(first, second);
    func_0A1070(&D_00261A40, first, second, 0);
    Gum_DirtyAllMatricies();
    func_09FA88(30, 31, 0, 0);
    func_0A16C8(0);
}
