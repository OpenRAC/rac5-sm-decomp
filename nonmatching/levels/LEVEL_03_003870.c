/* LEVEL_03:0x003870. Updates a display slot and records its first coordinate.
 * The local GNU replay produced 72 of 76 expected bytes, with 7 of 19 word
 * positions equal. The first different word is at +0x04. Reopen when the
 * original pre-call argument staging is explained.
 */
typedef struct {
    char pad00[0xc];
    int limit;
    char pad10[4];
} DisplaySlot;

typedef struct {
    char pad00[0xb4];
    DisplaySlot slot;
    float coordinate;
} DisplayState;

extern DisplayState *D_002078D4;
extern void func_003608(DisplaySlot *, float, float, int, int);

void func_003870(int first, int second, float x, float y)
{
    func_003608(&D_002078D4->slot, x, y, first, second);
    D_002078D4->coordinate = x;
}
