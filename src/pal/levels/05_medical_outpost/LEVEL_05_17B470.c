/* RAC5 role
 * Symbol: func_17B470
 * Name: OpenLevelMusic
 * Kind: descriptive
 * Subsystem: Audio / Streaming
 * Confidence: high
 * Behavior: When streaming is enabled, opens a track named with a two-digit level and a
 *   letter starting at A. Otherwise stops the previous stream. On success sets a
 *   counter to 25 and rebases an optional link.
 * Evidence: The LevelMusic callback substitutes the current level for -1. D_002102E0
 *   supplies the format and a null SND_AtracOpen handle returns failure.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x17C8C8
 */
extern int sprintf(char *dst, const char *fmt, ...);
extern int SND_AtracOpen(const char *name) __asm__("SND_AtracOpen__FPCc");
extern void func_17B720(void);
extern unsigned char D_001E54EC;
extern int D_001F5E14;
extern int D_001F7640[];
extern int D_002096F0;
extern char D_002102E0[];

struct Stream_18CFE0 {
    int w_00;
    int w_04;
    char pad_08[4];
    char opened;
    char failed;
};

struct Rec_18CFE0 {
    char slot;
    char pad_01[3];
    int w_04;
    char pad_08[8];
    int w_10;
};

struct Obj_18CFE0 {
    char pad_00[0x54];
    struct Rec_18CFE0 *rec;
    struct Stream_18CFE0 *stream;
};

int func_17B470(struct Obj_18CFE0 *a0)
{
    struct Stream_18CFE0 *s = a0->stream;
    struct Rec_18CFE0 *r = a0->rec;
    char buf[0x100];
    char *fmt;
    int v;
    int h;

    s->failed = 0;
    if (D_001E54EC != 0) {
        s->opened = 0;
        fmt = D_002102E0;
        v = r->w_10;
        if (v == -1) {
            v = D_002096F0;
        }
        sprintf(buf, fmt, v, (char)(r->slot + 0x41));
        h = SND_AtracOpen(buf);
        s->w_00 = 0;
        s->w_04 = h;
        if (h == 0) {
            s->opened = 1;
            return 0;
        }
    } else {
        func_17B720();
    }
    D_001F7640[0] = 0x19;
    if (r->w_04 != 0) {
        r->w_04 = D_001F5E14 + r->w_04;
    }
    return 1;
}
