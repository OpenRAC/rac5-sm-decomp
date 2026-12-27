/* RAC5 role
 * Symbol: func_022CA0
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
 *   BinkNextFrame; func_023998 is the stop test, func_0C9510 returns the
 *   subtitle text for a frame number and D_00195064 holds the brightness that
 *   is lowered by D_00195068 while D_00195061 is set.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x022D30
 */

/* LEVEL_17.REL:0x022D30 */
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
extern Settings *D_001950B4;
extern Bink *D_00195090;
extern U8 D_00195061;
extern int D_00195064, D_00195068;
extern U32 D_00195098;
extern float D_0019506C;
extern signed char *D_00194F84;
extern char *D_00194F88;
extern struct { short x; char reserved[10]; short y; } D_00194FA0;
extern int D_00194FE0, D_00194FE4;
extern VideoFade D_00194FB0;
extern int D_00194F90[];
extern const char D_001B4EA0[], D_001B4EB0[], D_00195000[];
extern const char D_001B4EC8[], D_001B4EE0[];
extern DmaTag D_001CFED0[];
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

extern void func_0C94F8(void);
extern void *func_0228D8(U32);
extern void func_022978(void *);
extern void func_08F888(int, U32);
extern void func_08F718(int);
extern void func_094088(RenderTarget *, int);
extern void MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(int);
extern void StoreMatrix__Q34scee3Psp3GumP14ScePspFMatrix4(Matrix *);
extern void LoadMatrix__Q34scee3Psp3GumPC7MATRIX4(const Matrix *);
extern void UpdateMatrix__Q34scee3Psp3Gumv(void);
extern void func_090BC0(int);
extern void func_090868(int, int);
extern void func_090748(U8, U8, U32);
extern void func_090388(void);
extern void func_093A28(int, int, int, int, U32, U32);
extern void func_08FBA0(U32);

extern void func_08E8D8(void);
extern void func_079670(void);
extern void func_019760();
extern void func_022A90(Packet *, U32, U32, void *, U32, U32);
extern signed char *func_0C9510(int, int, U32, U8 *);
extern void func_09DCB8(void);
extern void func_096A38(int, float *);
extern void func_0A0880(VideoFade *);
extern int func_0A0918(VideoFade *);
extern void func_096C00(void);
extern void func_096FE8(void);
extern void func_096858(U32);
extern void func_0974A8(short, short, const char *);
extern int func_0C9950(signed char *);
extern int func_096208(int *);
extern int func_096238(int *);
extern int func_096268(int *);
extern int func_096320(int *);
extern void func_098FC8(TextWidget *, short, short, short, short, int);
extern void func_0990E8(TextWidget *);
extern void func_096C20(void);
extern int func_023998(void);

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

    func_08F718(0);
    BinkDoFrame(D_00195090);
    height = D_00195090->height >> 3;
    for (slice = 0; slice < 8; slice++) {
        int ready;

        WaitForGifDma();
        ready = 0;
        do {
            if (BinkCopyToBufferRect(D_00195090, (void *)((U32)pixels | 0x20000000U),
                                     D_00195090->width << 2, height, 0, 0, 0,
                                     height * slice, D_00195090->width, height, 0x80080003U) == 0) {
                Packet packet;
                DmaTag *start = (DmaTag *)((U32)D_001CFED0 | 0x20000000U);
                packet.cursor = start;
                func_022A90(&packet, gRT_BackBuffer.base >> 8, slice, pixels, D_00195090->width, height);
                EndChain(&packet);
                if ((U32)((char *)++packet.cursor - (char *)start) > 0x1000)
                    __assert(D_001B4EC8, 0x26d, D_001B4EE0);
                ready = 1;
                sceDmaSend(sceDmaGetChan(2), D_001CFED0);
            }
        } while (!ready);
    }
}

static __inline__ U32 PackColor(U32 r, U32 g, U32 b, U32 a)
{
    return r | (g << 8 | a << 24) | b << 16;
}

int func_022CA0(void *handle)
{
    char filename[256];
    U32 soundtrack;
    int completed = 0;
    int was_in_frame;

    SND_PauseSoundsImmediate__Fv();
    func_0C94F8();
    D_00195064 = 255;
    D_00195061 = 0;
    BinkSetMemory(func_0228D8, func_022978);
    snprintf(filename, sizeof(filename), D_001B4EA0, D_001B4EB0, D_00195000);
    filename[255] = 0;
    switch (D_001950B4->language) {
    case 7: case 8: case 9: case 10: case 11: case 12:
        soundtrack = 0;
        break;
    default:
        soundtrack = D_001950B4->language;
    }
    BinkSetSoundTrack(1, &soundtrack);
    D_00195090 = BinkOpen(filename, 0x4000);
    if (!D_00195090)
        return 0;

    was_in_frame = g_bInFrame;
    if (was_in_frame)
        func_08F888(1, 0xffffffffU);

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

        func_08F718(1);
        list = db_dlist.list;
        func_094088(&gRT_FrontBuffer, 0);
        MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(5);
        StoreMatrix__Q34scee3Psp3GumP14ScePspFMatrix4(&saved_matrix);
        LoadMatrix__Q34scee3Psp3GumPC7MATRIX4(&centered_matrix);
        UpdateMatrix__Q34scee3Psp3Gumv();
        func_090BC0(0);
        func_090868(0, 2);
        func_090748(1, 0, 5);
        dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(list, 0x44);
        EndTag(list);
        dlib_displist_direct_begin__FP13DLIB_DISPLIST(list);
        dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(
            list, (unsigned long)gRT_FrontBuffer.width << 16 |
                  (unsigned long)gRT_FrontBuffer.height << 48, 0x40);
        dlib_displist_direct_end__FP13DLIB_DISPLIST(list);
        func_093A28(0, 0, (short)(gRT_FrontBuffer.width + 128),
                       (short)(gRT_FrontBuffer.height + 128), 0xff000000U, 0xffffffU);
        func_094088(&gRT_BackBuffer, 0);
        dlib_displist_direct_begin__FP13DLIB_DISPLIST(list);
        dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(list, 0x0200000002000000UL, 0x40);
        dlib_displist_direct_end__FP13DLIB_DISPLIST(list);
        dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(list, 0x44);
        dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(list, 1, 1);
        LoadMatrix__Q34scee3Psp3GumPC7MATRIX4(&movie_matrix);
        UpdateMatrix__Q34scee3Psp3Gumv();
        func_090388();
        func_08F888(0, 0xffffffffU);

        pixels = func_0228D8((D_00195090->width * D_00195090->height >> 1) + 0x80);
        if (!pixels)
            return 0;

        for (track = 0; track < 16; track++)
            BinkSetVolume(D_00195090, track, (int)(D_0019506C * 32768.0f));
        func_08E8D8();

        frame = 0;
        do {
            func_079670();
            func_019760();
            if (!BinkWait(D_00195090)) {
                signed char *current;
                DecodeFrame(pixels);
                frame++;
                subtitle_state[0] = 0;
                current = func_0C9510(D_00194FE4, D_00194FE0, frame, subtitle_state);
                if (current != D_00194F84)
                    D_00194F84 = current;
                WaitForGifDma();
                if (D_00194F88) {
                    int color;
                    func_09DCB8();
                    func_096A38(3, 0);
                    func_0A0880(&D_00194FB0);
                    func_0A0918(&D_00194FB0);
                    func_096C00();
                    func_096FE8();
                    color = func_0A0918(&D_00194FB0);
                    func_096858((U32)color << 24);
                    func_0974A8(D_00194FA0.x + 1, D_00194FA0.y + 1, D_00194F88);
                    func_096858(color);
                    func_0974A8(D_00194FA0.x, D_00194FA0.y, D_00194F88);
                    func_096858(0xffffffffU);
                }
                if (D_00194F84 && !func_0C9950(D_00194F84)) {
                    short x, y, width, height;
                    TextWidget *text = &widget;
                    U32 remaining;
                    int done = 0;
                    func_09DCB8();
                    func_096A38(3, 0);
                    func_096C00();
                    x = func_096208(D_00194F90);
                    y = func_096238(D_00194F90);
                    width = func_096268(D_00194F90);
                    height = func_096320(D_00194F90);
                    func_098FC8(text, x, y, width, height, 0x40602020);
                    widget.b39 = 0;
                    widget.text = (char *)D_00194F84;
                    widget.flags |= 0x823;
                    widget.b24 = 0;
                    remaining = D_00195098;
                    do {
                        func_0990E8(&widget);
                        if (widget.measured_extent < widget.y1)
                            done = 1;
                        else
                            widget.y0 -= 16;
                    } while (!done && remaining-- > 0);
                    widget.flags &= ~0x20U;
                    func_0990E8(&widget);
                    func_096C20();
                }
                if (D_00195061)
                    D_00195064 -= D_00195068;
                if (D_00195064 < 0)
                    D_00195064 = 0;
                back_height = gRT_BackBuffer.height;
                gRT_BackBuffer.height = 448;
                func_08FBA0(PackColor(D_00195064, D_00195064, D_00195064, 255));
                gRT_BackBuffer.height = back_height;
                if (frame < D_00195090->frames)
                    BinkNextFrame(D_00195090);
            }
        } while (!D_00195090->error && !func_023998() && frame != D_00195090->frames);

        if (!func_023998())
            completed = frame == D_00195090->frames;
        func_08F718(1);
        last_list = db_dlist.list;
        LoadMatrix__Q34scee3Psp3GumPC7MATRIX4(&movie_matrix);
        UpdateMatrix__Q34scee3Psp3Gumv();
        func_090388();
        func_094088(&gRT_BackBuffer, 0);
        dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(last_list, 0x44);
        func_093A28(0, -32, (short)(gRT_BackBuffer.width + 128),
                       (short)(gRT_BackBuffer.height + 128), 0xff000000U, 0xffffffU);
        func_08FBA0(0xff000000U);
        if (was_in_frame)
            func_08F718(0);
        if (!func_023998())
            D_00194F88 = 0;
        func_022978(pixels);
        sceSdRemote(1, 0x8010, 0xf81, 0);
        sceSdRemote(1, 0x8010, 0x1081, 0);
        SND_ContinueSoundsImmediate__Fv();
    }
    return completed;
}
