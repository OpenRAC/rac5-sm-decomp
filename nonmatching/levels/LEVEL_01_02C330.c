/* USA LEVEL_01.REL:0x02C330, 892 retail bytes.
 * Pinned GNU EE emits 904 bytes with 216 differing words starting at 0x10.
 * Confirm the frame counter conversion and the loop-local slot and sound
 * positions before retrying the sound test update.
 */
typedef struct Sound Sound;
typedef struct PositionalSound PositionalSound;

typedef struct {
    float m[16];
} Matrix;

typedef struct {
    unsigned char pad00[0x30];
    float position[3];
    unsigned char pad3C[0x64];
    float scale;
    unsigned char preview[0x58];
    PositionalSound *sound;
    int sound_id;
    int row;
    unsigned int frame;
} Menu;

typedef struct {
    unsigned char pad00[8];
    float scale;
    unsigned char pad0C[8];
} Scale;

typedef struct {
    unsigned char record[0x5C];
} Slot;

typedef struct {
    float a;
    float b;
    float vector[3];
    unsigned int word[3];
} Emitter;

extern Menu D_002319B0;
extern Scale D_0020D350[][2];
extern Emitter D_0020D668;
extern float D_0020D688[3];
extern Slot D_00231AF0[32];
extern unsigned char D_001F455C, D_001F455D;
extern int D_001F4558;
extern Sound *D_001F4564;
extern unsigned int D_001F3FB8;
extern unsigned char D_00235140[];
extern unsigned char D_00217DC0[];

extern void func_094098(float step);
extern void func_098C90(void);
extern int func_0252D8(int id, int owner);
extern void func_09FE90(void);
extern void func_02E278(int handle, float *position, Emitter *emitter);
extern void func_015CE0(unsigned char *object, int id);
extern void func_108D30(void *slot);
extern void func_01A828(int mode, int argument);
extern int func_024EA0(int id, int owner);
extern int func_02CAF8(Menu *menu, int id, int owner);
extern void func_023838(void *record, int id, int variant, int index);
extern void func_02C6B0(unsigned int slot, int owner, int update);
extern int func_07A7B8(Slot *slot);
extern void func_02CEF8(void);
extern void func_0978C8(int first, int last);
extern void func_098E38(void);
extern void func_01B4F0(void);
extern void func_07B338(void *context);
extern float func_07C0B8(float angle);
extern void func_07B360(float angle_x, float angle_y, float near_z, float far_z);
extern void func_07BFE8(void);
extern void func_07B628(int a, int b, int c, int d);
extern void func_07B380(int mode);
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

void func_02C330(void)
{
    Menu *menu = &D_002319B0;
    unsigned int frame;
    unsigned int i;
    int owner;
    float scale, value;
    float first[16], second[16];
    const float angle = 0.5497787594795227f;

    func_094098(0.033333335f);
    func_098C90();
    owner = func_0252D8(menu->sound_id, -1);
    func_09FE90();
    frame = ++menu->frame;
    if (!D_001F455C && 40.0f - D_0020D668.a <= (float)frame) {
        func_02E278(D_001F4558, D_0020D688, &D_0020D668);
        D_001F455C = 1;
    }
    frame = menu->frame;

    if (frame > 80) {
        Slot *slot;

        func_015CE0(D_00235140, menu->sound_id);
        menu->frame = 0;
        SND_StopPositionalSound(menu->sound, 1);
        for (slot = D_00231AF0; slot < D_00231AF0 + 32; ++slot)
            func_108D30(slot);
        func_01A828(4, 0);
        return;
    }

    if (frame == 40) {
        D_001F455D = func_024EA0(menu->sound_id, -1);
        func_02CAF8(menu, menu->sound_id, owner);
        func_023838(menu->preview, menu->sound_id, -1, -1);
        value = D_0020D350[menu->row][D_001F455D].scale;
        scale = 1.0f;
        if (value != 0.0f)
            scale = value;
        menu->scale = scale;
        if (D_001F4564)
            SND_PlayPositionalSound(D_001F4564, menu->position, 0.0f, 0, D_001F3FB8);
        for (i = 0; i < 16; ++i)
            func_02C6B0(i, owner, 1);
    } else {
        Slot *slot = D_00231AF0;
        owner -= frame < 40;
        for (i = 0; i < 16; ++i, ++slot) {
            if (func_07A7B8(slot))
                func_02C6B0(i, owner, 1);
        }
    }

    func_02CEF8();
    func_0978C8(30, 31);
    func_098E38();
    SND_LevelUpdate((const Matrix *)menu, (const Matrix *)menu);
    func_01B4F0();
    func_07B338(D_00217DC0);
    func_07B360(func_07C0B8(angle), angle, 1.0f, 10000.0f);
    func_07BFE8();
    func_07B628(0, 0, 0, 0);
    func_07B380(0);
    func_02A6A8(first, second);
    func_098FD0(D_00217DC0, first, second, 0);
    Gum_DirtyAllMatricies();
    func_0979E8(30, 31, 0, 0);
    func_099628(0);
}
