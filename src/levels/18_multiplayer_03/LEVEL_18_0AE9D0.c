/* RAC5 role
 * Symbol: func_0AE9D0
 * Name: DrawResultsMenuPage
 * Kind: inferred
 * Subsystem: HUD / Multiplayer menu
 * Confidence: low
 * Behavior: Draws one page of the multiplayer menu. It draws two sprite
 *   panels, places four localized captions at the bounds of four layout
 *   entries, one of them moved right by 48 when the session mode is 1 or 4,
 *   then draws the menu list and a line for the local player's record.
 * Evidence: func_09BE08 decodes the layout rectangle of an id, func_10DFE0
 *   returns the text of a key, and func_115370 finds the record of the player
 *   returned by func_111AA0. func_0A9E08 receives that record and the offset
 *   -12. The page's real title is not known, only its text keys.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0AE9D0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0AE9D0 */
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

extern Session *D_001A2F34;
extern void func_096370(unsigned int color);
extern int func_095D20(int *bounds);
extern int func_09BE08(unsigned int id, HudBounds *bounds, float initial);
extern void func_097E90(short x, short y, const char *text);
extern void func_0987F8(short x, short y, const char *text, float sx, float sy);
extern void func_097258(short x, short y, const char *text, float sx, float sy);
extern void func_098148(short x, short y, const char *text, float sx, float sy);
extern void func_09CB00(int id, int x, int y, int flags, float sx, float sy, float angle, unsigned int color, float depth);
extern void func_0A9E08(int x, int y);
extern void func_0A8488(void *menu);
extern unsigned int func_0AAFF8(void);
extern MultiplayerPlayer *func_111AA0(int index);
extern void *func_115370(void *slot);
extern char *func_10DFE0(int key);
extern char D_001ADF18[];

static __inline__ void DrawPanel(int id)
{
    if (id != -1)
        func_09CB00(id, 0, 0, 0, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
}

void func_0AE9D0(void)
{
    HudBounds bounds;
    const char *text;
    short x;
    short y;

    DrawPanel(0x3CE);
    func_096370(0xFFFFFFFF);
    func_09BE08(0x1A9, &bounds, 0.0f);
    func_097E90(func_095D20(&bounds.left), bounds.bottom, func_10DFE0(0x1DB));
    DrawPanel(0x530);
    func_09BE08(0x1B2, &bounds, 0.0f);
    x = bounds.right;
    y = bounds.bottom;
    text = func_10DFE0(0x1CA);
    func_0987F8(x, y, text, 0.75f, 0.75f);
    func_09BE08(0x1B5, &bounds, 0.0f);
    x = bounds.left;
    y = bounds.bottom;
    text = func_10DFE0(0x21B);
    func_097258(x, y, text, 0.75f, 0.75f);
    func_09BE08(0x1A4, &bounds, 0.0f);
    if (D_001A2F34->mode == 4 || D_001A2F34->mode == 1)
        bounds.left += 0x30;
    func_098148(func_095D20(&bounds.left), bounds.bottom, func_10DFE0(0x302), 0.75f, 0.75f);
    func_0A8488(D_001ADF18);
    func_0A9E08((int)func_115370(func_111AA0(func_0AAFF8())), -12);
}
