/* RAC5 role
 * Symbol: func_0AEA20
 * Name: DrawMenuPageCaptions
 * Kind: descriptive
 * Subsystem: HUD / Menus
 * Confidence: medium
 * Behavior: Draws one menu page: sprites 0x3CE and 0x530 and four localized
 *   captions placed from the boxes of widgets 0x1A9, 0x1B2, 0x1B5 and 0x1A4.
 *   The last box is moved right by 0x30 when the layout value read through
 *   D_0015332C is 1 or 4. The first caption is drawn at full size and the
 *   other three at scale 0.75, and func_0A8908 is then called on the shared
 *   menu object D_0015DDA0.
 * Evidence: func_109980 returns a string for each key, func_09CD18 fills
 *   each widget box, and func_096C90 returns the horizontal centre of a box.
 *   The text keys have not been resolved to strings.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0AEA20; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0AEA20 */
struct Menu;

struct SaveStatus {
    char pad0[0x3C];
    int layout;
};

typedef struct Box {
    int x0, y0, x1, y1;
} Box;

extern struct Menu D_0015DDA0;
extern struct SaveStatus *D_0015332C;

extern void func_09DA10(unsigned int id, unsigned char align, int x, int y,
                        float scale_x, float scale_y, float angle, unsigned int color, float scale);
extern void func_0972B0(unsigned int color);
extern int func_09CD18(unsigned int id, Box *box, float v);
extern int func_096C90(Box *box);
extern char *func_109980(int key);
extern void func_098DA0(short x, short y, const char *text);
extern void func_099708(short x, short y, const char *text, float sx, float sy);
extern void func_098168(short x, short y, const char *text, float sx, float sy);
extern void func_099058(short x, short y, const char *text, float sx, float sy);
extern void func_0A8908(struct Menu *menu);

static __inline__ void DrawSprite(unsigned int id, unsigned char align, int x, int y,
                                  float scale_x, float scale_y, float angle, unsigned int color, float scale)
{
    func_09DA10(id, align, x, y, scale_x, scale_y, angle, color, scale);
}

void func_0AEA20(void)
{
    Box box;

    DrawSprite(0x3CE, 0, 0, 0, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
    func_0972B0(0xFFFFFFFF);

    func_09CD18(0x1A9, &box, 0.0f);
    func_098DA0(func_096C90(&box), box.y1, func_109980(0x1DB));

    DrawSprite(0x530, 0, 0, 0, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
    func_09CD18(0x1B2, &box, 0.0f);
    func_099708(box.x1, box.y1, func_109980(0x1CA), 0.75f, 0.75f);

    func_09CD18(0x1B5, &box, 0.0f);
    func_098168(box.x0, box.y1, func_109980(0x21B), 0.75f, 0.75f);

    func_09CD18(0x1A4, &box, 0.0f);
    if (D_0015332C->layout == 4 || D_0015332C->layout == 1)
        box.x0 += 0x30;
    func_099058(func_096C90(&box), box.y1, func_109980(0x302), 0.75f, 0.75f);
    func_0A8908(&D_0015DDA0);
}
