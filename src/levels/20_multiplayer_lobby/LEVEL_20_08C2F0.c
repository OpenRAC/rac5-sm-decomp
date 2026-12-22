/* RAC5 role
 * Symbol: func_08C2F0
 * Name: StepMenuSlotSprite
 * Kind: descriptive
 * Subsystem: HUD / Menu sprites
 * Confidence: high
 * Behavior: Steps the sprite of one menu slot. Loads the slot's box from
 *   layout entry 0x6D, takes left and right from entry 0x73, sets the sprite
 *   up centered in the box and applies the slot's scale. In states 0 and 1 it
 *   also stores the pixel width of the given text and shows the sprite; in
 *   state 3 it moves the sprite to the box of entry 0x6E, and in later states
 *   also to the one of entry 0x6F. Stores the box height and returns 0, 1 or 2
 *   for how far the sequence has come.
 * Evidence: func_081408 is the accepted HUD_BoundingBox16 GetCenterX and
 *   func_081438, func_081468 and func_081520 read the same box; func_082660 is
 *   the accepted MCPFONT_FontStringPixelLength; func_0841C8 fills the sprite.
 *   The LEVEL_01 version at 0x0B3290 has no 0x73 entry.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x08C2F0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x08C2F0 */
typedef struct {
    int left;
    int top;
    int right;
    int bottom;
} Box;

typedef struct {
    Box box;
    int color;
    int text;
    int pad_18[2];
    unsigned int flags;
    char pad_24;
    unsigned char state;
    char pad_26[0x2E];
} Sprite;

extern Sprite D_00199690[];
extern Box D_00199778[];
extern int D_0010C9F8[];
extern float D_0010CA00[];
extern int D_0010CA30[];
extern int D_0010CA38[];

extern int func_0874F0(unsigned int id, Box *out, float value);
extern int func_081408(Box *box);
extern int func_081438(Box *box);
extern int func_081468(Box *box);
extern int func_081520(Box *box);
extern void func_0841C8(Sprite *sprite, short x, short y, short width, short height, unsigned int color);
extern void func_084A50(Sprite *sprite, float scaleX, float scaleY);
extern int func_082660(const char *text);

int func_08C2F0(int index, const char *text)
{
    Box offset;
    int result = 2;

    func_0874F0(0x6D, &D_00199778[index], 0.0f);
    func_0874F0(0x73, &offset, 0.0f);
    D_00199778[index].left = offset.left;
    D_00199778[index].right = offset.right;
    func_0841C8(&D_00199690[index], func_081408(&D_00199778[index]), func_081438(&D_00199778[index]),
                func_081468(&D_00199778[index]), func_081520(&D_00199778[index]), 0x60402020);
    D_00199690[index].text = D_0010C9F8[index];
    D_00199690[index].flags |= 0x60;
    func_084A50(&D_00199690[index], D_0010CA00[index], D_0010CA00[index]);
    if (D_00199690[index].state < 2) {
        D_00199690[index].flags |= 3;
        D_0010CA30[index] = func_082660(text);
        result = 0;
    } else if (D_00199690[index].state < 3) {
        result = 0;
    } else {
        func_0874F0(0x6E, &D_00199778[index], 0.0f);
        D_00199778[index].left = offset.left;
        D_00199778[index].right = offset.right;
        D_00199690[index].box = D_00199778[index];
        func_084A50(&D_00199690[index], D_0010CA00[index], D_0010CA00[index]);
        if (D_00199690[index].state < 4) {
            result = 1;
        } else {
            func_0874F0(0x6F, &D_00199778[index], 0.0f);
            D_00199778[index].left = offset.left;
            D_00199778[index].right = offset.right;
            D_00199690[index].box = D_00199778[index];
        }
    }
    D_0010CA38[index] = func_081520(&D_00199778[index]);
    D_00199690[index].flags &= ~0x60;
    return result;
}
