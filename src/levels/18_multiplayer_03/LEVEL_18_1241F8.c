/* RAC5 role
 * Symbol: func_1241F8
 * Name: DrawFadingCounter
 * Kind: inferred
 * Subsystem: Multiplayer / Screen display
 * Confidence: low
 * Behavior: Does nothing unless D_001BE92C is set and func_111BB8 returns 1.
 *   Otherwise it builds a white color with the alpha from D_001BE92C, draws
 *   sprite list 7 in it with func_09C1A8, draws one more sprite, formats the
 *   number D_002E2E20 and draws the text so that it ends at a fixed screen
 *   position.
 * Evidence: func_09C1A8 draws every sprite of a list with a color and a
 *   rotation, and func_0987F8 draws scaled text that ends at a position.
 *   func_111BB8 returns the stored word that this function compares with 1.
 *   What the number counts is not established.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x1241F8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x1241F8 */
int func_111BB8(void);
void func_09C1A8(int a, int b, float c);
void func_09ABD8(int a, int b, int c, int d, int e, int f);
void func_096370(int a);
void func_0987F8(int a, int b, char *c, float d, float e);
int sprintf(char *buf, const char *fmt, ...);
extern int D_001BE92C;
extern int D_002E2E20;
extern char D_001D18D8[];

void func_1241F8(void)
{
    char buf[256];
    int s0;

    if (D_001BE92C == 0) {
        return;
    }
    if (func_111BB8() != 1) {
        return;
    }
    s0 = (D_001BE92C << 24) | 0x00FFFFFF;
    func_09C1A8(7, s0, 0.0f);
    func_09ABD8(0x12, 0x1CA, 0x12, 0x1C, 0x16, s0);
    sprintf(buf, D_001D18D8, D_002E2E20);
    func_096370(s0);
    func_0987F8(0x1AC, 0x10, buf, 0.75f, 0.75f);
}
