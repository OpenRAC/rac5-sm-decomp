/* RAC5 role
 * Symbol: func_0E0198
 * Name: GetSubtitleText
 * Kind: inferred
 * Subsystem: Text / Subtitles
 * Confidence: medium
 * Behavior: Returns the text to show for a line of a section at a given
 *   time, or null when nothing is due. func_0E0000 finds the record; a flag
 *   from func_0E00A8 makes the whole text go to one 256-byte buffer. Otherwise
 *   the text is shown for its length times D_0021FCBC, at least 90 time units,
 *   and texts longer than 80 characters are cut at a sentence end, a comma or
 *   a space so that the piece matching the elapsed time is returned from one
 *   of four rotating 128-byte buffers. The optional output byte tells whether
 *   the whole text was returned.
 * Evidence: func_13E930 turns the record key into a string, and the split
 *   tests look for a period followed by a space, an exclamation mark, a comma
 *   and a space. That the texts are subtitles is inferred from the timing
 *   rule.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0E0198; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0E0198 */
typedef unsigned int u32;

typedef struct {
    u32 key;
    u32 start;
} Subtitle;

typedef struct {
    char pad00[0xC];
    int enabled;
} Settings;

typedef struct {
    int count;
    int pad04[2];
    int *first;
} SubtitleTable;

extern Settings *D_0020D12C;
extern float D_0021FCBC;
extern unsigned char D_0021FCC0;
extern Subtitle *D_0021FCC4;
extern signed char D_0021FCC8;
extern u32 D_0021FCCC;
extern u32 D_0021FCD0;
extern char D_003479F0[4][128];
extern char D_00347BF0[];
extern SubtitleTable D_00347E00;

extern u32 func_204438(float);
extern Subtitle *func_0E0000(int section, int line, u32 time);
extern int func_0E00A8(int section, int line, u32 time);
extern char *func_13E930(int key);
extern char *func_0AD860(char *out, const char *text, u32 size);
extern u32 strlen(const char *);

static __inline__ u32 GetDuration(const char *text)
{
    if (text != 0)
        return (int)((float)strlen(text) * D_0021FCBC);
    return 0;
}

static __inline__ char *StorePiece(const char *text, u32 size)
{
    func_0AD860(D_003479F0[D_0021FCC8], text, size);
    return D_003479F0[D_0021FCC8];
}

char *func_0E0198(int section, int line, u32 time, unsigned char *whole)
{
    int index;
    Subtitle *subtitle;

    time = func_204438((float)time * 30.0f / 30.0f);
    index = line;
    if (D_0020D12C->enabled == 0)
        return 0;
    if (section >= D_00347E00.count - 1)
        return 0;
    line += D_00347E00.first[section];
    if (line >= D_00347E00.first[section + 1])
        return 0;
    subtitle = func_0E0000(section, index, time);
    if (subtitle != 0) {
        if (D_0021FCC4 != subtitle) {
            D_0021FCC0 = func_0E00A8(section, index, time);
            D_0021FCC4 = subtitle;
        }
        if (D_0021FCC0 != 0) {
            func_0AD860(D_00347BF0, func_13E930(subtitle->key), 0x100);
            if (whole != 0)
                *whole = 1;
            return D_00347BF0;
        } else {
            char *text = func_13E930(subtitle->key);
            u32 length = strlen(text);
            u32 duration = GetDuration(text);

            if (duration < 90)
                duration = 90;
            if (time - subtitle->start < duration) {
                u32 start = 0;
                u32 end = length;

                if (end > 80) {
                    u32 begin = 0;
                    u32 sentence = 0;
                    u32 comma = 0;
                    u32 space = 0;
                    u32 stop;
                    u32 before;
                    u32 i;
                    u32 column = 0;

                    for (i = 0; i < length; column++, i++) {
                        if (text[i] == '.' && text[i + 1] == ' ')
                            sentence = i;
                        else if (text[i] == '!')
                            sentence = i;
                        else if (text[i] == ',')
                            comma = i;
                        else if (text[i] == ' ')
                            space = i;
                        if (column - begin >= 80) {
                            u32 cut;

                            if (sentence >= 16)
                                cut = sentence;
                            else if (comma >= 16)
                                cut = comma;
                            else
                                cut = space;
                            if (cut > begin) {
                                if (func_204438(D_0021FCBC * (float)cut) > time - subtitle->start) {
                                    stop = cut + 1;
                                    goto found;
                                }
                                begin = cut + 1;
                                sentence = 0;
                                comma = 0;
                                space = 0;
                            }
                        }
                    }
                    stop = length;
                found:
                    start = begin;
                    end = stop;
                    before = start - 1;
                    text = StorePiece(text + start, end - before);
                } else {
                    text = StorePiece(text, end + 1);
                }
                D_0021FCC8 = (D_0021FCC8 + 1) & 3;
                if (start != D_0021FCCC || end != D_0021FCD0) {
                    D_0021FCCC = start;
                    D_0021FCD0 = end;
                }
                if (whole != 0)
                    *whole = 0;
                return text;
            }
        }
    }
    if (whole != 0)
        *whole = 0;
    return 0;
}
