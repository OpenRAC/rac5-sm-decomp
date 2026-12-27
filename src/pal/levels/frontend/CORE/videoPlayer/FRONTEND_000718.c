/* RAC5 role
 * Symbol: func_000718
 * Name: PlayMovie
 * Kind: inferred
 * Subsystem: Movie playback
 * Confidence: high
 * Behavior: Plays one movie file. It pauses the sounds, selects track
 *   zero for languages 7 through 12 or the language ID otherwise, opens the file,
 *   prepares the projection matrices and clears both render targets, then
 *   loops until the last frame, an error or a stop request. Each frame is
 *   decoded in eight horizontal slices that are sent to video memory, and the
 *   overlay text and the subtitle are drawn on top while a fade can darken the
 *   picture. It returns 1 when the last frame was reached. The argument is not
 *   read.
 * Evidence: Imports BinkOpen, BinkDoFrame, BinkCopyToBufferRect and
 *   BinkNextFrame; func_001410 is the stop test, func_0149D0 returns the
 *   subtitle text for a frame number and D_00027DEC holds the brightness that
 *   is lowered by D_00027DF0 while D_00027DE9 is set. The level function
 *   LEVEL_01:0x025880 is the same player at another place.
 * Scope: SCES_550.19, FRONTEND.REL + 0x000718
 */

/* FRONTEND.REL:0x000718 */
typedef unsigned char U8;
typedef unsigned int U32;

typedef struct {
    U32 width, height, frames;
    U32 words_0c[4];
    U32 error;
} Bink;

typedef struct {
    union {
        float rows[4][4];
        float elements[16];
    } u;
} Matrix;

typedef struct {
    U32 base, flags;
    unsigned short width, height;
} RenderTarget;

typedef struct {
    U32 words[4];
} GifTag;

typedef struct DisplayList {
    U32 first;
    GifTag *write, *count_tag;
} DisplayList;

typedef struct {
    char reserved[0x54];
    DisplayList *list;
} DisplayBuffer;

typedef struct {
    int x0, y0, x1, y1;
    short width, height;
    char *text;
    int offset, style;
    U32 flags;
    char b24;
    char pad25;
    short measured_extent;
    int i28, i2c, i30;
    char pad34[5];
    char b39;
    char pad3a[10];
    int i44;
    char pad48;
    char b49;
    char pad4a[2];
    int i4c, i50;
} TextWidget;

typedef struct {
    unsigned short qwc;
    U8 pad_02, id;
    U32 address;
    int pad_08[2];
} DmaTag;

typedef struct {
    DmaTag *cursor;
} Packet;

typedef struct VideoFade VideoFade;
typedef struct DmaChannel DmaChannel;

extern Bink *D_00027E18;
extern U8 D_00027DE9;
extern int D_00027DEC, D_00027DF0;
extern U32 D_00027E20;
extern float D_00027DF4;
extern signed char *D_00027D0C;
extern char *D_00027D10;
extern struct { short x; char reserved[10]; short y; } D_00027D28;
extern int D_00027D68, D_00027D6C;
extern VideoFade D_00027D38;
extern int D_00027D18[];
extern const char D_00106920[], D_00106930[], D_00027D88[];
extern const char D_00106940[], D_00106958[];
extern DmaTag D_0010A990[];
extern DisplayBuffer db_dlist;
extern U8 g_bInFrame;
extern RenderTarget gRT_FrontBuffer, gRT_BackBuffer;
extern GifTag g_cntTag;

extern void SND_PauseSoundsImmediate__Fv(void);
extern void SND_ContinueSoundsImmediate__Fv(void);
extern void BinkSetMemory(void *(*allocate)(U32), void (*release)(void *));
typedef struct {
    char pad00[0x3C];
    int language;
} Settings;
extern Settings *D_00027E9C;
extern void BinkSetSoundTrack(U32 count, U32 *tracks);
extern Bink *BinkOpen(const char *, U32);
extern void BinkSetVolume(Bink *, U32, int);
extern int BinkWait(Bink *);
extern int BinkDoFrame(Bink *);
extern int BinkCopyToBufferRect(Bink *, void *, int, U32, U32, U32, U32, U32, U32, U32, U32);
extern void BinkNextFrame(Bink *);
extern int snprintf(char *, U32, const char *, ...);
extern void __assert(const char *, int, const char *);
extern DmaChannel *sceDmaGetChan(int);
extern int sceDmaSend(DmaChannel *, void *);
extern int sceSdRemote(int, ...);

extern void dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(DisplayList *, unsigned long);
extern void dlib_displist_direct_begin__FP13DLIB_DISPLIST(DisplayList *);
extern void dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(DisplayList *, unsigned long, unsigned long);
extern void dlib_displist_direct_end__FP13DLIB_DISPLIST(DisplayList *);
extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(DisplayList *, U8, U8);

extern void func_0149B8(void);
extern void *func_000350(U32);
extern void func_0003F0(void *);
extern void func_006850(int, U32);
extern void func_0066E0(int);
extern void func_00A650(RenderTarget *, int);
extern void func_006120(int);
extern void func_0062A0(Matrix *);
extern void func_006200(const Matrix *);
extern void func_006320(void);
extern void func_007830(int);
extern void func_0074D8(int, int);
extern void func_0073B8(U8, U8, U32);
extern void func_006FA8(void);
extern void func_00A150(int, int, int, int, U32, U32);
extern void func_006B68(U32);

extern void func_004EC8(void);
extern void func_002250();
extern void func_000508(Packet *, U32, U32, void *, U32, U32);
extern signed char *func_0149D0(int, int, U32, U8 *);
extern void func_0116C8(void);
extern void func_00BAD0(int, float *);
extern void func_011F40(VideoFade *);
extern int func_011FD8(VideoFade *);
extern void func_00BC68(void);
extern void func_00C050(void);
extern void func_00B8F0(U32);
extern void func_00C510(short, short, const char *);
extern int func_014E10(signed char *);
extern int func_00B5E0(int *);
extern int func_00B610(int *);
extern int func_00B640(int *);
extern int func_00B658(int *);
extern void func_00DC30(TextWidget *, short, short, short, short, int);
extern void func_00DD40(TextWidget *);
extern void func_00BC88(void);
extern int func_001410(void);

static __inline__ void WaitForGifDma(void)
{
    while (*(volatile U32 *)0x1000a000 & 0x100)
        ;
}

static __inline__ void EndTag(DisplayList *list)
{
    GifTag *tag;

    *list->count_tag = g_cntTag;
    tag = list->write;
    tag->words[0] = 0;
    tag->words[1] = 0;
    tag->words[2] = 0;
    tag->words[3] = 0x13000000;
    list->write++;
    *(unsigned short *)list->count_tag = 1;
    list->count_tag = list->write;
    list->write++;
}

static __inline__ void EndChain(Packet *packet)
{
    packet->cursor->id = 0x70;
    packet->cursor->address = 0;
    packet->cursor->qwc = 0;
}

static __inline__ void DecodeFrame(void *pixels)
{
    U32 height, slice;

    func_0066E0(0);
    BinkDoFrame(D_00027E18);
    height = D_00027E18->height >> 3;
    for (slice = 0; slice < 8; slice++) {
        int ready;

        WaitForGifDma();
        ready = 0;
        do {
            if (BinkCopyToBufferRect(D_00027E18, (void *)((U32)pixels | 0x20000000U),
                                     D_00027E18->width << 2, height, 0, 0, 0,
                                     height * slice, D_00027E18->width, height, 0x80080003U) == 0) {
                Packet packet;
                DmaTag *start = (DmaTag *)((U32)D_0010A990 | 0x20000000U);
                packet.cursor = start;
                func_000508(&packet, gRT_BackBuffer.base >> 8, slice, pixels, D_00027E18->width, height);
                EndChain(&packet);
                if ((U32)((char *)++packet.cursor - (char *)start) > 0x1000)
                    __assert(D_00106940, 0x26d, D_00106958);
                ready = 1;
                sceDmaSend(sceDmaGetChan(2), D_0010A990);
            }
        } while (!ready);
    }
}

static __inline__ U32 PackColor(U32 r, U32 g, U32 b, U32 a)
{
    return r | (g << 8 | a << 24) | b << 16;
}

int func_000718(void *handle)
{
    char filename[256];
    U32 audio;
    int completed = 0;
    int was_in_frame;

    SND_PauseSoundsImmediate__Fv();
    func_0149B8();
    D_00027DEC = 255;
    D_00027DE9 = 0;
    BinkSetMemory(func_000350, func_0003F0);
    snprintf(filename, sizeof(filename), D_00106920, D_00106930, D_00027D88);
    filename[255] = 0;
    switch (D_00027E9C->language) {
    case 7: case 8: case 9: case 10: case 11: case 12:
        audio = 0;
        break;
    default:
        audio = D_00027E9C->language;
    }
    BinkSetSoundTrack(1, &audio);
    D_00027E18 = BinkOpen(filename, 0);
    if (!D_00027E18)
        return 0;

    was_in_frame = g_bInFrame;
    if (was_in_frame)
        func_006850(1, 0xffffffffU);

    {
        Matrix movie_matrix = {{{
            {1.0f, 0.0f, 0.0f, 0.0f},
            {0.0f, 1.0f, 0.0f, 0.0f},
            {0.0f, 0.0f, 1.0f, 0.0f},
            {1792.0f, 1840.0f, 0.0f, 1.0f}
        }}};
        Matrix centered_matrix = {{{
            {1.0f, 0.0f, 0.0f, 0.0f},
            {0.0f, 1.0f, 0.0f, 0.0f},
            {0.0f, 0.0f, 1.0f, 0.0f},
            {2048.0f - (gRT_FrontBuffer.width >> 1), 2048 - (gRT_FrontBuffer.height >> 1), 0.0f, 1.0f}
        }}};
        U32 frame;
        DisplayList *list;
        DisplayList *last_list;
        U32 track;
        void *pixels;
        unsigned short back_height;
        Matrix saved_matrix;
        U8 subtitle_state[16];
        TextWidget widget;

        func_0066E0(1);
        list = db_dlist.list;
        func_00A650(&gRT_FrontBuffer, 0);
        func_006120(5);
        func_0062A0(&saved_matrix);
        func_006200(&centered_matrix);
        func_006320();
        func_007830(0);
        func_0074D8(0, 2);
        func_0073B8(1, 0, 5);
        dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(list, 0x44);
        EndTag(list);
        dlib_displist_direct_begin__FP13DLIB_DISPLIST(list);
        dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(
            list, (unsigned long)gRT_FrontBuffer.width << 16 |
                  (unsigned long)gRT_FrontBuffer.height << 48, 0x40);
        dlib_displist_direct_end__FP13DLIB_DISPLIST(list);
        func_00A150(0, 0, (short)(gRT_FrontBuffer.width + 128),
                       (short)(gRT_FrontBuffer.height + 128), 0xff000000U, 0xffffffU);
        func_00A650(&gRT_BackBuffer, 0);
        dlib_displist_direct_begin__FP13DLIB_DISPLIST(list);
        dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(list, 0x0200000002000000UL, 0x40);
        dlib_displist_direct_end__FP13DLIB_DISPLIST(list);
        dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(list, 0x44);
        dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(list, 1, 1);
        func_006200(&movie_matrix);
        func_006320();
        func_006FA8();
        func_006850(0, 0xffffffffU);

        pixels = func_000350((D_00027E18->width * D_00027E18->height >> 1) + 0x80);
        if (!pixels)
            return 0;

        for (track = 0; track < 16; track++)
            BinkSetVolume(D_00027E18, track, (int)(D_00027DF4 * 32768.0f));

        frame = 0;
        do {
            func_004EC8();
            func_002250();
            if (!BinkWait(D_00027E18)) {
                signed char *current;
                DecodeFrame(pixels);
                frame++;
                subtitle_state[0] = 0;
                current = func_0149D0(D_00027D6C, D_00027D68, frame, subtitle_state);
                if (current != D_00027D0C)
                    D_00027D0C = current;
                WaitForGifDma();
                if (D_00027D10) {
                    int color;
                    func_0116C8();
                    func_00BAD0(3, 0);
                    func_011F40(&D_00027D38);
                    func_011FD8(&D_00027D38);
                    func_00BC68();
                    func_00C050();
                    color = func_011FD8(&D_00027D38);
                    func_00B8F0((U32)color << 24);
                    func_00C510(D_00027D28.x + 1, D_00027D28.y + 1, D_00027D10);
                    func_00B8F0(color);
                    func_00C510(D_00027D28.x, D_00027D28.y, D_00027D10);
                    func_00B8F0(0xffffffffU);
                }
                if (D_00027D0C && !func_014E10(D_00027D0C)) {
                    short x, y, width, height;
                    TextWidget *text = &widget;
                    U32 remaining;
                    int done = 0;
                    func_0116C8();
                    func_00BAD0(3, 0);
                    func_00BC68();
                    x = func_00B5E0(D_00027D18);
                    y = func_00B610(D_00027D18);
                    width = func_00B640(D_00027D18);
                    height = func_00B658(D_00027D18);
                    func_00DC30(text, x, y, width, height, 0x40602020);
                    widget.b39 = 0;
                    widget.text = (char *)D_00027D0C;
                    widget.flags |= 0x823;
                    widget.b24 = 0;
                    remaining = D_00027E20;
                    do {
                        func_00DD40(&widget);
                        if (widget.measured_extent < widget.y1)
                            done = 1;
                        else
                            widget.y0 -= 16;
                    } while (!done && remaining-- > 0);
                    widget.flags &= ~0x20U;
                    func_00DD40(&widget);
                    func_00BC88();
                }
                if (D_00027DE9)
                    D_00027DEC -= D_00027DF0;
                if (D_00027DEC < 0)
                    D_00027DEC = 0;
                back_height = gRT_BackBuffer.height;
                gRT_BackBuffer.height = 448;
                func_006B68(PackColor(D_00027DEC, D_00027DEC, D_00027DEC, 255));
                gRT_BackBuffer.height = back_height;
                if (frame < D_00027E18->frames)
                    BinkNextFrame(D_00027E18);
            }
        } while (!D_00027E18->error && !func_001410() && frame != D_00027E18->frames);

        if (!func_001410())
            completed = frame == D_00027E18->frames;
        func_0066E0(1);
        last_list = db_dlist.list;
        func_006200(&movie_matrix);
        func_006320();
        func_006FA8();
        func_00A650(&gRT_BackBuffer, 0);
        dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(last_list, 0x44);
        func_00A150(0, -32, (short)(gRT_BackBuffer.width + 128),
                       (short)(gRT_BackBuffer.height + 128), 0xff000000U, 0xffffffU);
        func_006B68(0xff000000U);
        if (was_in_frame)
            func_0066E0(0);
        if (!func_001410())
            D_00027D10 = 0;
        func_0003F0(pixels);
        sceSdRemote(1, 0x8010, 0xf81, 0);
        sceSdRemote(1, 0x8010, 0x1081, 0);
        SND_ContinueSoundsImmediate__Fv();
    }
    return completed;
}
