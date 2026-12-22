/* RAC5 role
 * Symbol: func_125AA8
 * Name: DrawFadingCounter
 * Kind: inferred
 * Subsystem: Multiplayer / Screen display
 * Confidence: low
 * Behavior: Does nothing unless D_001BE624 is set and func_1135A8 returns 1.
 *   Otherwise it builds a white color with the alpha from D_001BE624, draws
 *   sprite list 7 in it with func_09CA28, draws one more sprite, formats the
 *   number D_002E2C20 and draws the text so that it ends at a fixed screen
 *   position.
 * Evidence: func_09CA28 draws every sprite of a list with a color and a
 *   rotation, and func_099078 draws scaled text that ends at a position.
 *   func_1135A8 returns the stored word that this function compares with 1.
 *   What the number counts is not established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x125AA8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x125AA8 */
int func_1135A8(void);
void func_09CA28(int a, int b, float c);
void func_09B458(int a, int b, int c, int d, int e, int f);
void func_096BF0(int a);
void func_099078(int a, int b, char *c, float d, float e);
int sprintf(char *buf, const char *fmt, ...);
extern int D_001BE624;
extern int D_002E2C20;
extern char D_001D1558[];

void func_125AA8(void)
{
    char buf[256];
    int s0;

    if (D_001BE624 == 0) {
        return;
    }
    if (func_1135A8() != 1) {
        return;
    }
    s0 = (D_001BE624 << 24) | 0x00FFFFFF;
    func_09CA28(7, s0, 0.0f);
    func_09B458(0x12, 0x1CA, 0x12, 0x1C, 0x16, s0);
    sprintf(buf, D_001D1558, D_002E2C20);
    func_096BF0(s0);
    func_099078(0x1AC, 0x10, buf, 0.75f, 0.75f);
}
