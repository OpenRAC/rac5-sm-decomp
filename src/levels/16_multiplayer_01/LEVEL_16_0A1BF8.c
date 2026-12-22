/* RAC5 role
 * Symbol: func_0A1BF8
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
 * Evidence: func_096D10 is the accepted HUD_BoundingBox16 GetCenterX and
 *   func_096D40, func_096D70 and func_096E28 read the same box; func_097F68 is
 *   the accepted MCPFONT_FontStringPixelLength; func_099AD0 fills the sprite.
 *   The LEVEL_01 version at 0x0B3290 has no 0x73 entry.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0A1BF8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0A1BF8 */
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

extern Sprite D_00275E50[];
extern Box D_00275F38[];
extern int D_001AA318[];
extern float D_001AA320[];
extern int D_001AA350[];
extern int D_001AA358[];

extern int func_09CDF8(unsigned int id, Box *out, float value);
extern int func_096D10(Box *box);
extern int func_096D40(Box *box);
extern int func_096D70(Box *box);
extern int func_096E28(Box *box);
extern void func_099AD0(Sprite *sprite, short x, short y, short width, short height, unsigned int color);
extern void func_09A358(Sprite *sprite, float scaleX, float scaleY);
extern int func_097F68(const char *text);

int func_0A1BF8(int index, const char *text)
{
    Box offset;
    int result = 2;

    func_09CDF8(0x6D, &D_00275F38[index], 0.0f);
    func_09CDF8(0x73, &offset, 0.0f);
    D_00275F38[index].left = offset.left;
    D_00275F38[index].right = offset.right;
    func_099AD0(&D_00275E50[index], func_096D10(&D_00275F38[index]), func_096D40(&D_00275F38[index]),
                func_096D70(&D_00275F38[index]), func_096E28(&D_00275F38[index]), 0x60402020);
    D_00275E50[index].text = D_001AA318[index];
    D_00275E50[index].flags |= 0x60;
    func_09A358(&D_00275E50[index], D_001AA320[index], D_001AA320[index]);
    if (D_00275E50[index].state < 2) {
        D_00275E50[index].flags |= 3;
        D_001AA350[index] = func_097F68(text);
        result = 0;
    } else if (D_00275E50[index].state < 3) {
        result = 0;
    } else {
        func_09CDF8(0x6E, &D_00275F38[index], 0.0f);
        D_00275F38[index].left = offset.left;
        D_00275F38[index].right = offset.right;
        D_00275E50[index].box = D_00275F38[index];
        func_09A358(&D_00275E50[index], D_001AA320[index], D_001AA320[index]);
        if (D_00275E50[index].state < 4) {
            result = 1;
        } else {
            func_09CDF8(0x6F, &D_00275F38[index], 0.0f);
            D_00275F38[index].left = offset.left;
            D_00275F38[index].right = offset.right;
            D_00275E50[index].box = D_00275F38[index];
        }
    }
    D_001AA358[index] = func_096E28(&D_00275F38[index]);
    D_00275E50[index].flags &= ~0x60;
    return result;
}
