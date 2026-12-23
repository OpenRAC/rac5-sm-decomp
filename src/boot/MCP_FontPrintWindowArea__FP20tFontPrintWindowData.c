/* RAC5 role
 * Symbol: MCP_FontPrintWindowArea__FP20tFontPrintWindowData
 * Name: MCP_FontPrintWindowArea
 * Kind: recovered
 * Subsystem: Memory card screen / Fonts
 * Confidence: high
 * Behavior: Prints the text of a window. It fills the window background when
 *   wanted, breaks the text into lines that fit between the margins, with
 *   words that are too long cut at the right margin, and draws each visible
 *   line centered. It counts the lines, notes when the count differs from the
 *   previous one, and records the vertical end position.
 * Evidence: The boot symbol table names this address and every callee:
 *   MCP_DrawRectangleSimpleArea, MCP_FontStringPixelLength and
 *   MCPFONT_FontPrintCenterScaled. The result of
 *   GetCenterX__17HUD_BoundingBox16 is stored in a stack slot that the program
 *   never loads; the limit applied to it in the source is inferred and its
 *   result is not read.
 * Scope: SCUS_976.15, BOOT 0x01E68058, one placement
 */

/* USA boot 0x01E68058, 1056 bytes. */
typedef struct {
    int left;
    int top;
    int right;
    int bottom;
} HUD_BoundingBox16;

typedef struct {
    HUD_BoundingBox16 bounds;
    short left_margin;
    short right_margin;
    char *text;
    int vertical_offset;
    unsigned int text_length;
    unsigned int flags;
    unsigned char line_extra_height;
    unsigned char line_count;
    short end_y;
    unsigned int background_color;
    char unknown_2c[0x20];
    int previous_line_count;
    unsigned char line_count_changed;
    unsigned char suppress_line_count_update;
} FontPrintWindowData;

extern int D_01EDDB04;
extern void MCP_DrawRectangleSimpleArea__FssssUi(short, short, short, short, unsigned int);
extern int MCP_FontStringLength__FPCc(const char *);
extern int GetCenterX__17HUD_BoundingBox16(HUD_BoundingBox16 *);
extern int MCP_FontStringPixelLength__FPCcUi(const char *, unsigned int);
extern int MCPFONT_FontStringPixelLength__FPCc(const char *);
extern void MCPFONT_FontPrintCenterScaled__FssPCcff(short, short, const char *, float, float);

void MCP_FontPrintWindowArea__FP20tFontPrintWindowData(FontPrintWindowData *window)
{
    unsigned int start;
    short left;
    short right;
    short width;
    short center;
    short y;

    if (!(window->flags & 0x40)) {
        if (window->flags & 0x80)
            MCP_DrawRectangleSimpleArea__FssssUi(window->bounds.left, window->bounds.top, window->bounds.right,
                                                 window->bounds.bottom, window->background_color);
        else
            MCP_DrawRectangleSimpleArea__FssssUi(window->bounds.left, window->bounds.top, window->bounds.right,
                                                 window->bounds.bottom, 0x80000000);
    }
    if (!window->text)
        return;
    if (!(window->flags & 0x10))
        window->text_length = MCP_FontStringLength__FPCc(window->text);
    start = 0;
    left = window->bounds.left + window->left_margin;
    right = window->bounds.right - window->right_margin;
    width = right - left;
    width = width < 0 ? 16 : width;
    center = GetCenterX__17HUD_BoundingBox16(&window->bounds);
    y = window->bounds.top;
    window->line_count = 0;

    while (start < window->text_length) {
        int newline = 0;
        int length = 0;
        int line_width = 0;
        int line_done = 0;
        char saved;

        do {
            int word_done = 0;
            int word_length = 0;
            int word_start = start + length;
            int word_width;

            do {
                char c = window->text[start + length];

                if (c == (char)0x90) {
                    length += 2;
                    word_length++;
                } else if (c == '\n') {
                    length++;
                    newline = 1;
                    word_done = 1;
                    word_length++;
                } else if (c == ' ') {
                    word_done = 1;
                    length++;
                    word_length++;
                } else if (c == 0) {
                    word_done = 1;
                    line_done = 1;
                } else {
                    word_length++;
                    length++;
                }
            } while (!word_done);

            word_width = MCP_FontStringPixelLength__FPCcUi(&window->text[word_start], word_length);
            if (word_width > width) {
                int before = length - word_length;
                int count = 0;
                unsigned int total;

                line_done = 1;
                total = line_width + MCP_FontStringPixelLength__FPCcUi(&window->text[word_start], 1);
                while (total <= width) {
                    count++;
                    total += MCP_FontStringPixelLength__FPCcUi(&window->text[word_start + count], 1);
                }
                length = before + count;
            } else if (newline) {
                line_done = 1;
                if (line_width + word_width > width)
                    length -= word_length;
            } else if (line_width + word_width <= width) {
                line_width = (short)(line_width + word_width);
            } else {
                length -= word_length;
                line_done = 1;
            }
        } while (!line_done);

        y += window->line_extra_height + 16;
        window->line_count++;
        if (!(window->flags & 0x20)) {
            int line_y;
            int bottom;

            saved = window->text[start + length];
            window->text[start + length] = 0;
            line_y = y + (window->vertical_offset >> 4);
            bottom = line_y + 16;
            if (bottom + window->line_extra_height > 0) {
                int top = line_y - 16;

                if (top - window->line_extra_height < 272) {
                    float pixels = MCPFONT_FontStringPixelLength__FPCc(&window->text[start]);
                    float x = (short)pixels / 2 + window->bounds.left + 15;

                    MCPFONT_FontPrintCenterScaled__FssPCcff(x, y + (window->vertical_offset >> 4), &window->text[start], 1.0f, 1.0f);
                }
            }
            window->text[start + length] = saved;
        }

        if (length > 0)
            length--;
        start += length;
        start++;
    }

    /* Nothing reads the center. The program still calls GetCenterX__17HUD_BoundingBox16 at 0x01E68144, narrows
     * the result to a short (sll at 0x01E6814C, sra at 0x01E68154) and stores it at 0(sp) (sw at 0x01E68158);
     * no instruction loads that slot. The store shows a use behind the loop. This limit is inferred. */
    center = center < 0 ? 0 : center; /* FAKEMATCH: nobody reads the center after this limit; it only accounts for the store of the value, which shows a use but not its form; without it the code is 16 bytes shorter */
    if (!window->suppress_line_count_update && window->previous_line_count != window->line_count) {
        window->previous_line_count = window->line_count;
        window->line_count_changed = 1;
    }
    window->end_y = D_01EDDB04 + y + (window->vertical_offset >> 4);
}
