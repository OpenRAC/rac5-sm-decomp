/* RAC5 role
 * Symbol: func_0C60A8
 * Name: RequestSaveSlotPictures
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: medium
 * Behavior: When the card is ready, goes through the four save slots and
 *   requests the picture of the saved level for every slot in use. The level
 *   numbers 15 and 21 to 24 are replaced by the picture numbers 11, 12, 3, 13
 *   and 14.
 * Evidence: func_133910 returns the state of a slot and func_133930 its
 *   header, whose fourth word is the level. func_134070 stores a picture
 *   number in the record that the texture streaming code loads. That the word
 *   is a level number is an inference from the replaced values.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0C60A8; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0C60A8 */
extern int func_132E00(int x);
extern int func_133910(int x);
extern int *func_133930(int x);
extern int func_134070(int x, int y);

void func_0C60A8(void)
{
    unsigned int i;
    int *p;
    int w;
    int v;

    if (func_132E00(0)) {
        for (i = 0; i < 4; i++) {
            if (func_133910(i) == 1) {
                p = func_133930(i);
                if (p != 0) {
                    v = p[3];
                    switch (v) { case 0xF: w = 0xB; break;
                    case 0x15: w = 0xC; break;
                    case 0x16: w = 3; break;
                    case 0x17: w = 0xD; break;
                    case 0x18: w = 0xE; break; default: w = p[3]; break; }
                    func_134070(i, w);
                }
            }
        }
    }
}
