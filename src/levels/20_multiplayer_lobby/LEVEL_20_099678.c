/* RAC5 role
 * Symbol: func_099678
 * Name: DrawSoundOptions
 * Kind: descriptive
 * Subsystem: HUD and menus / Options
 * Confidence: medium
 * Behavior: Draws one options page: the background sprites, the title, two
 *   horizontal bars whose width is the volume divided by 255 of the slot
 *   width, three button labels at a scale of 0.75 and the text of the current
 *   player.
 * Evidence: func_0881E8 and func_085328 draw a sprite and a colored box,
 *   func_0874F0 returns the bounds of a layout id, func_0E2118 returns a text
 *   by id and func_095360 prints the player text. The two bars read neighbour
 *   words of the record at D_00104194; that they are music and effect volume,
 *   and that the word compared with 4 is a language, is an assumption.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x099678; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x099678 */
typedef struct {
    int left;
    int top;
    int right;
    int bottom;
} Bounds;

typedef struct {
    unsigned char pad_00[0x18];
    int music_volume;
    int effect_volume;
    unsigned char pad_20[0x1C];
    int language;
} Settings;

extern Settings *D_00104194;
extern unsigned char D_0010EA30[];

extern void func_0939E0(void *menu);
extern void func_0881E8(int id, int x, int y, int flags, float scale_x, float scale_y, float angle, unsigned int color, float depth);
extern void func_081A58(unsigned int color);
extern unsigned int func_0874F0(int id, Bounds *bounds, float initial);
extern int func_081408(const Bounds *bounds);
extern int func_081468(const Bounds *bounds);
extern void func_081618(Bounds *bounds, int x, int y);
extern char *func_0E2118(int id);
extern void func_083578(short x, short y, const char *text);
extern void func_083EE0(short x, short y, const char *text, float scale_x, float scale_y);
extern void func_082940(short x, short y, const char *text, float scale_x, float scale_y);
extern void func_083830(short x, short y, const char *text, float scale_x, float scale_y);
extern void func_085328(float scale_x, float scale_y, short left, short top, short right, short bottom, unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3, float depth);
extern unsigned int func_096550(void);
extern void *func_0E5858(int index);
extern void *func_0E8EC8(void *player);
extern void func_095360(int text, int offset);

static inline void DrawSprite(int id)
{
    func_0881E8(id, 0, 0, 0, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
}

void func_099678(void)
{
    Bounds bounds;
    Bounds label;

    func_0939E0(D_0010EA30);
    DrawSprite(0x3B6);
    func_081A58(0xFFFFFFFF);
    func_0874F0(0x19A, &bounds, 0.0f);
    func_083578(func_081408(&bounds), bounds.bottom, func_0E2118(0x309));
    DrawSprite(0x52B);
    func_0874F0(0x191, &bounds, 0.0f);
    func_081618(&bounds, 1, 1);
    bounds.right = bounds.left + (short)(func_081468(&bounds) * (D_00104194->effect_volume / 255.0f)) + 1;
    bounds.left = bounds.left + 1;
    func_085328(1.0f, 1.0f, bounds.left, bounds.top, bounds.right, bounds.bottom, 0xFF00FF40, 0xFFB0FFE0, 0xFF00FF40, 0xFFB0FFE0, 0.0f);
    func_0874F0(0x19F, &bounds, 0.0f);
    func_083EE0(bounds.right, bounds.bottom, func_0E2118(0x1CA), 0.75f, 0.75f);
    func_0874F0(0x1A2, &bounds, 0.0f);
    func_082940(bounds.left, bounds.bottom, func_0E2118(0x21B), 0.75f, 0.75f);
    func_0874F0(0x18F, &bounds, 0.0f);
    if (D_00104194->language == 4)
        bounds.left += 0x30;
    func_0874F0(0x1A2, &label, 0.0f);
    func_083830(func_081408(&bounds), label.bottom, func_0E2118(0x302), 0.75f, 0.75f);
    func_0874F0(0x197, &bounds, 0.0f);
    func_081618(&bounds, 1, 1);
    bounds.right = bounds.left + (short)(func_081468(&bounds) * (D_00104194->music_volume / 255.0f)) + 1;
    bounds.left = bounds.left + 1;
    func_085328(1.0f, 1.0f, bounds.left, bounds.top, bounds.right, bounds.bottom, 0xFF00FF40, 0xFFB0FFE0, 0xFF00FF40, 0xFFB0FFE0, 0.0f);
    func_095360((int)func_0E8EC8(func_0E5858(func_096550())), -5);
}
