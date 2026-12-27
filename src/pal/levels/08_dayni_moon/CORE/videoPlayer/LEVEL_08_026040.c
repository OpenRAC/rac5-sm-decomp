/* RAC5 role
 * Symbol: func_026040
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
 *   BinkNextFrame; func_026D38 is the stop test, func_0E58A8 returns the
 *   subtitle text for a frame number and D_0023CADC holds the brightness that
 *   is lowered by D_0023CAE0 while D_0023CAD9 is set.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x026100
 */

/* LEVEL_08.REL:0x026100 */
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
extern Settings *D_0023CB2C;
extern Bink *D_0023CB08;
extern U8 D_0023CAD9;
extern int D_0023CADC, D_0023CAE0;
extern U32 D_0023CB10;
extern float D_0023CAE4;
extern signed char *D_0023C9FC;
extern char *D_0023CA00;
extern struct { short x; char reserved[10]; short y; } D_0023CA18;
extern int D_0023CA58, D_0023CA5C;
extern VideoFade D_0023CA28;
extern int D_0023CA08[];
extern const char D_002566C0[], D_002566D0[], D_0023CA78[];
extern const char D_002566E8[], D_00256700[];
extern DmaTag D_0027F150[];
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

extern void func_0E5890(void);
extern void *func_025BF0(U32);
extern void func_025C90(void *);
extern void func_0ABA28(int, U32);
extern void func_0AB8B8(int);
extern void func_0B0348(RenderTarget *, int);
extern void MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(int);
extern void StoreMatrix__Q34scee3Psp3GumP14ScePspFMatrix4(Matrix *);
extern void LoadMatrix__Q34scee3Psp3GumPC7MATRIX4(const Matrix *);
extern void UpdateMatrix__Q34scee3Psp3Gumv(void);
extern void func_0ACD60(int);
extern void func_0ACA08(int, int);
extern void func_0AC8E8(U8, U8, U32);
extern void func_0AC528(void);
extern void func_0AFCB8(int, int, int, int, U32, U32);
extern void func_0ABD40(U32);

extern void func_0AAA20(void);
extern void func_08F708(void);
extern void func_01C0E8();
extern void func_025E30(Packet *, U32, U32, void *, U32, U32);
extern signed char *func_0E58A8(int, int, U32, U8 *);
extern void func_0BA970(void);
extern void func_0B37B8(int, float *);
extern void func_0BD6B8(VideoFade *);
extern int func_0BD750(VideoFade *);
extern void func_0B3950(void);
extern void func_0B3D38(void);
extern void func_0B35D8(U32);
extern void func_0B41F8(short, short, const char *);
extern int func_0E5CE8(signed char *);
extern int func_0B2F78(int *);
extern int func_0B2FA8(int *);
extern int func_0B2FD8(int *);
extern int func_0B3090(int *);
extern void func_0B5D18(TextWidget *, short, short, short, short, int);
extern void func_0B5E38(TextWidget *);
extern void func_0B3970(void);
extern int func_026D38(void);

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

    func_0AB8B8(0);
    BinkDoFrame(D_0023CB08);
    height = D_0023CB08->height >> 3;
    for (slice = 0; slice < 8; slice++) {
        int ready;

        WaitForGifDma();
        ready = 0;
        do {
            if (BinkCopyToBufferRect(D_0023CB08, (void *)((U32)pixels | 0x20000000U),
                                     D_0023CB08->width << 2, height, 0, 0, 0,
                                     height * slice, D_0023CB08->width, height, 0x80080003U) == 0) {
                Packet packet;
                DmaTag *start = (DmaTag *)((U32)D_0027F150 | 0x20000000U);
                packet.cursor = start;
                func_025E30(&packet, gRT_BackBuffer.base >> 8, slice, pixels, D_0023CB08->width, height);
                EndChain(&packet);
                if ((U32)((char *)++packet.cursor - (char *)start) > 0x1000)
                    __assert(D_002566E8, 0x26d, D_00256700);
                ready = 1;
                sceDmaSend(sceDmaGetChan(2), D_0027F150);
            }
        } while (!ready);
    }
}

static __inline__ U32 PackColor(U32 r, U32 g, U32 b, U32 a)
{
    return r | (g << 8 | a << 24) | b << 16;
}

int func_026040(void *handle)
{
    char filename[256];
    U32 soundtrack;
    int completed = 0;
    int was_in_frame;

    SND_PauseSoundsImmediate__Fv();
    func_0E5890();
    D_0023CADC = 255;
    D_0023CAD9 = 0;
    BinkSetMemory(func_025BF0, func_025C90);
    snprintf(filename, sizeof(filename), D_002566C0, D_002566D0, D_0023CA78);
    filename[255] = 0;
    switch (D_0023CB2C->language) {
    case 7: case 8: case 9: case 10: case 11: case 12:
        soundtrack = 0;
        break;
    default:
        soundtrack = D_0023CB2C->language;
    }
    BinkSetSoundTrack(1, &soundtrack);
    D_0023CB08 = BinkOpen(filename, 0x4000);
    if (!D_0023CB08)
        return 0;

    was_in_frame = g_bInFrame;
    if (was_in_frame)
        func_0ABA28(1, 0xffffffffU);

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

        func_0AB8B8(1);
        list = db_dlist.list;
        func_0B0348(&gRT_FrontBuffer, 0);
        MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(5);
        StoreMatrix__Q34scee3Psp3GumP14ScePspFMatrix4(&saved_matrix);
        LoadMatrix__Q34scee3Psp3GumPC7MATRIX4(&centered_matrix);
        UpdateMatrix__Q34scee3Psp3Gumv();
        func_0ACD60(0);
        func_0ACA08(0, 2);
        func_0AC8E8(1, 0, 5);
        dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(list, 0x44);
        EndTag(list);
        dlib_displist_direct_begin__FP13DLIB_DISPLIST(list);
        dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(
            list, (unsigned long)gRT_FrontBuffer.width << 16 |
                  (unsigned long)gRT_FrontBuffer.height << 48, 0x40);
        dlib_displist_direct_end__FP13DLIB_DISPLIST(list);
        func_0AFCB8(0, 0, (short)(gRT_FrontBuffer.width + 128),
                       (short)(gRT_FrontBuffer.height + 128), 0xff000000U, 0xffffffU);
        func_0B0348(&gRT_BackBuffer, 0);
        dlib_displist_direct_begin__FP13DLIB_DISPLIST(list);
        dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(list, 0x0200000002000000UL, 0x40);
        dlib_displist_direct_end__FP13DLIB_DISPLIST(list);
        dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(list, 0x44);
        dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(list, 1, 1);
        LoadMatrix__Q34scee3Psp3GumPC7MATRIX4(&movie_matrix);
        UpdateMatrix__Q34scee3Psp3Gumv();
        func_0AC528();
        func_0ABA28(0, 0xffffffffU);

        pixels = func_025BF0((D_0023CB08->width * D_0023CB08->height >> 1) + 0x80);
        if (!pixels)
            return 0;

        for (track = 0; track < 16; track++)
            BinkSetVolume(D_0023CB08, track, (int)(D_0023CAE4 * 32768.0f));
        func_0AAA20();

        frame = 0;
        do {
            func_08F708();
            func_01C0E8();
            if (!BinkWait(D_0023CB08)) {
                signed char *current;
                DecodeFrame(pixels);
                frame++;
                subtitle_state[0] = 0;
                current = func_0E58A8(D_0023CA5C, D_0023CA58, frame, subtitle_state);
                if (current != D_0023C9FC)
                    D_0023C9FC = current;
                WaitForGifDma();
                if (D_0023CA00) {
                    int color;
                    func_0BA970();
                    func_0B37B8(3, 0);
                    func_0BD6B8(&D_0023CA28);
                    func_0BD750(&D_0023CA28);
                    func_0B3950();
                    func_0B3D38();
                    color = func_0BD750(&D_0023CA28);
                    func_0B35D8((U32)color << 24);
                    func_0B41F8(D_0023CA18.x + 1, D_0023CA18.y + 1, D_0023CA00);
                    func_0B35D8(color);
                    func_0B41F8(D_0023CA18.x, D_0023CA18.y, D_0023CA00);
                    func_0B35D8(0xffffffffU);
                }
                if (D_0023C9FC && !func_0E5CE8(D_0023C9FC)) {
                    short x, y, width, height;
                    TextWidget *text = &widget;
                    U32 remaining;
                    int done = 0;
                    func_0BA970();
                    func_0B37B8(3, 0);
                    func_0B3950();
                    x = func_0B2F78(D_0023CA08);
                    y = func_0B2FA8(D_0023CA08);
                    width = func_0B2FD8(D_0023CA08);
                    height = func_0B3090(D_0023CA08);
                    func_0B5D18(text, x, y, width, height, 0x40602020);
                    widget.b39 = 0;
                    widget.text = (char *)D_0023C9FC;
                    widget.flags |= 0x823;
                    widget.b24 = 0;
                    remaining = D_0023CB10;
                    do {
                        func_0B5E38(&widget);
                        if (widget.measured_extent < widget.y1)
                            done = 1;
                        else
                            widget.y0 -= 16;
                    } while (!done && remaining-- > 0);
                    widget.flags &= ~0x20U;
                    func_0B5E38(&widget);
                    func_0B3970();
                }
                if (D_0023CAD9)
                    D_0023CADC -= D_0023CAE0;
                if (D_0023CADC < 0)
                    D_0023CADC = 0;
                back_height = gRT_BackBuffer.height;
                gRT_BackBuffer.height = 448;
                func_0ABD40(PackColor(D_0023CADC, D_0023CADC, D_0023CADC, 255));
                gRT_BackBuffer.height = back_height;
                if (frame < D_0023CB08->frames)
                    BinkNextFrame(D_0023CB08);
            }
        } while (!D_0023CB08->error && !func_026D38() && frame != D_0023CB08->frames);

        if (!func_026D38())
            completed = frame == D_0023CB08->frames;
        func_0AB8B8(1);
        last_list = db_dlist.list;
        LoadMatrix__Q34scee3Psp3GumPC7MATRIX4(&movie_matrix);
        UpdateMatrix__Q34scee3Psp3Gumv();
        func_0AC528();
        func_0B0348(&gRT_BackBuffer, 0);
        dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(last_list, 0x44);
        func_0AFCB8(0, -32, (short)(gRT_BackBuffer.width + 128),
                       (short)(gRT_BackBuffer.height + 128), 0xff000000U, 0xffffffU);
        func_0ABD40(0xff000000U);
        if (was_in_frame)
            func_0AB8B8(0);
        if (!func_026D38())
            D_0023CA00 = 0;
        func_025C90(pixels);
        sceSdRemote(1, 0x8010, 0xf81, 0);
        sceSdRemote(1, 0x8010, 0x1081, 0);
        SND_ContinueSoundsImmediate__Fv();
    }
    return completed;
}
