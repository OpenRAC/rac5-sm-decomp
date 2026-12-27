/* RAC5 role
 * Symbol: func_023808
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
 *   BinkNextFrame; func_024500 is the stop test, func_0D1708 returns the
 *   subtitle text for a frame number and D_001C735C holds the brightness that
 *   is lowered by D_001C7360 while D_001C7359 is set.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x023868
 */

/* LEVEL_23.REL:0x023868 */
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
extern Settings *D_001C73AC;
extern Bink *D_001C7388;
extern U8 D_001C7359;
extern int D_001C735C, D_001C7360;
extern U32 D_001C7390;
extern float D_001C7364;
extern signed char *D_001C727C;
extern char *D_001C7280;
extern struct { short x; char reserved[10]; short y; } D_001C7298;
extern int D_001C72D8, D_001C72DC;
extern VideoFade D_001C72A8;
extern int D_001C7288[];
extern const char D_001DFBC0[], D_001DFBD0[], D_001C72F8[];
extern const char D_001DFBE8[], D_001DFC00[];
extern DmaTag D_001FD350[];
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

extern void func_0D16F0(void);
extern void *func_0233B8(U32);
extern void func_023458(void *);
extern void func_097E70(int, U32);
extern void func_097D00(int);
extern void func_09C790(RenderTarget *, int);
extern void MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(int);
extern void StoreMatrix__Q34scee3Psp3GumP14ScePspFMatrix4(Matrix *);
extern void LoadMatrix__Q34scee3Psp3GumPC7MATRIX4(const Matrix *);
extern void UpdateMatrix__Q34scee3Psp3Gumv(void);
extern void func_0991A8(int);
extern void func_098E50(int, int);
extern void func_098D30(U8, U8, U32);
extern void func_098970(void);
extern void func_09C100(int, int, int, int, U32, U32);
extern void func_098188(U32);

extern void func_096E68(void);
extern void func_07D578(void);
extern void func_01A280();
extern void func_0235F8(Packet *, U32, U32, void *, U32, U32);
extern signed char *func_0D1708(int, int, U32, U8 *);
extern void func_0A6DA8(void);
extern void func_09FBF0(int, float *);
extern void func_0A9800(VideoFade *);
extern int func_0A9898(VideoFade *);
extern void func_09FD88(void);
extern void func_0A0170(void);
extern void func_09FA10(U32);
extern void func_0A0630(short, short, const char *);
extern int func_0D1B48(signed char *);
extern int func_09F3F0(int *);
extern int func_09F420(int *);
extern int func_09F450(int *);
extern int func_09F508(int *);
extern void func_0A2150(TextWidget *, short, short, short, short, int);
extern void func_0A2270(TextWidget *);
extern void func_09FDA8(void);
extern int func_024500(void);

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

    func_097D00(0);
    BinkDoFrame(D_001C7388);
    height = D_001C7388->height >> 3;
    for (slice = 0; slice < 8; slice++) {
        int ready;

        WaitForGifDma();
        ready = 0;
        do {
            if (BinkCopyToBufferRect(D_001C7388, (void *)((U32)pixels | 0x20000000U),
                                     D_001C7388->width << 2, height, 0, 0, 0,
                                     height * slice, D_001C7388->width, height, 0x80080003U) == 0) {
                Packet packet;
                DmaTag *start = (DmaTag *)((U32)D_001FD350 | 0x20000000U);
                packet.cursor = start;
                func_0235F8(&packet, gRT_BackBuffer.base >> 8, slice, pixels, D_001C7388->width, height);
                EndChain(&packet);
                if ((U32)((char *)++packet.cursor - (char *)start) > 0x1000)
                    __assert(D_001DFBE8, 0x26d, D_001DFC00);
                ready = 1;
                sceDmaSend(sceDmaGetChan(2), D_001FD350);
            }
        } while (!ready);
    }
}

static __inline__ U32 PackColor(U32 r, U32 g, U32 b, U32 a)
{
    return r | (g << 8 | a << 24) | b << 16;
}

int func_023808(void *handle)
{
    char filename[256];
    U32 soundtrack;
    int completed = 0;
    int was_in_frame;

    SND_PauseSoundsImmediate__Fv();
    func_0D16F0();
    D_001C735C = 255;
    D_001C7359 = 0;
    BinkSetMemory(func_0233B8, func_023458);
    snprintf(filename, sizeof(filename), D_001DFBC0, D_001DFBD0, D_001C72F8);
    filename[255] = 0;
    switch (D_001C73AC->language) {
    case 7: case 8: case 9: case 10: case 11: case 12:
        soundtrack = 0;
        break;
    default:
        soundtrack = D_001C73AC->language;
    }
    BinkSetSoundTrack(1, &soundtrack);
    D_001C7388 = BinkOpen(filename, 0x4000);
    if (!D_001C7388)
        return 0;

    was_in_frame = g_bInFrame;
    if (was_in_frame)
        func_097E70(1, 0xffffffffU);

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

        func_097D00(1);
        list = db_dlist.list;
        func_09C790(&gRT_FrontBuffer, 0);
        MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(5);
        StoreMatrix__Q34scee3Psp3GumP14ScePspFMatrix4(&saved_matrix);
        LoadMatrix__Q34scee3Psp3GumPC7MATRIX4(&centered_matrix);
        UpdateMatrix__Q34scee3Psp3Gumv();
        func_0991A8(0);
        func_098E50(0, 2);
        func_098D30(1, 0, 5);
        dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(list, 0x44);
        EndTag(list);
        dlib_displist_direct_begin__FP13DLIB_DISPLIST(list);
        dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(
            list, (unsigned long)gRT_FrontBuffer.width << 16 |
                  (unsigned long)gRT_FrontBuffer.height << 48, 0x40);
        dlib_displist_direct_end__FP13DLIB_DISPLIST(list);
        func_09C100(0, 0, (short)(gRT_FrontBuffer.width + 128),
                       (short)(gRT_FrontBuffer.height + 128), 0xff000000U, 0xffffffU);
        func_09C790(&gRT_BackBuffer, 0);
        dlib_displist_direct_begin__FP13DLIB_DISPLIST(list);
        dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(list, 0x0200000002000000UL, 0x40);
        dlib_displist_direct_end__FP13DLIB_DISPLIST(list);
        dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(list, 0x44);
        dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(list, 1, 1);
        LoadMatrix__Q34scee3Psp3GumPC7MATRIX4(&movie_matrix);
        UpdateMatrix__Q34scee3Psp3Gumv();
        func_098970();
        func_097E70(0, 0xffffffffU);

        pixels = func_0233B8((D_001C7388->width * D_001C7388->height >> 1) + 0x80);
        if (!pixels)
            return 0;

        for (track = 0; track < 16; track++)
            BinkSetVolume(D_001C7388, track, (int)(D_001C7364 * 32768.0f));
        func_096E68();

        frame = 0;
        do {
            func_07D578();
            func_01A280();
            if (!BinkWait(D_001C7388)) {
                signed char *current;
                DecodeFrame(pixels);
                frame++;
                subtitle_state[0] = 0;
                current = func_0D1708(D_001C72DC, D_001C72D8, frame, subtitle_state);
                if (current != D_001C727C)
                    D_001C727C = current;
                WaitForGifDma();
                if (D_001C7280) {
                    int color;
                    func_0A6DA8();
                    func_09FBF0(3, 0);
                    func_0A9800(&D_001C72A8);
                    func_0A9898(&D_001C72A8);
                    func_09FD88();
                    func_0A0170();
                    color = func_0A9898(&D_001C72A8);
                    func_09FA10((U32)color << 24);
                    func_0A0630(D_001C7298.x + 1, D_001C7298.y + 1, D_001C7280);
                    func_09FA10(color);
                    func_0A0630(D_001C7298.x, D_001C7298.y, D_001C7280);
                    func_09FA10(0xffffffffU);
                }
                if (D_001C727C && !func_0D1B48(D_001C727C)) {
                    short x, y, width, height;
                    TextWidget *text = &widget;
                    U32 remaining;
                    int done = 0;
                    func_0A6DA8();
                    func_09FBF0(3, 0);
                    func_09FD88();
                    x = func_09F3F0(D_001C7288);
                    y = func_09F420(D_001C7288);
                    width = func_09F450(D_001C7288);
                    height = func_09F508(D_001C7288);
                    func_0A2150(text, x, y, width, height, 0x40602020);
                    widget.b39 = 0;
                    widget.text = (char *)D_001C727C;
                    widget.flags |= 0x823;
                    widget.b24 = 0;
                    remaining = D_001C7390;
                    do {
                        func_0A2270(&widget);
                        if (widget.measured_extent < widget.y1)
                            done = 1;
                        else
                            widget.y0 -= 16;
                    } while (!done && remaining-- > 0);
                    widget.flags &= ~0x20U;
                    func_0A2270(&widget);
                    func_09FDA8();
                }
                if (D_001C7359)
                    D_001C735C -= D_001C7360;
                if (D_001C735C < 0)
                    D_001C735C = 0;
                back_height = gRT_BackBuffer.height;
                gRT_BackBuffer.height = 448;
                func_098188(PackColor(D_001C735C, D_001C735C, D_001C735C, 255));
                gRT_BackBuffer.height = back_height;
                if (frame < D_001C7388->frames)
                    BinkNextFrame(D_001C7388);
            }
        } while (!D_001C7388->error && !func_024500() && frame != D_001C7388->frames);

        if (!func_024500())
            completed = frame == D_001C7388->frames;
        func_097D00(1);
        last_list = db_dlist.list;
        LoadMatrix__Q34scee3Psp3GumPC7MATRIX4(&movie_matrix);
        UpdateMatrix__Q34scee3Psp3Gumv();
        func_098970();
        func_09C790(&gRT_BackBuffer, 0);
        dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(last_list, 0x44);
        func_09C100(0, -32, (short)(gRT_BackBuffer.width + 128),
                       (short)(gRT_BackBuffer.height + 128), 0xff000000U, 0xffffffU);
        func_098188(0xff000000U);
        if (was_in_frame)
            func_097D00(0);
        if (!func_024500())
            D_001C7280 = 0;
        func_023458(pixels);
        sceSdRemote(1, 0x8010, 0xf81, 0);
        sceSdRemote(1, 0x8010, 0x1081, 0);
        SND_ContinueSoundsImmediate__Fv();
    }
    return completed;
}
