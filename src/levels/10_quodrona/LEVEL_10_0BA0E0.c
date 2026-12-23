/* RAC5 role
 * Symbol: func_0BA0E0
 * Name: DrawPanelByMode
 * Kind: descriptive
 * Subsystem: HUD / Progress panel
 * Confidence: medium
 * Behavior: Draws the panel of one index while its record is in state 2, 3,
 *   5 or 8. A second table chooses one of three drawing functions, which gets
 *   the index and the record. In every other state it draws nothing.
 * Evidence: D_00205928 holds records of 0x38 bytes with the state in front,
 *   D_002057C0 one mode for each index. func_0B98E0 draws for mode 1,
 *   func_0B9D40 for mode 2 and func_0B9368 for the others; each of them reads
 *   the color at 0x18 of the record. What the states stand for is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0BA0E0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0BA0E0 */
#include "effect_panel_dispatch_layout.h" /* sha256: 3df0fdeb31ef7108ae71be470ddd4f31f52fe1d76eed720280f791844c3d36bb */

extern Panel D_00205928[];
extern int D_002057C0[];
extern void func_0B98E0(int index, const Panel *panel);
extern void func_0B9D40(int index, const Panel *panel);
extern void func_0B9368(int index, const Panel *panel);

#define PANEL_TABLE D_00205928
#define PANEL_MODES D_002057C0
#define PANEL_MODE_ONE func_0B98E0
#define PANEL_MODE_TWO func_0B9D40
#define PANEL_MODE_DEFAULT func_0B9368

void func_0BA0E0(int index)
{
#include "effect_panel_dispatch_body.h" /* sha256: b3e527a83ac513babc7418983a43b208a34451ad2073ffcd87c402cefb56effe */
}
