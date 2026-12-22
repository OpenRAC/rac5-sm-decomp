/* RAC5 role
 * Symbol: func_0BD820
 * Name: DrawMenuPageCaptions
 * Kind: descriptive
 * Subsystem: HUD / Menus
 * Confidence: medium
 * Behavior: Draws one menu page: sprites 0x3CE and 0x530 and four localized
 *   captions placed from the boxes of widgets 0x1A9, 0x1B2, 0x1B5 and 0x1A4.
 *   The last box is moved right by 0x30 when the layout value read through
 *   D_001DDDAC is 1 or 4. The first caption is drawn at full size and the
 *   other three at scale 0.75, and func_0B7710 is then called on the shared
 *   menu object D_001E8820.
 * Evidence: func_12B448 returns a string for each key, func_0AB9B8 fills
 *   each widget box, and func_0A5930 returns the horizontal centre of a box.
 *   The text keys have not been resolved to strings.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0BD820; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0BD820 */
struct Menu;

struct SaveStatus {
    char pad0[0x3C];
    int layout;
};

typedef struct Box {
    int x0, y0, x1, y1;
} Box;

extern struct Menu D_001E8820;
extern struct SaveStatus *D_001DDDAC;

extern void func_0AC6B0(unsigned int id, unsigned char align, int x, int y,
                        float scale_x, float scale_y, float angle, unsigned int color, float scale);
extern void func_0A5F50(unsigned int color);
extern int func_0AB9B8(unsigned int id, Box *box, float v);
extern int func_0A5930(Box *box);
extern char *func_12B448(int key);
extern void func_0A7A40(short x, short y, const char *text);
extern void func_0A83A8(short x, short y, const char *text, float sx, float sy);
extern void func_0A6E08(short x, short y, const char *text, float sx, float sy);
extern void func_0A7CF8(short x, short y, const char *text, float sx, float sy);
extern void func_0B7710(struct Menu *menu);

static __inline__ void DrawSprite(unsigned int id, unsigned char align, int x, int y,
                                  float scale_x, float scale_y, float angle, unsigned int color, float scale)
{
    func_0AC6B0(id, align, x, y, scale_x, scale_y, angle, color, scale);
}

void func_0BD820(void)
{
    Box box;

    DrawSprite(0x3CE, 0, 0, 0, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
    func_0A5F50(0xFFFFFFFF);

    func_0AB9B8(0x1A9, &box, 0.0f);
    func_0A7A40(func_0A5930(&box), box.y1, func_12B448(0x1DB));

    DrawSprite(0x530, 0, 0, 0, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
    func_0AB9B8(0x1B2, &box, 0.0f);
    func_0A83A8(box.x1, box.y1, func_12B448(0x1CA), 0.75f, 0.75f);

    func_0AB9B8(0x1B5, &box, 0.0f);
    func_0A6E08(box.x0, box.y1, func_12B448(0x21B), 0.75f, 0.75f);

    func_0AB9B8(0x1A4, &box, 0.0f);
    if (D_001DDDAC->layout == 4 || D_001DDDAC->layout == 1)
        box.x0 += 0x30;
    func_0A7CF8(func_0A5930(&box), box.y1, func_12B448(0x302), 0.75f, 0.75f);
    func_0B7710(&D_001E8820);
}
