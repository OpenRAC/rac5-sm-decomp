/* RAC5 role
 * Symbol: func_0A76B0
 * Name: DrawPanelByMode
 * Kind: descriptive
 * Subsystem: HUD / Progress panel
 * Confidence: medium
 * Behavior: Draws the panel of one index while its record is in state 2, 3,
 *   5 or 8. A second table chooses one of three drawing functions, which gets
 *   the index and the record. In every other state it draws nothing.
 * Evidence: D_001ABB28 holds records of 0x38 bytes with the state in front,
 *   D_001AB9C0 one mode for each index. func_0A6EB0 draws for mode 1,
 *   func_0A7310 for mode 2 and func_0A6938 for the others; each of them reads
 *   the color at 0x18 of the record. What the states stand for is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0A76B0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0A76B0 */
#include "effect_panel_dispatch_layout.h" /* sha256: 3df0fdeb31ef7108ae71be470ddd4f31f52fe1d76eed720280f791844c3d36bb */

extern Panel D_001ABB28[];
extern int D_001AB9C0[];
extern void func_0A6EB0(int index, const Panel *panel);
extern void func_0A7310(int index, const Panel *panel);
extern void func_0A6938(int index, const Panel *panel);

#define PANEL_TABLE D_001ABB28
#define PANEL_MODES D_001AB9C0
#define PANEL_MODE_ONE func_0A6EB0
#define PANEL_MODE_TWO func_0A7310
#define PANEL_MODE_DEFAULT func_0A6938

void func_0A76B0(int index)
{
#include "effect_panel_dispatch_body.h" /* sha256: b3e527a83ac513babc7418983a43b208a34451ad2073ffcd87c402cefb56effe */
}
