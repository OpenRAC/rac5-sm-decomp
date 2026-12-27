/* RAC5 role
 * Symbol: func_01FA48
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
 *   BinkNextFrame; func_020740 is the stop test, func_0BAF18 returns the
 *   subtitle text for a frame number and D_00148BDC holds the brightness that
 *   is lowered by D_00148BE0 while D_00148BD9 is set.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x01FA78, LEVEL_21.REL + 0x01FA78
 */

/* LEVEL_15.REL:0x01FA78 */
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
extern Settings *D_00148C2C;
extern Bink *D_00148C08;
extern U8 D_00148BD9;
extern int D_00148BDC, D_00148BE0;
extern U32 D_00148C10;
extern float D_00148BE4;
extern signed char *D_00148AFC;
extern char *D_00148B00;
extern struct { short x; char reserved[10]; short y; } D_00148B18;
extern int D_00148B58, D_00148B5C;
extern VideoFade D_00148B28;
extern int D_00148B08[];
extern const char D_001611C0[], D_001611D0[], D_00148B78[];
extern const char D_001611E8[], D_00161200[];
extern DmaTag D_00178050[];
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

extern void func_0BAF00(void);
extern void *func_01F680(U32);
extern void func_01F720(void *);
extern void func_081A28(int, U32);
extern void func_0818B8(int);
extern void func_086318(RenderTarget *, int);
extern void MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(int);
extern void StoreMatrix__Q34scee3Psp3GumP14ScePspFMatrix4(Matrix *);
extern void LoadMatrix__Q34scee3Psp3GumPC7MATRIX4(const Matrix *);
extern void UpdateMatrix__Q34scee3Psp3Gumv(void);
extern void func_082D60(int);
extern void func_082A08(int, int);
extern void func_0828E8(U8, U8, U32);
extern void func_082528(void);
extern void func_085CB8(int, int, int, int, U32, U32);
extern void func_081D40(U32);

extern void func_080A60(void);
extern void func_06BD98(void);
extern void func_017958();
extern void func_01F838(Packet *, U32, U32, void *, U32, U32);
extern signed char *func_0BAF18(int, int, U32, U8 *);
extern void func_090900(void);
extern void func_089748(int, float *);
extern void func_0932E8(VideoFade *);
extern int func_093380(VideoFade *);
extern void func_0898E0(void);
extern void func_089CC8(void);
extern void func_089568(U32);
extern void func_08A188(short, short, const char *);
extern int func_0BB358(signed char *);
extern int func_088F48(int *);
extern int func_088F78(int *);
extern int func_088FA8(int *);
extern int func_089060(int *);
extern void func_08BCA8(TextWidget *, short, short, short, short, int);
extern void func_08BDC8(TextWidget *);
extern void func_089900(void);
extern int func_020740(void);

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

    func_0818B8(0);
    BinkDoFrame(D_00148C08);
    height = D_00148C08->height >> 3;
    for (slice = 0; slice < 8; slice++) {
        int ready;

        WaitForGifDma();
        ready = 0;
        do {
            if (BinkCopyToBufferRect(D_00148C08, (void *)((U32)pixels | 0x20000000U),
                                     D_00148C08->width << 2, height, 0, 0, 0,
                                     height * slice, D_00148C08->width, height, 0x80080003U) == 0) {
                Packet packet;
                DmaTag *start = (DmaTag *)((U32)D_00178050 | 0x20000000U);
                packet.cursor = start;
                func_01F838(&packet, gRT_BackBuffer.base >> 8, slice, pixels, D_00148C08->width, height);
                EndChain(&packet);
                if ((U32)((char *)++packet.cursor - (char *)start) > 0x1000)
                    __assert(D_001611E8, 0x26d, D_00161200);
                ready = 1;
                sceDmaSend(sceDmaGetChan(2), D_00178050);
            }
        } while (!ready);
    }
}

static __inline__ U32 PackColor(U32 r, U32 g, U32 b, U32 a)
{
    return r | (g << 8 | a << 24) | b << 16;
}

int func_01FA48(void *handle)
{
    char filename[256];
    U32 soundtrack;
    int completed = 0;
    int was_in_frame;

    SND_PauseSoundsImmediate__Fv();
    func_0BAF00();
    D_00148BDC = 255;
    D_00148BD9 = 0;
    BinkSetMemory(func_01F680, func_01F720);
    snprintf(filename, sizeof(filename), D_001611C0, D_001611D0, D_00148B78);
    filename[255] = 0;
    switch (D_00148C2C->language) {
    case 7: case 8: case 9: case 10: case 11: case 12:
        soundtrack = 0;
        break;
    default:
        soundtrack = D_00148C2C->language;
    }
    BinkSetSoundTrack(1, &soundtrack);
    D_00148C08 = BinkOpen(filename, 0x4000);
    if (!D_00148C08)
        return 0;

    was_in_frame = g_bInFrame;
    if (was_in_frame)
        func_081A28(1, 0xffffffffU);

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

        func_0818B8(1);
        list = db_dlist.list;
        func_086318(&gRT_FrontBuffer, 0);
        MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(5);
        StoreMatrix__Q34scee3Psp3GumP14ScePspFMatrix4(&saved_matrix);
        LoadMatrix__Q34scee3Psp3GumPC7MATRIX4(&centered_matrix);
        UpdateMatrix__Q34scee3Psp3Gumv();
        func_082D60(0);
        func_082A08(0, 2);
        func_0828E8(1, 0, 5);
        dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(list, 0x44);
        EndTag(list);
        dlib_displist_direct_begin__FP13DLIB_DISPLIST(list);
        dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(
            list, (unsigned long)gRT_FrontBuffer.width << 16 |
                  (unsigned long)gRT_FrontBuffer.height << 48, 0x40);
        dlib_displist_direct_end__FP13DLIB_DISPLIST(list);
        func_085CB8(0, 0, (short)(gRT_FrontBuffer.width + 128),
                       (short)(gRT_FrontBuffer.height + 128), 0xff000000U, 0xffffffU);
        func_086318(&gRT_BackBuffer, 0);
        dlib_displist_direct_begin__FP13DLIB_DISPLIST(list);
        dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(list, 0x0200000002000000UL, 0x40);
        dlib_displist_direct_end__FP13DLIB_DISPLIST(list);
        dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(list, 0x44);
        dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(list, 1, 1);
        LoadMatrix__Q34scee3Psp3GumPC7MATRIX4(&movie_matrix);
        UpdateMatrix__Q34scee3Psp3Gumv();
        func_082528();
        func_081A28(0, 0xffffffffU);

        pixels = func_01F680((D_00148C08->width * D_00148C08->height >> 1) + 0x80);
        if (!pixels)
            return 0;

        for (track = 0; track < 16; track++)
            BinkSetVolume(D_00148C08, track, (int)(D_00148BE4 * 32768.0f));
        func_080A60();

        frame = 0;
        do {
            func_06BD98();
            func_017958();
            if (!BinkWait(D_00148C08)) {
                signed char *current;
                DecodeFrame(pixels);
                frame++;
                subtitle_state[0] = 0;
                current = func_0BAF18(D_00148B5C, D_00148B58, frame, subtitle_state);
                if (current != D_00148AFC)
                    D_00148AFC = current;
                WaitForGifDma();
                if (D_00148B00) {
                    int color;
                    func_090900();
                    func_089748(3, 0);
                    func_0932E8(&D_00148B28);
                    func_093380(&D_00148B28);
                    func_0898E0();
                    func_089CC8();
                    color = func_093380(&D_00148B28);
                    func_089568((U32)color << 24);
                    func_08A188(D_00148B18.x + 1, D_00148B18.y + 1, D_00148B00);
                    func_089568(color);
                    func_08A188(D_00148B18.x, D_00148B18.y, D_00148B00);
                    func_089568(0xffffffffU);
                }
                if (D_00148AFC && !func_0BB358(D_00148AFC)) {
                    short x, y, width, height;
                    TextWidget *text = &widget;
                    U32 remaining;
                    int done = 0;
                    func_090900();
                    func_089748(3, 0);
                    func_0898E0();
                    x = func_088F48(D_00148B08);
                    y = func_088F78(D_00148B08);
                    width = func_088FA8(D_00148B08);
                    height = func_089060(D_00148B08);
                    func_08BCA8(text, x, y, width, height, 0x40602020);
                    widget.b39 = 0;
                    widget.text = (char *)D_00148AFC;
                    widget.flags |= 0x823;
                    widget.b24 = 0;
                    remaining = D_00148C10;
                    do {
                        func_08BDC8(&widget);
                        if (widget.measured_extent < widget.y1)
                            done = 1;
                        else
                            widget.y0 -= 16;
                    } while (!done && remaining-- > 0);
                    widget.flags &= ~0x20U;
                    func_08BDC8(&widget);
                    func_089900();
                }
                if (D_00148BD9)
                    D_00148BDC -= D_00148BE0;
                if (D_00148BDC < 0)
                    D_00148BDC = 0;
                back_height = gRT_BackBuffer.height;
                gRT_BackBuffer.height = 448;
                func_081D40(PackColor(D_00148BDC, D_00148BDC, D_00148BDC, 255));
                gRT_BackBuffer.height = back_height;
                if (frame < D_00148C08->frames)
                    BinkNextFrame(D_00148C08);
            }
        } while (!D_00148C08->error && !func_020740() && frame != D_00148C08->frames);

        if (!func_020740())
            completed = frame == D_00148C08->frames;
        func_0818B8(1);
        last_list = db_dlist.list;
        LoadMatrix__Q34scee3Psp3GumPC7MATRIX4(&movie_matrix);
        UpdateMatrix__Q34scee3Psp3Gumv();
        func_082528();
        func_086318(&gRT_BackBuffer, 0);
        dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(last_list, 0x44);
        func_085CB8(0, -32, (short)(gRT_BackBuffer.width + 128),
                       (short)(gRT_BackBuffer.height + 128), 0xff000000U, 0xffffffU);
        func_081D40(0xff000000U);
        if (was_in_frame)
            func_0818B8(0);
        if (!func_020740())
            D_00148B00 = 0;
        func_01F720(pixels);
        sceSdRemote(1, 0x8010, 0xf81, 0);
        sceSdRemote(1, 0x8010, 0x1081, 0);
        SND_ContinueSoundsImmediate__Fv();
    }
    return completed;
}
