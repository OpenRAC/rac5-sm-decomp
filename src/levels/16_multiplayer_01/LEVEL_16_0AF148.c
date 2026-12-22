/* RAC5 role
 * Symbol: func_0AF148
 * Name: DrawSoundOptions
 * Kind: descriptive
 * Subsystem: HUD and menus / Options
 * Confidence: medium
 * Behavior: Draws one options page: the background sprites, the title, two
 *   horizontal bars whose width is the volume divided by 255 of the slot
 *   width, three button labels at a scale of 0.75 and the text of the current
 *   player.
 * Evidence: func_09DAF0 and func_09AC30 draw a sprite and a colored box,
 *   func_09CDF8 returns the bounds of a layout id, func_10F330 returns a text
 *   by id and func_0AAE30 prints the player text. The two bars read neighbour
 *   words of the record at D_001A1AB4; that they are music and effect volume,
 *   and that the word compared with 4 is a language, is an assumption.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0AF148; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0AF148 */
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

extern Settings *D_001A1AB4;
extern unsigned char D_001AC350[];

extern void func_0A94B0(void *menu);
extern void func_09DAF0(int id, int x, int y, int flags, float scale_x, float scale_y, float angle, unsigned int color, float depth);
extern void func_097360(unsigned int color);
extern unsigned int func_09CDF8(int id, Bounds *bounds, float initial);
extern int func_096D10(const Bounds *bounds);
extern int func_096D70(const Bounds *bounds);
extern void func_096F20(Bounds *bounds, int x, int y);
extern char *func_10F330(int id);
extern void func_098E80(short x, short y, const char *text);
extern void func_0997E8(short x, short y, const char *text, float scale_x, float scale_y);
extern void func_098248(short x, short y, const char *text, float scale_x, float scale_y);
extern void func_099138(short x, short y, const char *text, float scale_x, float scale_y);
extern void func_09AC30(float scale_x, float scale_y, short left, short top, short right, short bottom, unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3, float depth);
extern unsigned int func_0AC020(void);
extern void *func_112CE8(int index);
extern void *func_1165C8(void *player);
extern void func_0AAE30(int text, int offset);

static inline void DrawSprite(int id)
{
    func_09DAF0(id, 0, 0, 0, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
}

void func_0AF148(void)
{
    Bounds bounds;
    Bounds label;

    func_0A94B0(D_001AC350);
    DrawSprite(0x3B6);
    func_097360(0xFFFFFFFF);
    func_09CDF8(0x19A, &bounds, 0.0f);
    func_098E80(func_096D10(&bounds), bounds.bottom, func_10F330(0x309));
    DrawSprite(0x52B);
    func_09CDF8(0x191, &bounds, 0.0f);
    func_096F20(&bounds, 1, 1);
    bounds.right = bounds.left + (short)(func_096D70(&bounds) * (D_001A1AB4->effect_volume / 255.0f)) + 1;
    bounds.left = bounds.left + 1;
    func_09AC30(1.0f, 1.0f, bounds.left, bounds.top, bounds.right, bounds.bottom, 0xFF00FF40, 0xFFB0FFE0, 0xFF00FF40, 0xFFB0FFE0, 0.0f);
    func_09CDF8(0x19F, &bounds, 0.0f);
    func_0997E8(bounds.right, bounds.bottom, func_10F330(0x1CA), 0.75f, 0.75f);
    func_09CDF8(0x1A2, &bounds, 0.0f);
    func_098248(bounds.left, bounds.bottom, func_10F330(0x21B), 0.75f, 0.75f);
    func_09CDF8(0x18F, &bounds, 0.0f);
    if (D_001A1AB4->language == 4)
        bounds.left += 0x30;
    func_09CDF8(0x1A2, &label, 0.0f);
    func_099138(func_096D10(&bounds), label.bottom, func_10F330(0x302), 0.75f, 0.75f);
    func_09CDF8(0x197, &bounds, 0.0f);
    func_096F20(&bounds, 1, 1);
    bounds.right = bounds.left + (short)(func_096D70(&bounds) * (D_001A1AB4->music_volume / 255.0f)) + 1;
    bounds.left = bounds.left + 1;
    func_09AC30(1.0f, 1.0f, bounds.left, bounds.top, bounds.right, bounds.bottom, 0xFF00FF40, 0xFFB0FFE0, 0xFF00FF40, 0xFFB0FFE0, 0.0f);
    func_0AAE30((int)func_1165C8(func_112CE8(func_0AC020())), -5);
}
