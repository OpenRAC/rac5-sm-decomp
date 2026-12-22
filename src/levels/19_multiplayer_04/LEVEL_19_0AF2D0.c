/* RAC5 role
 * Symbol: func_0AF2D0
 * Name: DrawResultsMenuPage
 * Kind: inferred
 * Subsystem: HUD / Multiplayer menu
 * Confidence: low
 * Behavior: Draws one page of the multiplayer menu. It draws two sprite
 *   panels, places four localized captions at the bounds of four layout
 *   entries, one of them moved right by 48 when the session mode is 1 or 4,
 *   then draws the menu list and a line for the local player's record.
 * Evidence: func_09C688 decodes the layout rectangle of an id, func_10F9D0
 *   returns the text of a key, and func_116D40 finds the record of the player
 *   returned by func_113490. func_0AA708 receives that record and the offset
 *   -12. The page's real title is not known, only its text keys.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0AF2D0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0AF2D0 */
typedef struct {
    int left;
    int top;
    int right;
    int bottom;
} HudBounds;

typedef struct MultiplayerPlayer MultiplayerPlayer;

typedef struct {
    char pad_00[0x3C];
    int mode;
} Session;

extern Session *D_001A2C34;
extern void func_096BF0(unsigned int color);
extern int func_0965A0(int *bounds);
extern int func_09C688(unsigned int id, HudBounds *bounds, float initial);
extern void func_098710(short x, short y, const char *text);
extern void func_099078(short x, short y, const char *text, float sx, float sy);
extern void func_097AD8(short x, short y, const char *text, float sx, float sy);
extern void func_0989C8(short x, short y, const char *text, float sx, float sy);
extern void func_09D380(int id, int x, int y, int flags, float sx, float sy, float angle, unsigned int color, float depth);
extern void func_0AA708(int x, int y);
extern void func_0A8D88(void *menu);
extern unsigned int func_0AB8F8(void);
extern MultiplayerPlayer *func_113490(int index);
extern void *func_116D40(void *slot);
extern char *func_10F9D0(int key);
extern char D_001ADC18[];

static __inline__ void DrawPanel(int id)
{
    if (id != -1)
        func_09D380(id, 0, 0, 0, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
}

void func_0AF2D0(void)
{
    HudBounds bounds;
    const char *text;
    short x;
    short y;

    DrawPanel(0x3CE);
    func_096BF0(0xFFFFFFFF);
    func_09C688(0x1A9, &bounds, 0.0f);
    func_098710(func_0965A0(&bounds.left), bounds.bottom, func_10F9D0(0x1DB));
    DrawPanel(0x530);
    func_09C688(0x1B2, &bounds, 0.0f);
    x = bounds.right;
    y = bounds.bottom;
    text = func_10F9D0(0x1CA);
    func_099078(x, y, text, 0.75f, 0.75f);
    func_09C688(0x1B5, &bounds, 0.0f);
    x = bounds.left;
    y = bounds.bottom;
    text = func_10F9D0(0x21B);
    func_097AD8(x, y, text, 0.75f, 0.75f);
    func_09C688(0x1A4, &bounds, 0.0f);
    if (D_001A2C34->mode == 4 || D_001A2C34->mode == 1)
        bounds.left += 0x30;
    func_0989C8(func_0965A0(&bounds.left), bounds.bottom, func_10F9D0(0x302), 0.75f, 0.75f);
    func_0A8D88(D_001ADC18);
    func_0AA708((int)func_116D40(func_113490(func_0AB8F8())), -12);
}
