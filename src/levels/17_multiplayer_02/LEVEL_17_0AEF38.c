/* RAC5 role
 * Symbol: func_0AEF38
 * Name: DrawResultsMenuPage
 * Kind: inferred
 * Subsystem: HUD / Multiplayer menu
 * Confidence: low
 * Behavior: Draws one page of the multiplayer menu. It draws two sprite
 *   panels, places four localized captions at the bounds of four layout
 *   entries, one of them moved right by 48 when the session mode is 1 or 4,
 *   then draws the menu list and a line for the local player's record.
 * Evidence: func_09C2F0 decodes the layout rectangle of an id, func_10E8A8
 *   returns the text of a key, and func_115D28 finds the record of the player
 *   returned by func_112478. func_0AA370 receives that record and the offset
 *   -12. The page's real title is not known, only its text keys.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0AEF38; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0AEF38 */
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

extern Session *D_001950B4;
extern void func_096858(unsigned int color);
extern int func_096208(int *bounds);
extern int func_09C2F0(unsigned int id, HudBounds *bounds, float initial);
extern void func_098378(short x, short y, const char *text);
extern void func_098CE0(short x, short y, const char *text, float sx, float sy);
extern void func_097740(short x, short y, const char *text, float sx, float sy);
extern void func_098630(short x, short y, const char *text, float sx, float sy);
extern void func_09CFE8(int id, int x, int y, int flags, float sx, float sy, float angle, unsigned int color, float depth);
extern void func_0AA370(int x, int y);
extern void func_0A89F0(void *menu);
extern unsigned int func_0AB560(void);
extern MultiplayerPlayer *func_112478(int index);
extern void *func_115D28(void *slot);
extern char *func_10E8A8(int key);
extern char D_001A0098[];

static __inline__ void DrawPanel(int id)
{
    if (id != -1)
        func_09CFE8(id, 0, 0, 0, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
}

void func_0AEF38(void)
{
    HudBounds bounds;
    const char *text;
    short x;
    short y;

    DrawPanel(0x3CE);
    func_096858(0xFFFFFFFF);
    func_09C2F0(0x1A9, &bounds, 0.0f);
    func_098378(func_096208(&bounds.left), bounds.bottom, func_10E8A8(0x1DB));
    DrawPanel(0x530);
    func_09C2F0(0x1B2, &bounds, 0.0f);
    x = bounds.right;
    y = bounds.bottom;
    text = func_10E8A8(0x1CA);
    func_098CE0(x, y, text, 0.75f, 0.75f);
    func_09C2F0(0x1B5, &bounds, 0.0f);
    x = bounds.left;
    y = bounds.bottom;
    text = func_10E8A8(0x21B);
    func_097740(x, y, text, 0.75f, 0.75f);
    func_09C2F0(0x1A4, &bounds, 0.0f);
    if (D_001950B4->mode == 4 || D_001950B4->mode == 1)
        bounds.left += 0x30;
    func_098630(func_096208(&bounds.left), bounds.bottom, func_10E8A8(0x302), 0.75f, 0.75f);
    func_0A89F0(D_001A0098);
    func_0AA370((int)func_115D28(func_112478(func_0AB560())), -12);
}
