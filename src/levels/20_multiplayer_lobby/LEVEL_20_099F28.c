/* RAC5 role
 * Symbol: func_099F28
 * Name: DrawResultsMenuPage
 * Kind: inferred
 * Subsystem: HUD / Multiplayer menu
 * Confidence: low
 * Behavior: Draws one page of the multiplayer menu. It draws two sprite
 *   panels, places four localized captions at the bounds of four layout
 *   entries, one of them moved right by 48 when the session mode is 1 or 4,
 *   then draws the menu list and a line for the local player's record.
 * Evidence: func_0874F0 decodes the layout rectangle of an id, func_0E2118
 *   returns the text of a key, and func_0E8EC8 finds the record of the player
 *   returned by func_0E5858. func_095360 receives that record and the offset
 *   -12. The page's real title is not known, only its text keys.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x099F28; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x099F28 */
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

extern Session *D_00104194;
extern void func_081A58(unsigned int color);
extern int func_081408(int *bounds);
extern int func_0874F0(unsigned int id, HudBounds *bounds, float initial);
extern void func_083578(short x, short y, const char *text);
extern void func_083EE0(short x, short y, const char *text, float sx, float sy);
extern void func_082940(short x, short y, const char *text, float sx, float sy);
extern void func_083830(short x, short y, const char *text, float sx, float sy);
extern void func_0881E8(int id, int x, int y, int flags, float sx, float sy, float angle, unsigned int color, float depth);
extern void func_095360(int x, int y);
extern void func_0939E0(void *menu);
extern unsigned int func_096550(void);
extern MultiplayerPlayer *func_0E5858(int index);
extern void *func_0E8EC8(void *slot);
extern char *func_0E2118(int key);
extern char D_0010F178[];

static __inline__ void DrawPanel(int id)
{
    if (id != -1)
        func_0881E8(id, 0, 0, 0, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
}

void func_099F28(void)
{
    HudBounds bounds;
    const char *text;
    short x;
    short y;

    DrawPanel(0x3CE);
    func_081A58(0xFFFFFFFF);
    func_0874F0(0x1A9, &bounds, 0.0f);
    func_083578(func_081408(&bounds.left), bounds.bottom, func_0E2118(0x1DB));
    DrawPanel(0x530);
    func_0874F0(0x1B2, &bounds, 0.0f);
    x = bounds.right;
    y = bounds.bottom;
    text = func_0E2118(0x1CA);
    func_083EE0(x, y, text, 0.75f, 0.75f);
    func_0874F0(0x1B5, &bounds, 0.0f);
    x = bounds.left;
    y = bounds.bottom;
    text = func_0E2118(0x21B);
    func_082940(x, y, text, 0.75f, 0.75f);
    func_0874F0(0x1A4, &bounds, 0.0f);
    if (D_00104194->mode == 4 || D_00104194->mode == 1)
        bounds.left += 0x30;
    func_083830(func_081408(&bounds.left), bounds.bottom, func_0E2118(0x302), 0.75f, 0.75f);
    func_0939E0(D_0010F178);
    func_095360((int)func_0E8EC8(func_0E5858(func_096550())), -12);
}
