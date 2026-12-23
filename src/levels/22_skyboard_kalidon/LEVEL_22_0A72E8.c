/* RAC5 role
 * Symbol: func_0A72E8
 * Name: DrawPanelByMode
 * Kind: descriptive
 * Subsystem: HUD / Progress panel
 * Confidence: medium
 * Behavior: Draws the panel of one index while its record is in state 2, 3,
 *   5 or 8. A second table chooses one of three drawing functions, which gets
 *   the index and the record. In every other state it draws nothing.
 * Evidence: D_0015BCA8 holds records of 0x38 bytes with the state in front,
 *   D_0015BB40 one mode for each index. func_0A6AE8 draws for mode 1,
 *   func_0A6F48 for mode 2 and func_0A6570 for the others; each of them reads
 *   the color at 0x18 of the record. What the states stand for is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0A72E8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0A72E8 */
#include "effect_panel_dispatch_layout.h" /* sha256: 3df0fdeb31ef7108ae71be470ddd4f31f52fe1d76eed720280f791844c3d36bb */

extern Panel D_0015BCA8[];
extern int D_0015BB40[];
extern void func_0A6AE8(int index, const Panel *panel);
extern void func_0A6F48(int index, const Panel *panel);
extern void func_0A6570(int index, const Panel *panel);

#define PANEL_TABLE D_0015BCA8
#define PANEL_MODES D_0015BB40
#define PANEL_MODE_ONE func_0A6AE8
#define PANEL_MODE_TWO func_0A6F48
#define PANEL_MODE_DEFAULT func_0A6570

void func_0A72E8(int index)
{
#include "effect_panel_dispatch_body.h" /* sha256: b3e527a83ac513babc7418983a43b208a34451ad2073ffcd87c402cefb56effe */
}
