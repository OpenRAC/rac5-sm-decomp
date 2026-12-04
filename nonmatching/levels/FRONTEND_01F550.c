/* USA FRONTEND.REL:0x01F550, retained C.
 * Representative link under pinned/gnu-ee-trial -O2 -G0, 404/412 bytes, 88 differing words, first difference +0x8.
 * Isolated links reproduced the complete body at 0/21 placements.
 * Reopen: Recover the shared final-add register lifetimes and case layout on the qualified route, preserving the malformed-lead behavior and the five-byte arithmetic.
 * No matching credit.
 */
int func_01F550(unsigned char *text, int *used)
{
    int length = 0;
    unsigned int value = 0;
    unsigned int lead = text[0];
    unsigned int prefix;
    unsigned int suffix;

    if (lead < 0x7f) {
        value = lead;
        length = 1;
    } else if ((unsigned char)(lead - 0xc0) < 0x20) {
        prefix = (lead << 6) - 0x3080;
        suffix = text[1];
        length = 2;
        goto combine;
    } else if ((unsigned char)(lead - 0xe0) < 0x10) {
        prefix = (lead - 0xe0) << 12;
        prefix += ((unsigned int)text[1] - 0x80) << 6;
        prefix -= 0x80;
        value = prefix + text[2];
        length = 3;
    } else if ((unsigned char)(lead - 0xf0) < 8) {
        prefix = (lead - 0xf0) << 18;
        prefix += ((unsigned int)text[1] - 0x80) << 12;
        prefix += ((unsigned int)text[2] - 0x80) << 6;
        prefix -= 0x80;
        value = prefix + text[3];
        length = 4;
    } else if ((unsigned char)(lead - 0xf8) < 4) {
        prefix = (lead - 0xf8) << 24;
        prefix += ((unsigned int)text[1] - 0x80) << 18;
        prefix += ((unsigned int)text[2] - 0x80) << 12;
        prefix += ((unsigned int)text[3] - 0x80) << 6;
        suffix = text[4];
        length = 5;
        goto combine;
    } else if ((unsigned char)(lead - 0xfc) < 2) {
        prefix = lead << 30;
        prefix += ((unsigned int)text[1] - 0x80) << 24;
        prefix += ((unsigned int)text[2] - 0x80) << 18;
        prefix += ((unsigned int)text[3] - 0x80) << 12;
        prefix += ((unsigned int)text[4] - 0x80) << 6;
        prefix -= 0x80;
        suffix = text[5];
        length = 6;
combine:
        value = prefix + suffix;
    }

    if (used != 0)
        *used = length;
    return value;
}
