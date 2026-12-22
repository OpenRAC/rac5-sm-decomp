/* RAC5 role
 * Symbol: func_0A0C08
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
 * Evidence: func_095D20 is the accepted HUD_BoundingBox16 GetCenterX and
 *   func_095D50, func_095D80 and func_095E38 read the same box; func_096F78 is
 *   the accepted MCPFONT_FontStringPixelLength; func_098AE0 fills the sprite.
 *   The LEVEL_01 version at 0x0B3290 has no 0x73 entry.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0A0C08; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0A0C08 */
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

extern Sprite D_002761D0[];
extern Box D_002762B8[];
extern int D_001AB798[];
extern float D_001AB7A0[];
extern int D_001AB7D0[];
extern int D_001AB7D8[];

extern int func_09BE08(unsigned int id, Box *out, float value);
extern int func_095D20(Box *box);
extern int func_095D50(Box *box);
extern int func_095D80(Box *box);
extern int func_095E38(Box *box);
extern void func_098AE0(Sprite *sprite, short x, short y, short width, short height, unsigned int color);
extern void func_099368(Sprite *sprite, float scaleX, float scaleY);
extern int func_096F78(const char *text);

int func_0A0C08(int index, const char *text)
{
    Box offset;
    int result = 2;

    func_09BE08(0x6D, &D_002762B8[index], 0.0f);
    func_09BE08(0x73, &offset, 0.0f);
    D_002762B8[index].left = offset.left;
    D_002762B8[index].right = offset.right;
    func_098AE0(&D_002761D0[index], func_095D20(&D_002762B8[index]), func_095D50(&D_002762B8[index]),
                func_095D80(&D_002762B8[index]), func_095E38(&D_002762B8[index]), 0x60402020);
    D_002761D0[index].text = D_001AB798[index];
    D_002761D0[index].flags |= 0x60;
    func_099368(&D_002761D0[index], D_001AB7A0[index], D_001AB7A0[index]);
    if (D_002761D0[index].state < 2) {
        D_002761D0[index].flags |= 3;
        D_001AB7D0[index] = func_096F78(text);
        result = 0;
    } else if (D_002761D0[index].state < 3) {
        result = 0;
    } else {
        func_09BE08(0x6E, &D_002762B8[index], 0.0f);
        D_002762B8[index].left = offset.left;
        D_002762B8[index].right = offset.right;
        D_002761D0[index].box = D_002762B8[index];
        func_099368(&D_002761D0[index], D_001AB7A0[index], D_001AB7A0[index]);
        if (D_002761D0[index].state < 4) {
            result = 1;
        } else {
            func_09BE08(0x6F, &D_002762B8[index], 0.0f);
            D_002762B8[index].left = offset.left;
            D_002762B8[index].right = offset.right;
            D_002761D0[index].box = D_002762B8[index];
        }
    }
    D_001AB7D8[index] = func_095E38(&D_002762B8[index]);
    D_002761D0[index].flags &= ~0x60;
    return result;
}
