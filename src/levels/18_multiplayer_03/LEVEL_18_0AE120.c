/* RAC5 role
 * Symbol: func_0AE120
 * Name: DrawSoundOptions
 * Kind: descriptive
 * Subsystem: HUD and menus / Options
 * Confidence: medium
 * Behavior: Draws one options page: the background sprites, the title, two
 *   horizontal bars whose width is the volume divided by 255 of the slot
 *   width, three button labels at a scale of 0.75 and the text of the current
 *   player.
 * Evidence: func_09CB00 and func_099C40 draw a sprite and a colored box,
 *   func_09BE08 returns the bounds of a layout id, func_10DFE0 returns a text
 *   by id and func_0A9E08 prints the player text. The two bars read neighbour
 *   words of the record at D_001A2F34; that they are music and effect volume,
 *   and that the word compared with 4 is a language, is an assumption.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0AE120; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0AE120 */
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

extern Settings *D_001A2F34;
extern unsigned char D_001AD7D0[];

extern void func_0A8488(void *menu);
extern void func_09CB00(int id, int x, int y, int flags, float scale_x, float scale_y, float angle, unsigned int color, float depth);
extern void func_096370(unsigned int color);
extern unsigned int func_09BE08(int id, Bounds *bounds, float initial);
extern int func_095D20(const Bounds *bounds);
extern int func_095D80(const Bounds *bounds);
extern void func_095F30(Bounds *bounds, int x, int y);
extern char *func_10DFE0(int id);
extern void func_097E90(short x, short y, const char *text);
extern void func_0987F8(short x, short y, const char *text, float scale_x, float scale_y);
extern void func_097258(short x, short y, const char *text, float scale_x, float scale_y);
extern void func_098148(short x, short y, const char *text, float scale_x, float scale_y);
extern void func_099C40(float scale_x, float scale_y, short left, short top, short right, short bottom, unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3, float depth);
extern unsigned int func_0AAFF8(void);
extern void *func_111AA0(int index);
extern void *func_115370(void *player);
extern void func_0A9E08(int text, int offset);

static inline void DrawSprite(int id)
{
    func_09CB00(id, 0, 0, 0, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
}

void func_0AE120(void)
{
    Bounds bounds;
    Bounds label;

    func_0A8488(D_001AD7D0);
    DrawSprite(0x3B6);
    func_096370(0xFFFFFFFF);
    func_09BE08(0x19A, &bounds, 0.0f);
    func_097E90(func_095D20(&bounds), bounds.bottom, func_10DFE0(0x309));
    DrawSprite(0x52B);
    func_09BE08(0x191, &bounds, 0.0f);
    func_095F30(&bounds, 1, 1);
    bounds.right = bounds.left + (short)(func_095D80(&bounds) * (D_001A2F34->effect_volume / 255.0f)) + 1;
    bounds.left = bounds.left + 1;
    func_099C40(1.0f, 1.0f, bounds.left, bounds.top, bounds.right, bounds.bottom, 0xFF00FF40, 0xFFB0FFE0, 0xFF00FF40, 0xFFB0FFE0, 0.0f);
    func_09BE08(0x19F, &bounds, 0.0f);
    func_0987F8(bounds.right, bounds.bottom, func_10DFE0(0x1CA), 0.75f, 0.75f);
    func_09BE08(0x1A2, &bounds, 0.0f);
    func_097258(bounds.left, bounds.bottom, func_10DFE0(0x21B), 0.75f, 0.75f);
    func_09BE08(0x18F, &bounds, 0.0f);
    if (D_001A2F34->language == 4)
        bounds.left += 0x30;
    func_09BE08(0x1A2, &label, 0.0f);
    func_098148(func_095D20(&bounds), label.bottom, func_10DFE0(0x302), 0.75f, 0.75f);
    func_09BE08(0x197, &bounds, 0.0f);
    func_095F30(&bounds, 1, 1);
    bounds.right = bounds.left + (short)(func_095D80(&bounds) * (D_001A2F34->music_volume / 255.0f)) + 1;
    bounds.left = bounds.left + 1;
    func_099C40(1.0f, 1.0f, bounds.left, bounds.top, bounds.right, bounds.bottom, 0xFF00FF40, 0xFFB0FFE0, 0xFF00FF40, 0xFFB0FFE0, 0.0f);
    func_0A9E08((int)func_115370(func_111AA0(func_0AAFF8())), -5);
}
