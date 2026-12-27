/* RAC5 role
 * Symbol: func_15A2F0
 * Name: OpenLevelMusic
 * Kind: descriptive
 * Subsystem: Audio / Streaming
 * Confidence: high
 * Behavior: When streaming is enabled, opens a track named with a two-digit level and a
 *   letter starting at A. Otherwise stops the previous stream. On success sets a
 *   counter to 25 and rebases an optional link.
 * Evidence: The LevelMusic callback substitutes the current level for -1. D_001D5080
 *   supplies the format and a null SND_AtracOpen handle returns failure.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x15B608
 */
extern int sprintf(char *dst, const char *fmt, ...);
extern int SND_AtracOpen(const char *name) __asm__("SND_AtracOpen__FPCc");
extern void func_15A5A0(void);
extern unsigned char D_001A419C;
extern int D_001B48A4;
extern int D_001BDD60[];
extern int D_001D04A0;
extern char D_001D5080[];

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

int func_15A2F0(struct Obj_18CFE0 *a0)
{
    struct Stream_18CFE0 *s = a0->stream;
    struct Rec_18CFE0 *r = a0->rec;
    char buf[0x100];
    char *fmt;
    int v;
    int h;

    s->failed = 0;
    if (D_001A419C != 0) {
        s->opened = 0;
        fmt = D_001D5080;
        v = r->w_10;
        if (v == -1) {
            v = D_001D04A0;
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
        func_15A5A0();
    }
    D_001BDD60[0] = 0x19;
    if (r->w_04 != 0) {
        r->w_04 = D_001B48A4 + r->w_04;
    }
    return 1;
}
