/* RAC5 role
 * Symbol: func_023320
 * Name: PlayMovie
 * Kind: inferred
 * Subsystem: Movie playback
 * Confidence: high
 * Behavior: Plays one movie file. It pauses the sounds, opens the file,
 *   prepares the projection matrices and clears both render targets, then
 *   loops until the last frame, an error or a stop request. Each frame is
 *   decoded in eight horizontal slices that are sent to video memory, and the
 *   overlay text and the subtitle are drawn on top while a fade can darken the
 *   picture. It returns 1 when the last frame was reached. The argument is not
 *   read.
 * Evidence: Imports BinkOpen, BinkDoFrame, BinkCopyToBufferRect and
 *   BinkNextFrame; func_024018 is the stop test, func_0C9FD0 returns the
 *   subtitle text for a frame number and D_001A1A64 holds the brightness that
 *   is lowered by D_001A1A68 while D_001A1A61 is set.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0233B0
 */

/* LEVEL_16.REL:0x0233B0 */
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

typedef struct { char pad[0x3C]; int language; } Settings;
extern Settings *D_001A1AB4;
extern Bink *D_001A1A90;
extern U8 D_001A1A61;
extern int D_001A1A64, D_001A1A68;
extern U32 D_001A1A98;
extern float D_001A1A6C;
extern signed char *D_001A1984;
extern char *D_001A1988;
extern struct { short x; char reserved[10]; short y; } D_001A19A0;
extern int D_001A19E0, D_001A19E4;
extern VideoFade D_001A19B0;
extern int D_001A1990[];
extern const char D_001C1A20[], D_001C1A30[], D_001A1A00[];
extern const char D_001C1A48[], D_001C1A60[];
extern DmaTag D_001DEBD0[];
extern DisplayBuffer db_dlist;
extern U8 g_bInFrame;
extern RenderTarget gRT_FrontBuffer, gRT_BackBuffer;
extern GifTag g_cntTag;

extern void SND_PauseSoundsImmediate__Fv(void);
extern void SND_ContinueSoundsImmediate__Fv(void);
extern void BinkSetMemory(void *(*allocate)(U32), void (*release)(void *));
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

extern void func_0C9FB8(void);
extern void *func_022F58(U32);
extern void func_022FF8(void *);
extern void func_090390(int, U32);
extern void func_090220(int);
extern void func_094B90(RenderTarget *, int);
extern void MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(int);
extern void StoreMatrix__Q34scee3Psp3GumP14ScePspFMatrix4(Matrix *);
extern void LoadMatrix__Q34scee3Psp3GumPC7MATRIX4(const Matrix *);
extern void UpdateMatrix__Q34scee3Psp3Gumv(void);
extern void func_0916C8(int);
extern void func_091370(int, int);
extern void func_091250(U8, U8, U32);
extern void func_090E90(void);
extern void func_094530(int, int, int, int, U32, U32);
extern void func_0906A8(U32);

extern void func_08F3E0(void);
extern void func_078BF8(void);
extern void func_019DE0();
extern void func_023110(Packet *, U32, U32, void *, U32, U32);
extern signed char *func_0C9FD0(int, int, U32, U8 *);
extern void func_09E7C0(void);
extern void func_097540(int, float *);
extern void func_0A1388(VideoFade *);
extern int func_0A1420(VideoFade *);
extern void func_097708(void);
extern void func_097AF0(void);
extern void func_097360(U32);
extern void func_097FB0(short, short, const char *);
extern int func_0CA410(signed char *);
extern int func_096D10(int *);
extern int func_096D40(int *);
extern int func_096D70(int *);
extern int func_096E28(int *);
extern void func_099AD0(TextWidget *, short, short, short, short, int);
extern void func_099BF0(TextWidget *);
extern void func_097728(void);
extern int func_024018(void);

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

    func_090220(0);
    BinkDoFrame(D_001A1A90);
    height = D_001A1A90->height >> 3;
    for (slice = 0; slice < 8; slice++) {
        int ready;

        WaitForGifDma();
        ready = 0;
        do {
            if (BinkCopyToBufferRect(D_001A1A90, (void *)((U32)pixels | 0x20000000U),
                                     D_001A1A90->width << 2, height, 0, 0, 0,
                                     height * slice, D_001A1A90->width, height, 0x80080003U) == 0) {
                Packet packet;
                DmaTag *start = (DmaTag *)((U32)D_001DEBD0 | 0x20000000U);
                packet.cursor = start;
                func_023110(&packet, gRT_BackBuffer.base >> 8, slice, pixels, D_001A1A90->width, height);
                EndChain(&packet);
                if ((U32)((char *)++packet.cursor - (char *)start) > 0x1000)
                    __assert(D_001C1A48, 0x26d, D_001C1A60);
                ready = 1;
                sceDmaSend(sceDmaGetChan(2), D_001DEBD0);
            }
        } while (!ready);
    }
}

static __inline__ U32 PackColor(U32 r, U32 g, U32 b, U32 a)
{
    return r | (g << 8 | a << 24) | b << 16;
}

int func_023320(void *handle)
{
    char filename[256];
    U32 soundtrack;
    int completed = 0;
    int was_in_frame;

    SND_PauseSoundsImmediate__Fv();
    func_0C9FB8();
    D_001A1A64 = 255;
    D_001A1A61 = 0;
    BinkSetMemory(func_022F58, func_022FF8);
    snprintf(filename, sizeof(filename), D_001C1A20, D_001C1A30, D_001A1A00);
    filename[255] = 0;
    switch (D_001A1AB4->language) {
    case 7: case 8: case 9: case 10: case 11: case 12:
        soundtrack = 0;
        break;
    default:
        soundtrack = D_001A1AB4->language;
    }
    BinkSetSoundTrack(1, &soundtrack);
    D_001A1A90 = BinkOpen(filename, 0x4000);
    if (!D_001A1A90)
        return 0;

    was_in_frame = g_bInFrame;
    if (was_in_frame)
        func_090390(1, 0xffffffffU);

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

        func_090220(1);
        list = db_dlist.list;
        func_094B90(&gRT_FrontBuffer, 0);
        MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(5);
        StoreMatrix__Q34scee3Psp3GumP14ScePspFMatrix4(&saved_matrix);
        LoadMatrix__Q34scee3Psp3GumPC7MATRIX4(&centered_matrix);
        UpdateMatrix__Q34scee3Psp3Gumv();
        func_0916C8(0);
        func_091370(0, 2);
        func_091250(1, 0, 5);
        dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(list, 0x44);
        EndTag(list);
        dlib_displist_direct_begin__FP13DLIB_DISPLIST(list);
        dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(
            list, (unsigned long)gRT_FrontBuffer.width << 16 |
                  (unsigned long)gRT_FrontBuffer.height << 48, 0x40);
        dlib_displist_direct_end__FP13DLIB_DISPLIST(list);
        func_094530(0, 0, (short)(gRT_FrontBuffer.width + 128),
                       (short)(gRT_FrontBuffer.height + 128), 0xff000000U, 0xffffffU);
        func_094B90(&gRT_BackBuffer, 0);
        dlib_displist_direct_begin__FP13DLIB_DISPLIST(list);
        dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(list, 0x0200000002000000UL, 0x40);
        dlib_displist_direct_end__FP13DLIB_DISPLIST(list);
        dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(list, 0x44);
        dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(list, 1, 1);
        LoadMatrix__Q34scee3Psp3GumPC7MATRIX4(&movie_matrix);
        UpdateMatrix__Q34scee3Psp3Gumv();
        func_090E90();
        func_090390(0, 0xffffffffU);

        pixels = func_022F58((D_001A1A90->width * D_001A1A90->height >> 1) + 0x80);
        if (!pixels)
            return 0;

        for (track = 0; track < 16; track++)
            BinkSetVolume(D_001A1A90, track, (int)(D_001A1A6C * 32768.0f));
        func_08F3E0();

        frame = 0;
        do {
            func_078BF8();
            func_019DE0();
            if (!BinkWait(D_001A1A90)) {
                signed char *current;
                DecodeFrame(pixels);
                frame++;
                subtitle_state[0] = 0;
                current = func_0C9FD0(D_001A19E4, D_001A19E0, frame, subtitle_state);
                if (current != D_001A1984)
                    D_001A1984 = current;
                WaitForGifDma();
                if (D_001A1988) {
                    int color;
                    func_09E7C0();
                    func_097540(3, 0);
                    func_0A1388(&D_001A19B0);
                    func_0A1420(&D_001A19B0);
                    func_097708();
                    func_097AF0();
                    color = func_0A1420(&D_001A19B0);
                    func_097360((U32)color << 24);
                    func_097FB0(D_001A19A0.x + 1, D_001A19A0.y + 1, D_001A1988);
                    func_097360(color);
                    func_097FB0(D_001A19A0.x, D_001A19A0.y, D_001A1988);
                    func_097360(0xffffffffU);
                }
                if (D_001A1984 && !func_0CA410(D_001A1984)) {
                    short x, y, width, height;
                    TextWidget *text = &widget;
                    U32 remaining;
                    int done = 0;
                    func_09E7C0();
                    func_097540(3, 0);
                    func_097708();
                    x = func_096D10(D_001A1990);
                    y = func_096D40(D_001A1990);
                    width = func_096D70(D_001A1990);
                    height = func_096E28(D_001A1990);
                    func_099AD0(text, x, y, width, height, 0x40602020);
                    widget.b39 = 0;
                    widget.text = (char *)D_001A1984;
                    widget.flags |= 0x823;
                    widget.b24 = 0;
                    remaining = D_001A1A98;
                    do {
                        func_099BF0(&widget);
                        if (widget.measured_extent < widget.y1)
                            done = 1;
                        else
                            widget.y0 -= 16;
                    } while (!done && remaining-- > 0);
                    widget.flags &= ~0x20U;
                    func_099BF0(&widget);
                    func_097728();
                }
                if (D_001A1A61)
                    D_001A1A64 -= D_001A1A68;
                if (D_001A1A64 < 0)
                    D_001A1A64 = 0;
                back_height = gRT_BackBuffer.height;
                gRT_BackBuffer.height = 448;
                func_0906A8(PackColor(D_001A1A64, D_001A1A64, D_001A1A64, 255));
                gRT_BackBuffer.height = back_height;
                if (frame < D_001A1A90->frames)
                    BinkNextFrame(D_001A1A90);
            }
        } while (!D_001A1A90->error && !func_024018() && frame != D_001A1A90->frames);

        if (!func_024018())
            completed = frame == D_001A1A90->frames;
        func_090220(1);
        last_list = db_dlist.list;
        LoadMatrix__Q34scee3Psp3GumPC7MATRIX4(&movie_matrix);
        UpdateMatrix__Q34scee3Psp3Gumv();
        func_090E90();
        func_094B90(&gRT_BackBuffer, 0);
        dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(last_list, 0x44);
        func_094530(0, -32, (short)(gRT_BackBuffer.width + 128),
                       (short)(gRT_BackBuffer.height + 128), 0xff000000U, 0xffffffU);
        func_0906A8(0xff000000U);
        if (was_in_frame)
            func_090220(0);
        if (!func_024018())
            D_001A1988 = 0;
        func_022FF8(pixels);
        sceSdRemote(1, 0x8010, 0xf81, 0);
        sceSdRemote(1, 0x8010, 0x1081, 0);
        SND_ContinueSoundsImmediate__Fv();
    }
    return completed;
}
