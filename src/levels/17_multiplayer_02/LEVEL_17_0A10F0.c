/* RAC5 role
 * Symbol: func_0A10F0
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
 * Evidence: func_096208 is the accepted HUD_BoundingBox16 GetCenterX and
 *   func_096238, func_096268 and func_096320 read the same box; func_097460 is
 *   the accepted MCPFONT_FontStringPixelLength; func_098FC8 fills the sprite.
 *   The LEVEL_01 version at 0x0B3290 has no 0x73 entry.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0A10F0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0A10F0 */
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

extern Sprite D_00267150[];
extern Box D_00267238[];
extern int D_0019D918[];
extern float D_0019D920[];
extern int D_0019D950[];
extern int D_0019D958[];

extern int func_09C2F0(unsigned int id, Box *out, float value);
extern int func_096208(Box *box);
extern int func_096238(Box *box);
extern int func_096268(Box *box);
extern int func_096320(Box *box);
extern void func_098FC8(Sprite *sprite, short x, short y, short width, short height, unsigned int color);
extern void func_099850(Sprite *sprite, float scaleX, float scaleY);
extern int func_097460(const char *text);

int func_0A10F0(int index, const char *text)
{
    Box offset;
    int result = 2;

    func_09C2F0(0x6D, &D_00267238[index], 0.0f);
    func_09C2F0(0x73, &offset, 0.0f);
    D_00267238[index].left = offset.left;
    D_00267238[index].right = offset.right;
    func_098FC8(&D_00267150[index], func_096208(&D_00267238[index]), func_096238(&D_00267238[index]),
                func_096268(&D_00267238[index]), func_096320(&D_00267238[index]), 0x60402020);
    D_00267150[index].text = D_0019D918[index];
    D_00267150[index].flags |= 0x60;
    func_099850(&D_00267150[index], D_0019D920[index], D_0019D920[index]);
    if (D_00267150[index].state < 2) {
        D_00267150[index].flags |= 3;
        D_0019D950[index] = func_097460(text);
        result = 0;
    } else if (D_00267150[index].state < 3) {
        result = 0;
    } else {
        func_09C2F0(0x6E, &D_00267238[index], 0.0f);
        D_00267238[index].left = offset.left;
        D_00267238[index].right = offset.right;
        D_00267150[index].box = D_00267238[index];
        func_099850(&D_00267150[index], D_0019D920[index], D_0019D920[index]);
        if (D_00267150[index].state < 4) {
            result = 1;
        } else {
            func_09C2F0(0x6F, &D_00267238[index], 0.0f);
            D_00267238[index].left = offset.left;
            D_00267238[index].right = offset.right;
            D_00267150[index].box = D_00267238[index];
        }
    }
    D_0019D958[index] = func_096320(&D_00267238[index]);
    D_00267150[index].flags &= ~0x60;
    return result;
}
