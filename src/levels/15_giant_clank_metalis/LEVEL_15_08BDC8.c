/* RAC5 role
 * Symbol: func_08BDC8
 * Name: DrawTextBox
 * Kind: descriptive
 * Subsystem: Text / Text box
 * Confidence: high
 * Behavior: Draws a text box. It blinks the text color when asked, draws the
 *   frame and a background, wraps the text into lines at blanks and line
 *   feeds, breaks a word that is wider than the box, and draws each visible
 *   line aligned left, centered or right. It stores the number of lines and
 *   the bottom of the text. For a scrolling box it decides whether the text is
 *   higher than the box, moves it by the scroll speed after a delay and starts
 *   again after the last line has left.
 * Evidence: func_089FB0 measures a piece of text, func_0F0F28 reads a button
 *   code, func_08A188, func_08B768 and func_08B058 draw a line at its left,
 *   right and center, func_08CD78 draws the background and func_08BD90
 *   restarts the scrolling. The names of the flag bits are known only from
 *   their use here.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x08BDC8, LEVEL_21.REL + 0x08BDC8; 21
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x08BDC8 */
typedef struct {
    int x;
    int y;
    int width;
    int height;
    short marginLeft;
    short marginRight;
    char *text;
    int scroll;
    unsigned int length;
    unsigned int flags;
    unsigned char lineGap;
    unsigned char lineCount;
    short bottom;
    unsigned int backColor;
    unsigned int blinkColor;
    int blinkPeriod;
    int blinkTimer;
    unsigned char blinkOn;
    unsigned char startCentered;
    char pad3A[2];
    int scrollDelay;
    int endDelay;
    int scrollSpeed;
    unsigned char resetScroll;
    unsigned char scrolling;
    char pad4A[2];
    int lastLineCount;
    unsigned char grown;
    unsigned char held;
} TextBox;

extern unsigned int *D_00150C4C;
extern struct {
    unsigned int value;
} D_00150A70;
extern unsigned char D_00150A74;
extern short D_00150A5C;

extern int func_088F48(TextBox *box);
extern int func_089060(TextBox *box);
extern void func_089970(void);
extern void func_0899F0(TextBox *box);
extern unsigned short func_089FB0(char *text, unsigned int length);
extern int func_08A0C0(char *text);
extern void func_08A188(short x, short y, char *text);
extern void func_08B058(short x, short y, char *text);
extern void func_08B768(short x, short y, char *text);
extern void func_08BD90(TextBox *box);
extern void func_08CD78(short x, short y, short right, short bottom, unsigned int color);
extern int func_0F0F28(char *text, int *used);

static __inline__ int IsBelowTop(int y, int gap)
{
    return y + gap > 0;
}

static __inline__ int IsAboveBottom(int y, int gap)
{
    return y - gap < 272;
}

void func_08BDC8(TextBox *box)
{
    unsigned int color = *D_00150C4C;
    short left;
    short right;
    short center;
    short room;
    short y;
    unsigned int position;

    D_00150A70.value = color;
    if (box->flags & 0x1000) {
        if (box->blinkTimer == 0 || --box->blinkTimer == 0) {
            box->blinkTimer = box->blinkPeriod;
            box->blinkOn ^= 1;
        }
        *D_00150C4C = box->blinkOn ? box->blinkColor : color;
    }
    if (!(box->flags & 0x20)) {
        func_0899F0(box);
        if (!(box->flags & 0x40)) {
            if (box->flags & 0x80)
                func_08CD78(box->x, box->y, box->width, box->height, box->backColor);
            else
                func_08CD78(box->x, box->y, box->width, box->height, 0x80000000);
        }
    }
    if (box->text == 0)
        return;
    D_00150A74 = 1;
    if (!(box->flags & 0x10))
        box->length = func_08A0C0(box->text);
    left = box->x + box->marginLeft;
    right = box->width - box->marginRight;
    room = right - left;
    room = room < 0 ? 16 : room;
    center = func_088F48(box);
    y = box->y;
    box->lineCount = 0;
    for (position = 0; position < box->length; position++) {
        int count = 0;
        short used = 0;
        int done = 0;
        int feed = 0;

        do {
            int wordEnd = 0;
            int wordLength = 0;
            int wordStart = position + count;
            int width;

            do {
                unsigned char c = box->text[position + count];

                if ((unsigned char)(c - 0x92) < 2 || (c ^ 0x90) == 0) {
                    count += 2;
                    wordLength += 2;
                } else if ((c ^ 0x95) == 0) {
                    int size = 0;

                    count++;
                    wordLength++;
                    func_0F0F28(&box->text[position + 1], &size);
                    count += size;
                    wordLength += size;
                } else {
                    char letter = c;

                    if (letter == '\n') {
                        count++;
                        wordLength++;
                        feed = 1;
                        wordEnd = 1;
                    } else if (letter == ' ') {
                        wordEnd = 1;
                        count++;
                        wordLength++;
                    } else if (letter == 0) {
                        wordEnd = 1;
                        done = 1;
                    } else {
                        wordLength++;
                        count++;
                    }
                }
            } while (!wordEnd);
            width = func_089FB0(&box->text[wordStart], wordLength);
            if (width > room) {
                int start = count - wordLength;
                int i = 0;
                unsigned int total;

                done = 1;
                total = used + func_089FB0(&box->text[wordStart], 1);
                while (total <= room) {
                    unsigned char c = box->text[wordStart + i];
    
                    if ((unsigned char)(c - 0x92) < 2 || (c ^ 0x90) == 0) {
                        i += 2;
                    } else if ((c ^ 0x95) == 0) {
                        int size = 0;

                        i++;
                        func_0F0F28(&box->text[position + 1], &size);
                        i += size;
                    } else {
                        char letter = c;

                        if (letter == '\n')
                            break;
                        if (letter == ' ')
                            i++;
                        else if (letter == 0)
                            break;
                        else
                            i++;
                    }
                    total += func_089FB0(&box->text[wordStart + i], 1);
                }
                count = start + i;
            } else if (feed) {
                done = 1;
                if (used + width > room)
                    count -= wordLength;
            } else if (used + width <= room) {
                used += width;
            } else {
                count -= wordLength;
                done = 1;
            }
        } while (!done);
        y += box->lineGap + 16;
        box->lineCount++;
        if (!(box->flags & 0x20)) {
            char last = box->text[position + count];
            int lineY;
            int align;

            box->text[position + count] = 0;
            align = (unsigned char)box->flags & 3;
            lineY = y + (box->scroll >> 4);
            if (IsBelowTop(lineY + 16, box->lineGap) && IsAboveBottom(lineY - 16, box->lineGap)) {
                switch (align) {
                case 1:
                    func_08A188(left, lineY, &box->text[position]);
                    break;
                case 0:
                    func_08B768(right, lineY, &box->text[position]);
                    break;
                case 3:
                    func_08B058(center, lineY, &box->text[position]);
                    break;
                default:
                    func_08A188(left, y + (box->scroll >> 4), &box->text[position]);
                    break;
                }
            }
            box->text[position + count] = last;
        }
        if (count > 0)
            count--;
        position += count;
    }
    if (!box->held && box->lastLineCount != box->lineCount) {
        box->lastLineCount = box->lineCount;
        box->grown = 1;
    }
    box->bottom = y + D_00150A5C + (box->scroll >> 4);
    if (!(box->flags & 0x20))
        func_089970();
    if (box->flags & 0xF00) {
        if (box->resetScroll && !(box->flags & 0x700)) {
            box->resetScroll = 0;
            if (box->startCentered)
                box->scroll = (func_089060(box) >> 1) << 3;
            else
                box->scroll = 0;
        }
        if (box->bottom >= box->height) {
            if (!(box->flags & 0x700)) {
                box->scrolling = 1;
            } else if (!box->held && (box->flags & 0x400)) {
                /* The scroll state is kept. */
            } else if (!box->held && (box->flags & 0x200)) {
                box->scroll -= box->bottom - box->height;
                box->scrolling = 0;
                box->grown = 0;
            } else {
                box->scrolling = !box->held && box->grown;
            }
        } else if (box->flags & 0x700) {
            box->scrolling = 0;
            box->grown = 0;
        }
        if (box->scrolling) {
            if (box->bottom >= box->y) {
                if (box->scrollDelay != 0 && !(box->flags & 0x100))
                    box->scrollDelay--;
                else if (box->flags & 0x400)
                    box->scroll -= box->scrollSpeed;
                else
                    box->scroll -= box->scrollSpeed;
            }
            if (box->bottom < box->y && !(box->flags & 0x700)) {
                if (box->endDelay != 0 && --box->endDelay == 0)
                    func_08BD90(box);
            }
        }
    }
    *D_00150C4C = color;
    D_00150A74 = 0;
}
