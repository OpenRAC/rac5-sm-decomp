/* RAC5 role
 * Symbol: func_1828E8
 * Name: Lvl09ShockerLevelSetup
 * Kind: descriptive
 * Subsystem: Moby classes / Lvl09Shocker
 * Confidence: high
 * Behavior: Level setup of the shocker class. It writes the texture numbers
 *   of three materials into their state words, builds a ring strip of ten
 *   segments in a fixed vertex array and looks up the sound of the class.
 * Evidence: No direct call exists; the class table names this slot
 *   Lvl09Shocker::level_setup. func_099A48 is the accepted ring strip builder
 *   and receives 22 vertices for 10 segments, func_123000 finds a sound by its
 *   signature, and the accepted sprite function LEVEL_09:0x1829B8 draws with
 *   the state word D_001F253C.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x1828E8; one complete USA placement
 */

/* LEVEL_09.REL:0x1828E8 */
typedef struct Vertex Vertex;
struct GDE_Sound;

extern int D_0027F540[];
extern unsigned int D_001F252C;
extern int D_001F2530;
extern unsigned int D_001F2534;
extern int D_001F2538;
extern unsigned int D_001F253C;
extern int D_001F2540;
extern struct GDE_Sound *D_001F2544;
extern Vertex D_0037E3D0[];

extern void func_099A48(Vertex *vertices, int count, int segments);
extern struct GDE_Sound *func_123000(unsigned int signature);

void func_1828E8(void)
{
    D_001F2534 = (D_001F2534 & 0xF800FFFF) | (D_0027F540[D_001F2538] << 16);
    D_001F252C = (D_001F252C & 0xF800FFFF) | (D_0027F540[D_001F2530] << 16);
    D_001F253C = (D_001F253C & 0xF800FFFF) | (D_0027F540[D_001F2540] << 16);
    func_099A48(D_0037E3D0, 22, 10);
    D_001F2544 = func_123000(0x47EE1E2E);
}
