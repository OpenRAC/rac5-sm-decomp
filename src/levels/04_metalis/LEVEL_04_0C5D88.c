/* RAC5 role
 * Symbol: func_0C5D88
 * Name: DrawMenuPageCaptions
 * Kind: descriptive
 * Subsystem: HUD / Menus
 * Confidence: medium
 * Behavior: Draws one menu page: sprites 0x3CE and 0x530 and four localized
 *   captions placed from the boxes of widgets 0x1A9, 0x1B2, 0x1B5 and 0x1A4.
 *   The last box is moved right by 0x30 when the layout value read through
 *   D_0020D12C is 1 or 4. The first caption is drawn at full size and the
 *   other three at scale 0.75, and func_0BFC40 is then called on the shared
 *   menu object D_00217EE0.
 * Evidence: func_13E930 returns a string for each key, func_0B3958 fills
 *   each widget box, and func_0AD890 returns the horizontal centre of a box.
 *   The text keys have not been resolved to strings.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0C5D88; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0C5D88 */
struct Menu;

struct SaveStatus {
    char pad0[0x3C];
    int layout;
};

typedef struct Box {
    int x0, y0, x1, y1;
} Box;

extern struct Menu D_00217EE0;
extern struct SaveStatus *D_0020D12C;

extern void func_0B4650(unsigned int id, unsigned char align, int x, int y,
                        float scale_x, float scale_y, float angle, unsigned int color, float scale);
extern void func_0ADEF0(unsigned int color);
extern int func_0B3958(unsigned int id, Box *box, float v);
extern int func_0AD890(Box *box);
extern char *func_13E930(int key);
extern void func_0AF9E0(short x, short y, const char *text);
extern void func_0B0348(short x, short y, const char *text, float sx, float sy);
extern void func_0AEDA8(short x, short y, const char *text, float sx, float sy);
extern void func_0AFC98(short x, short y, const char *text, float sx, float sy);
extern void func_0BFC40(struct Menu *menu);

static __inline__ void DrawSprite(unsigned int id, unsigned char align, int x, int y,
                                  float scale_x, float scale_y, float angle, unsigned int color, float scale)
{
    func_0B4650(id, align, x, y, scale_x, scale_y, angle, color, scale);
}

void func_0C5D88(void)
{
    Box box;

    DrawSprite(0x3CE, 0, 0, 0, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
    func_0ADEF0(0xFFFFFFFF);

    func_0B3958(0x1A9, &box, 0.0f);
    func_0AF9E0(func_0AD890(&box), box.y1, func_13E930(0x1DB));

    DrawSprite(0x530, 0, 0, 0, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
    func_0B3958(0x1B2, &box, 0.0f);
    func_0B0348(box.x1, box.y1, func_13E930(0x1CA), 0.75f, 0.75f);

    func_0B3958(0x1B5, &box, 0.0f);
    func_0AEDA8(box.x0, box.y1, func_13E930(0x21B), 0.75f, 0.75f);

    func_0B3958(0x1A4, &box, 0.0f);
    if (D_0020D12C->layout == 4 || D_0020D12C->layout == 1)
        box.x0 += 0x30;
    func_0AFC98(func_0AD890(&box), box.y1, func_13E930(0x302), 0.75f, 0.75f);
    func_0BFC40(&D_00217EE0);
}
