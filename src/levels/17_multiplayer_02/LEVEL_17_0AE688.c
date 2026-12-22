/* RAC5 role
 * Symbol: func_0AE688
 * Name: DrawSoundOptions
 * Kind: descriptive
 * Subsystem: HUD and menus / Options
 * Confidence: medium
 * Behavior: Draws one options page: the background sprites, the title, two
 *   horizontal bars whose width is the volume divided by 255 of the slot
 *   width, three button labels at a scale of 0.75 and the text of the current
 *   player.
 * Evidence: func_09CFE8 and func_09A128 draw a sprite and a colored box,
 *   func_09C2F0 returns the bounds of a layout id, func_10E8A8 returns a text
 *   by id and func_0AA370 prints the player text. The two bars read neighbour
 *   words of the record at D_001950B4; that they are music and effect volume,
 *   and that the word compared with 4 is a language, is an assumption.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0AE688; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0AE688 */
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

extern Settings *D_001950B4;
extern unsigned char D_0019F950[];

extern void func_0A89F0(void *menu);
extern void func_09CFE8(int id, int x, int y, int flags, float scale_x, float scale_y, float angle, unsigned int color, float depth);
extern void func_096858(unsigned int color);
extern unsigned int func_09C2F0(int id, Bounds *bounds, float initial);
extern int func_096208(const Bounds *bounds);
extern int func_096268(const Bounds *bounds);
extern void func_096418(Bounds *bounds, int x, int y);
extern char *func_10E8A8(int id);
extern void func_098378(short x, short y, const char *text);
extern void func_098CE0(short x, short y, const char *text, float scale_x, float scale_y);
extern void func_097740(short x, short y, const char *text, float scale_x, float scale_y);
extern void func_098630(short x, short y, const char *text, float scale_x, float scale_y);
extern void func_09A128(float scale_x, float scale_y, short left, short top, short right, short bottom, unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3, float depth);
extern unsigned int func_0AB560(void);
extern void *func_112478(int index);
extern void *func_115D28(void *player);
extern void func_0AA370(int text, int offset);

static inline void DrawSprite(int id)
{
    func_09CFE8(id, 0, 0, 0, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
}

void func_0AE688(void)
{
    Bounds bounds;
    Bounds label;

    func_0A89F0(D_0019F950);
    DrawSprite(0x3B6);
    func_096858(0xFFFFFFFF);
    func_09C2F0(0x19A, &bounds, 0.0f);
    func_098378(func_096208(&bounds), bounds.bottom, func_10E8A8(0x309));
    DrawSprite(0x52B);
    func_09C2F0(0x191, &bounds, 0.0f);
    func_096418(&bounds, 1, 1);
    bounds.right = bounds.left + (short)(func_096268(&bounds) * (D_001950B4->effect_volume / 255.0f)) + 1;
    bounds.left = bounds.left + 1;
    func_09A128(1.0f, 1.0f, bounds.left, bounds.top, bounds.right, bounds.bottom, 0xFF00FF40, 0xFFB0FFE0, 0xFF00FF40, 0xFFB0FFE0, 0.0f);
    func_09C2F0(0x19F, &bounds, 0.0f);
    func_098CE0(bounds.right, bounds.bottom, func_10E8A8(0x1CA), 0.75f, 0.75f);
    func_09C2F0(0x1A2, &bounds, 0.0f);
    func_097740(bounds.left, bounds.bottom, func_10E8A8(0x21B), 0.75f, 0.75f);
    func_09C2F0(0x18F, &bounds, 0.0f);
    if (D_001950B4->language == 4)
        bounds.left += 0x30;
    func_09C2F0(0x1A2, &label, 0.0f);
    func_098630(func_096208(&bounds), label.bottom, func_10E8A8(0x302), 0.75f, 0.75f);
    func_09C2F0(0x197, &bounds, 0.0f);
    func_096418(&bounds, 1, 1);
    bounds.right = bounds.left + (short)(func_096268(&bounds) * (D_001950B4->music_volume / 255.0f)) + 1;
    bounds.left = bounds.left + 1;
    func_09A128(1.0f, 1.0f, bounds.left, bounds.top, bounds.right, bounds.bottom, 0xFF00FF40, 0xFFB0FFE0, 0xFF00FF40, 0xFFB0FFE0, 0.0f);
    func_0AA370((int)func_115D28(func_112478(func_0AB560())), -5);
}
