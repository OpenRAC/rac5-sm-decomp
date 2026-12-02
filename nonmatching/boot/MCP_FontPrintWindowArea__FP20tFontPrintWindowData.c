/* USA boot 0x01E68058. Measure wrapped lines and optionally draw them.
 * gnu-ee-trial with pinned. 1024/1056 linked bytes.
 * First differing word at +0x4. Recover the short line coordinates and font-length loop lifetimes before changing the graphics calls.
 */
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

extern unsigned short D_01EDDB04;
extern void MCP_DrawRectangleSimpleArea__FssssUi(short, short, short, short, unsigned int);
extern int MCP_FontStringLength__FPCc(const char *);
extern int GetCenterX__17HUD_BoundingBox16(HUD_BoundingBox16 *);
extern int MCP_FontStringPixelLength__FPCcUi(const char *, unsigned int);
extern int MCPFONT_FontStringPixelLength__FPCc(const char *);
extern void MCPFONT_FontPrintCenterScaled__FssPCcff(short, short, const char *, float, float);

void MCP_FontPrintWindowArea__FP20tFontPrintWindowData(FontPrintWindowData *window)
{
    short width;
    short y;
    unsigned int line_start = 0;

    if (!(window->flags & 0x40)) {
        if (window->flags & 0x80) {
            MCP_DrawRectangleSimpleArea__FssssUi(window->bounds.left, window->bounds.top,
                window->bounds.right, window->bounds.bottom, window->background_color);
        } else {
            MCP_DrawRectangleSimpleArea__FssssUi(window->bounds.left, window->bounds.top,
                window->bounds.right, window->bounds.bottom, 0x80000000U);
        }
    }
    if (!window->text)
        return;

    if (!(window->flags & 0x10))
        window->text_length = MCP_FontStringLength__FPCc(window->text);
    width = (short)(window->bounds.right - window->right_margin)
          - (short)(window->bounds.left + window->left_margin);
    if (width < 0)
        width = 16;
    GetCenterX__17HUD_BoundingBox16(&window->bounds);
    y = window->bounds.top;
    window->line_count = 0;

    while (line_start < window->text_length) {
        int length = 0;
        int line_width = 0;
        int line_done = 0;
        int newline = 0;
        int word_start;
        int word_length;
        int word_width;

        do {
            int word_done = 0;
            word_length = 0;
            word_start = line_start + length;
            do {
                signed char c = window->text[line_start + length];
                if (c == -0x70) {
                    length += 2;
                    ++word_length;
                } else if (c == '\n') {
                    ++length;
                    ++word_length;
                    newline = 1;
                    word_done = 1;
                } else if (c == ' ') {
                    ++length;
                    ++word_length;
                    word_done = 1;
                } else if (!c) {
                    word_done = 1;
                    line_done = 1;
                } else {
                    ++length;
                    ++word_length;
                }
            } while (!word_done);

            word_width = MCP_FontStringPixelLength__FPCcUi(window->text + word_start, word_length);
            if (word_width > width) {
                unsigned int partial = line_width + MCP_FontStringPixelLength__FPCcUi(window->text + word_start, 1);
                int chars = 0;
                while (partial <= (unsigned int)width) {
                    ++chars;
                    partial += MCP_FontStringPixelLength__FPCcUi(window->text + word_start + chars, 1);
                }
                length += chars - word_length;
                line_done = 1;
            } else if (newline || line_width + word_width > width) {
                if (line_width + word_width > width)
                    length -= word_length;
                line_done = 1;
            } else {
                line_width = (short)(line_width + word_width);
            }
        } while (!line_done);

        y += window->line_extra_height + 16;
        ++window->line_count;
        if (!(window->flags & 0x20)) {
            unsigned int line_end = line_start + length;
            char saved = window->text[line_end];
            int draw_y = y + (window->vertical_offset >> 4);
            window->text[line_end] = 0;
            if (draw_y + 16 + window->line_extra_height > 0 &&
                draw_y - 16 - window->line_extra_height < 272) {
                short pixel_width = (short)(float)MCPFONT_FontStringPixelLength__FPCc(window->text + line_start);
                short draw_x = (short)(float)(window->bounds.left + pixel_width / 2 + 15);
                MCPFONT_FontPrintCenterScaled__FssPCcff(draw_x, draw_y, window->text + line_start, 1.0f, 1.0f);
            }
            window->text[line_end] = saved;
        }

        if (length > 0)
            --length;
        line_start += length + 1;
    }

    if (!window->suppress_line_count_update && window->previous_line_count != window->line_count) {
        window->previous_line_count = window->line_count;
        window->line_count_changed = 1;
    }
    window->end_y = y + D_01EDDB04 + (window->vertical_offset >> 4);
}
