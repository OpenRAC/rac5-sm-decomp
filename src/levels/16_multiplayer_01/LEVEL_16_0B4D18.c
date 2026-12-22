/* RAC5 role
 * Symbol: func_0B4D18
 * Name: RequestSaveSlotPictures
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: medium
 * Behavior: When the card is ready, goes through the four save slots and
 *   requests the picture of the saved level for every slot in use. The level
 *   numbers 15 and 21 to 24 are replaced by the picture numbers 11, 12, 3, 13
 *   and 14.
 * Evidence: func_110680 returns the state of a slot and func_1106A0 its
 *   header, whose fourth word is the level. func_110DE0 stores a picture
 *   number in the record that the texture streaming code loads. That the word
 *   is a level number is an inference from the replaced values.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0B4D18; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0B4D18 */
extern int func_10FC78(int x);
extern int func_110680(int x);
extern int *func_1106A0(int x);
extern int func_110DE0(int x, int y);

void func_0B4D18(void)
{
    unsigned int i;
    int *p;
    int w;
    int v;

    if (func_10FC78(0)) {
        for (i = 0; i < 4; i++) {
            if (func_110680(i) == 1) {
                p = func_1106A0(i);
                if (p != 0) {
                    v = p[3];
                    switch (v) { case 0xF: w = 0xB; break;
                    case 0x15: w = 0xC; break;
                    case 0x16: w = 3; break;
                    case 0x17: w = 0xD; break;
                    case 0x18: w = 0xE; break; default: w = p[3]; break; }
                    func_110DE0(i, w);
                }
            }
        }
    }
}
