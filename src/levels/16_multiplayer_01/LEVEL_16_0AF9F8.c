/* RAC5 role
 * Symbol: func_0AF9F8
 * Name: DrawResultsMenuPage
 * Kind: inferred
 * Subsystem: HUD / Multiplayer menu
 * Confidence: low
 * Behavior: Draws one page of the multiplayer menu. It draws two sprite
 *   panels, places four localized captions at the bounds of four layout
 *   entries, one of them moved right by 48 when the session mode is 1 or 4,
 *   then draws the menu list and a line for the local player's record.
 * Evidence: func_09CDF8 decodes the layout rectangle of an id, func_10F330
 *   returns the text of a key, and func_1165C8 finds the record of the player
 *   returned by func_112CE8. func_0AAE30 receives that record and the offset
 *   -12. The page's real title is not known, only its text keys.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0AF9F8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0AF9F8 */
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

extern Session *D_001A1AB4;
extern void func_097360(unsigned int color);
extern int func_096D10(int *bounds);
extern int func_09CDF8(unsigned int id, HudBounds *bounds, float initial);
extern void func_098E80(short x, short y, const char *text);
extern void func_0997E8(short x, short y, const char *text, float sx, float sy);
extern void func_098248(short x, short y, const char *text, float sx, float sy);
extern void func_099138(short x, short y, const char *text, float sx, float sy);
extern void func_09DAF0(int id, int x, int y, int flags, float sx, float sy, float angle, unsigned int color, float depth);
extern void func_0AAE30(int x, int y);
extern void func_0A94B0(void *menu);
extern unsigned int func_0AC020(void);
extern MultiplayerPlayer *func_112CE8(int index);
extern void *func_1165C8(void *slot);
extern char *func_10F330(int key);
extern char D_001ACA98[];

static __inline__ void DrawPanel(int id)
{
    if (id != -1)
        func_09DAF0(id, 0, 0, 0, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
}

void func_0AF9F8(void)
{
    HudBounds bounds;
    const char *text;
    short x;
    short y;

    DrawPanel(0x3CE);
    func_097360(0xFFFFFFFF);
    func_09CDF8(0x1A9, &bounds, 0.0f);
    func_098E80(func_096D10(&bounds.left), bounds.bottom, func_10F330(0x1DB));
    DrawPanel(0x530);
    func_09CDF8(0x1B2, &bounds, 0.0f);
    x = bounds.right;
    y = bounds.bottom;
    text = func_10F330(0x1CA);
    func_0997E8(x, y, text, 0.75f, 0.75f);
    func_09CDF8(0x1B5, &bounds, 0.0f);
    x = bounds.left;
    y = bounds.bottom;
    text = func_10F330(0x21B);
    func_098248(x, y, text, 0.75f, 0.75f);
    func_09CDF8(0x1A4, &bounds, 0.0f);
    if (D_001A1AB4->mode == 4 || D_001A1AB4->mode == 1)
        bounds.left += 0x30;
    func_099138(func_096D10(&bounds.left), bounds.bottom, func_10F330(0x302), 0.75f, 0.75f);
    func_0A94B0(D_001ACA98);
    func_0AAE30((int)func_1165C8(func_112CE8(func_0AC020())), -12);
}
