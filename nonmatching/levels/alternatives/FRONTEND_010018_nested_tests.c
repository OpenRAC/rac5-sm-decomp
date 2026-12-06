/* USA FRONTEND.REL:0x010018, 360-byte C alternative (6 December 2026); no matching credit.
 * Looks up a resource record by index and, when present, calls a helper with a rectangle and a frame value derived from a float time.
 * pinned profile, default assembler: 360/360 bytes, 66 differing words.
 * Nested positive tests with a single `return 0` and an int frame passed as a float give the retail size (the retained form links 348 bytes, 73 differing words). The frame is 0 at time 0.0, 0x800 at 1.0, and otherwise the fraction combined with the whole part shifted by 11; the repeated 0.0 test reproduces retail's extra compare. Retail saves the return address in the delay slot of the index test and uses branch-likely compares for the 0.0 arms.
 * Reopen with the error-arm layout that lets the return-address save fill the first delay slot.
 */
extern char *D_0002FE1C;
extern unsigned char D_0002FE01;
extern void func_00FAC0(unsigned int *record, int *x, int *y, int *z, int *w,
                        float frame);

int func_010018(unsigned int index, int *rect, float time)
{
    unsigned int *resource;
    unsigned int *table;
    unsigned int recordType;
    unsigned int hasExtraWord;
    int frame;

    if (index != 0xffffffffU) {
        resource = (unsigned int *)D_0002FE1C;
        if (resource != 0) {
            hasExtraWord = resource[1] & 1;
            D_0002FE01 = hasExtraWord;
            if ((resource[1] & 2) != 0) {
                table = hasExtraWord ? resource + 5 : resource + 4;
                {
                    unsigned int n = *table;
                    table++;
                    table += n;
                }
                if (hasExtraWord)
                    ++table;
                if (index < *table) {
                    table++;
                    table = (unsigned int *)table[index];
                    if (hasExtraWord)
                        ++table;
                    recordType = *table++;
                    if ((recordType & 0x10000000U) != 0 && (recordType >> 29) == 2) {
                        if (time == 0.0f)
                            frame = 0;
                        else if (time == 1.0f)
                            frame = 2048;
                        else if (time == 0.0f)
                            frame = 0;
                        else {
                            int whole = (int)time;
                            int fractional = (int)((time - (float)whole) * 2047.0f);
                            frame = fractional | (whole << 11);
                        }
                        func_00FAC0(table, rect, rect + 1, rect + 2, rect + 3, (float)frame);
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
