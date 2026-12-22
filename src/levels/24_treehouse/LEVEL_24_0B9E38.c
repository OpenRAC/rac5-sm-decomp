/* RAC5 role
 * Symbol: func_0B9E38
 * Name: DrawMenuPageCaptions
 * Kind: descriptive
 * Subsystem: HUD / Menus
 * Confidence: medium
 * Behavior: Draws one menu page: sprites 0x3CE and 0x530 and four localized
 *   captions placed from the boxes of widgets 0x1A9, 0x1B2, 0x1B5 and 0x1A4.
 *   The last box is moved right by 0x30 when the layout value read through
 *   D_001C4C2C is 1 or 4. The first caption is drawn at full size and the
 *   other three at scale 0.75, and func_0B3CF0 is then called on the shared
 *   menu object D_001CF6A0.
 * Evidence: func_127FB0 returns a string for each key, func_0A7F80 fills
 *   each widget box, and func_0A1EF8 returns the horizontal centre of a box.
 *   The text keys have not been resolved to strings.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0B9E38; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0B9E38 */
struct Menu;

struct SaveStatus {
    char pad0[0x3C];
    int layout;
};

typedef struct Box {
    int x0, y0, x1, y1;
} Box;

extern struct Menu D_001CF6A0;
extern struct SaveStatus *D_001C4C2C;

extern void func_0A8C78(unsigned int id, unsigned char align, int x, int y,
                        float scale_x, float scale_y, float angle, unsigned int color, float scale);
extern void func_0A2518(unsigned int color);
extern int func_0A7F80(unsigned int id, Box *box, float v);
extern int func_0A1EF8(Box *box);
extern char *func_127FB0(int key);
extern void func_0A4008(short x, short y, const char *text);
extern void func_0A4970(short x, short y, const char *text, float sx, float sy);
extern void func_0A33D0(short x, short y, const char *text, float sx, float sy);
extern void func_0A42C0(short x, short y, const char *text, float sx, float sy);
extern void func_0B3CF0(struct Menu *menu);

static __inline__ void DrawSprite(unsigned int id, unsigned char align, int x, int y,
                                  float scale_x, float scale_y, float angle, unsigned int color, float scale)
{
    func_0A8C78(id, align, x, y, scale_x, scale_y, angle, color, scale);
}

void func_0B9E38(void)
{
    Box box;

    DrawSprite(0x3CE, 0, 0, 0, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
    func_0A2518(0xFFFFFFFF);

    func_0A7F80(0x1A9, &box, 0.0f);
    func_0A4008(func_0A1EF8(&box), box.y1, func_127FB0(0x1DB));

    DrawSprite(0x530, 0, 0, 0, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
    func_0A7F80(0x1B2, &box, 0.0f);
    func_0A4970(box.x1, box.y1, func_127FB0(0x1CA), 0.75f, 0.75f);

    func_0A7F80(0x1B5, &box, 0.0f);
    func_0A33D0(box.x0, box.y1, func_127FB0(0x21B), 0.75f, 0.75f);

    func_0A7F80(0x1A4, &box, 0.0f);
    if (D_001C4C2C->layout == 4 || D_001C4C2C->layout == 1)
        box.x0 += 0x30;
    func_0A42C0(func_0A1EF8(&box), box.y1, func_127FB0(0x302), 0.75f, 0.75f);
    func_0B3CF0(&D_001CF6A0);
}
