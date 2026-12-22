/* RAC5 role
 * Symbol: func_0A1488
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
 * Evidence: func_0965A0 is the accepted HUD_BoundingBox16 GetCenterX and
 *   func_0965D0, func_096600 and func_0966B8 read the same box; func_0977F8 is
 *   the accepted MCPFONT_FontStringPixelLength; func_099360 fills the sprite.
 *   The LEVEL_01 version at 0x0B3290 has no 0x73 entry.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0A1488; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0A1488 */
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

extern Sprite D_00275FD0[];
extern Box D_002760B8[];
extern int D_001AB498[];
extern float D_001AB4A0[];
extern int D_001AB4D0[];
extern int D_001AB4D8[];

extern int func_09C688(unsigned int id, Box *out, float value);
extern int func_0965A0(Box *box);
extern int func_0965D0(Box *box);
extern int func_096600(Box *box);
extern int func_0966B8(Box *box);
extern void func_099360(Sprite *sprite, short x, short y, short width, short height, unsigned int color);
extern void func_099BE8(Sprite *sprite, float scaleX, float scaleY);
extern int func_0977F8(const char *text);

int func_0A1488(int index, const char *text)
{
    Box offset;
    int result = 2;

    func_09C688(0x6D, &D_002760B8[index], 0.0f);
    func_09C688(0x73, &offset, 0.0f);
    D_002760B8[index].left = offset.left;
    D_002760B8[index].right = offset.right;
    func_099360(&D_00275FD0[index], func_0965A0(&D_002760B8[index]), func_0965D0(&D_002760B8[index]),
                func_096600(&D_002760B8[index]), func_0966B8(&D_002760B8[index]), 0x60402020);
    D_00275FD0[index].text = D_001AB498[index];
    D_00275FD0[index].flags |= 0x60;
    func_099BE8(&D_00275FD0[index], D_001AB4A0[index], D_001AB4A0[index]);
    if (D_00275FD0[index].state < 2) {
        D_00275FD0[index].flags |= 3;
        D_001AB4D0[index] = func_0977F8(text);
        result = 0;
    } else if (D_00275FD0[index].state < 3) {
        result = 0;
    } else {
        func_09C688(0x6E, &D_002760B8[index], 0.0f);
        D_002760B8[index].left = offset.left;
        D_002760B8[index].right = offset.right;
        D_00275FD0[index].box = D_002760B8[index];
        func_099BE8(&D_00275FD0[index], D_001AB4A0[index], D_001AB4A0[index]);
        if (D_00275FD0[index].state < 4) {
            result = 1;
        } else {
            func_09C688(0x6F, &D_002760B8[index], 0.0f);
            D_002760B8[index].left = offset.left;
            D_002760B8[index].right = offset.right;
            D_00275FD0[index].box = D_002760B8[index];
        }
    }
    D_001AB4D8[index] = func_0966B8(&D_002760B8[index]);
    D_00275FD0[index].flags &= ~0x60;
    return result;
}
