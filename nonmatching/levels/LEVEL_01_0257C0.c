/* USA LEVEL_01.REL:0257C0. Movie playback from CORE/videoPlayer.cpp.
 * Reconstructed from the retail level. Address-named declarations bind this placement.

 *
 * GNU EE divpad at -quiet -O2 -G0 emitted 2636 of 2708 retail bytes.
 * A diagnostic link at 15 placements differed in 455 words per body.
 * The first differing word is at +0x58, where the completion flag uses
 * stack slot 0x260 instead of the retail slot 0x254. BinkWait moved from
 * +0x45C to +0x480; import names are preserved in order.
 * Retry after confirming frame-local lifetimes and the stop-test control flow
 * against the original stack slots and call sites.
 */
#define reset_subtitle func_0DA8C0
#define allocate_movie func_025370
#define release_movie func_025410
#define finish_frame func_0A1130
#define begin_frame func_0A0FC0
#define select_target func_0A5A50
#define matrix_mode MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType
#define store_matrix StoreMatrix__Q34scee3Psp3GumP14ScePspFMatrix4
#define load_matrix LoadMatrix__Q34scee3Psp3GumPC7MATRIX4
#define update_matrix UpdateMatrix__Q34scee3Psp3Gumv
#define set_depth_write func_0A2468
#define set_depth_test func_0A2110
#define set_alpha_test func_0A1FF0
#define update_matrices func_0A1C30
#define draw_rectangle func_0A53C0
#define post_frame func_0A1448
#define reset_pad func_0A0120
#define pump_events func_0876B8
#define refresh_pad_timer func_01B770
#define upload_slice func_0255B0
#define get_subtitle func_0DA8D8
#define reset_text_draw func_0B0038
#define set_text_mode func_0A8E80
#define advance_fade func_0B2A20
#define get_fade func_0B2AB8
#define submit_text_draw func_0A9018
#define set_overlay_render_state func_0A9400
#define set_text_color func_0A8CA0
#define draw_overlay func_0A98C0
#define text_is_empty func_0DAD18
#define box_center_x func_0A8680
#define box_center_y func_0A86B0
#define box_half_width func_0A86E0
#define box_half_height func_0A8798
#define init_widget func_0AB3E0
#define draw_widget func_0AB500
#define end_text_draw func_0A9038
#define stop_movie func_0264B8
#define movie D_001F3F88
#define fading D_001F3F59
#define shade D_001F3F5C
#define shade_step D_001F3F60
#define text_retries D_001F3F90
#define movie_volume D_001F3F64
#define subtitle D_001F3E7C
#define overlay D_001F3E80
#define subtitle_key D_001F3ED8
#define subtitle_group D_001F3EDC
#define overlay_fade D_001F3EA8
#define subtitle_box D_001F3E88
#define filename_format D_0020CA40
#define movie_directory D_0020CA50
#define movie_name D_001F3EF8
#define assert_file D_0020CA68
#define assert_expression D_0020CA80
#define dma_chain D_0022FED0
#define overlay_position D_001F3E98

typedef unsigned char U8;
typedef unsigned int U32;

typedef struct {
    U32 width, height, frames;
    U32 words_0c[4];
    U32 error;
} Bink;

typedef struct {
    float m[4][4];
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
    U8 control, type;
    U32 address, extra[2];
} DmaTag;

typedef struct VideoFade VideoFade;
typedef struct DmaChannel DmaChannel;

extern Bink *movie;
extern U8 fading;
extern int shade, shade_step, text_retries;
extern float movie_volume;
extern signed char *subtitle;
extern char *overlay;
extern struct { short x; char reserved[10]; short y; } overlay_position;
extern int subtitle_key, subtitle_group;
extern VideoFade overlay_fade;
extern int subtitle_box[];
extern const char filename_format[], movie_directory[], movie_name[];
extern const char assert_file[], assert_expression[];
extern DmaTag dma_chain[];
extern DisplayBuffer db_dlist;
extern U8 g_bInFrame;
extern RenderTarget gRT_FrontBuffer, gRT_BackBuffer;
extern GifTag g_cntTag[];

extern void SND_PauseSoundsImmediate__Fv(void);
extern void SND_ContinueSoundsImmediate__Fv(void);
extern void BinkSetMemory(void *(*allocate)(U32), void (*release)(void *));
extern Bink *BinkOpen(const char *, U32);
extern void BinkSetVolume(Bink *, U32, int);
extern int BinkWait(Bink *);
extern int BinkDoFrame(Bink *);
extern int BinkCopyToBufferRect(Bink *, void *, int, U32, U32, U32, U32, U32, U32, U32, U32);
extern void BinkNextFrame(Bink *);
extern int snprintf(char *, U32, const char *, ...);
extern void *memset(void *, int, U32);
extern void __assert(const char *, int, const char *);
extern DmaChannel *sceDmaGetChan(int);
extern int sceDmaSend(DmaChannel *, void *);
extern int sceSdRemote(int, ...);

extern void dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(DisplayList *, unsigned long);
extern void dlib_displist_direct_begin__FP13DLIB_DISPLIST(DisplayList *);
extern void dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(DisplayList *, unsigned long, unsigned long);
extern void dlib_displist_direct_end__FP13DLIB_DISPLIST(DisplayList *);
extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(DisplayList *, U8, U8);

extern void reset_subtitle(void);
extern void *allocate_movie(U32);
extern void release_movie(void *);
extern void finish_frame(int, U32);
extern void begin_frame(int);
extern void select_target(RenderTarget *, int);
extern void matrix_mode(int);
extern void store_matrix(Matrix *);
extern void load_matrix(const Matrix *);
extern void update_matrix(void);
extern void set_depth_write(int);
extern void set_depth_test(int, int);
extern void set_alpha_test(U8, U8, U32);
extern void update_matrices(void);
extern void draw_rectangle(int, int, int, int, U32, U32);
extern void post_frame(U32);
extern void reset_pad(void);
extern void pump_events(void);
extern void refresh_pad_timer();
extern void upload_slice(DmaTag **, U32, U32, void *, U32, U32);
extern signed char *get_subtitle(int, int, U32, U8 *);
extern void reset_text_draw(void);
extern void set_text_mode(int, float *);
extern void advance_fade(VideoFade *);
extern int get_fade(VideoFade *);
extern void submit_text_draw(void);
extern void set_overlay_render_state(void);
extern void set_text_color(int);
extern void draw_overlay(short, short, const char *);
extern int text_is_empty(signed char *);
extern int box_center_x(int *);
extern int box_center_y(int *);
extern int box_half_width(int *);
extern int box_half_height(int *);
extern void init_widget(TextWidget *, short, short, short, short, int);
extern void draw_widget(TextWidget *);
extern void end_text_draw(void);
extern int stop_movie(void);

static __inline__ void wait_for_gif_dma(void)
{
    volatile U32 *channel_status = (volatile U32 *)0x1000a000;
    while (*channel_status & 0x100)
        ;
}

int func_0257C0(void *handle)
{
    char filename[256];
    Matrix movie_matrix, centered_matrix, saved_matrix;
    U8 subtitle_state[16];
    TextWidget widget;
    DisplayList *list;
    DmaTag *tag, *chain_uncached;
    GifTag *packet;
    void *pixels;
    U32 track, frame, row, height;
    int was_in_frame, completed = 0;
    unsigned short back_height;

    SND_PauseSoundsImmediate__Fv();
    reset_subtitle();
    shade = 255;
    fading = 0;
    BinkSetMemory(allocate_movie, release_movie);
    snprintf(filename, sizeof(filename), filename_format, movie_directory, movie_name);
    filename[255] = 0;
    movie = BinkOpen(filename, 0);
    if (!movie)
        return 0;

    was_in_frame = g_bInFrame;
    if (was_in_frame)
        finish_frame(1, 0xffffffffU);

    memset(&movie_matrix, 0, sizeof(movie_matrix));
    movie_matrix.m[3][0] = 1792.0f;
    movie_matrix.m[3][1] = 1840.0f;
    movie_matrix.m[0][0] = 1.0f;
    movie_matrix.m[1][1] = 1.0f;
    movie_matrix.m[2][2] = 1.0f;
    movie_matrix.m[3][3] = 1.0f;

    memset(&saved_matrix, 0, sizeof(saved_matrix));
    saved_matrix.m[3][3] = 1.0f;
    saved_matrix.m[0][0] = 1.0f;
    saved_matrix.m[1][1] = 1.0f;
    saved_matrix.m[2][2] = 1.0f;
    saved_matrix.m[3][1] = 2048 - (gRT_FrontBuffer.height >> 1);
    saved_matrix.m[3][0] = 2048.0f - (gRT_FrontBuffer.width >> 1);
    centered_matrix = saved_matrix;

    begin_frame(1);
    list = db_dlist.list;
    select_target(&gRT_FrontBuffer, 0);
    matrix_mode(5);
    store_matrix(&saved_matrix);
    load_matrix(&centered_matrix);
    update_matrix();
    set_depth_write(0);
    set_depth_test(0, 2);
    set_alpha_test(1, 0, 5);
    dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(list, 0x44);
    *list->count_tag = g_cntTag[0];
    packet = list->write;
    packet->words[3] = 0x13000000;
    packet->words[0] = 0;
    packet->words[1] = 0;
    packet->words[2] = 0;
    list->write++;
    *(unsigned short *)list->count_tag = 1;
    list->count_tag = list->write++;
    dlib_displist_direct_begin__FP13DLIB_DISPLIST(list);
    dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(
        list, (unsigned long)gRT_FrontBuffer.width << 16 |
              (unsigned long)gRT_FrontBuffer.height << 48, 0x40);
    dlib_displist_direct_end__FP13DLIB_DISPLIST(list);
    draw_rectangle(0, 0, (short)(gRT_FrontBuffer.width + 128),
                   (short)(gRT_FrontBuffer.height + 128), 0xff000000U, 0xffffffU);
    select_target(&gRT_BackBuffer, 0);
    dlib_displist_direct_begin__FP13DLIB_DISPLIST(list);
    dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(list, 0x0200000002000000UL, 0x40);
    dlib_displist_direct_end__FP13DLIB_DISPLIST(list);
    dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(list, 0x44);
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(list, 1, 1);
    load_matrix(&movie_matrix);
    update_matrix();
    update_matrices();
    finish_frame(0, 0xffffffffU);

    pixels = allocate_movie((movie->width * movie->height >> 1) + 0x80);
    if (!pixels)
        return 0;

    for (track = 0; track < 16; track++)
        BinkSetVolume(movie, track, (int)(movie_volume * 32768.0f));
    reset_pad();
    frame = 0;
    do {
        pump_events();
        refresh_pad_timer();
        if (!BinkWait(movie)) {
            signed char *current;
            frame++;
            begin_frame(0);
            BinkDoFrame(movie);
            height = movie->height >> 3;
            for (row = 0; row < 8; row++) {
                int ready = 0;
                wait_for_gif_dma();
                do {
                    if (BinkCopyToBufferRect(movie, (void *)((U32)pixels | 0x20000000U),
                                             movie->width << 2, height, 0, 0, 0,
                                             height * row, movie->width, height, 0x80080003U) == 0) {
                        chain_uncached = (DmaTag *)((U32)dma_chain | 0x20000000U);
                        tag = chain_uncached;
                        upload_slice(&tag, gRT_BackBuffer.base >> 8, row, pixels, movie->width, height);
                        tag->type = 0x70;
                        tag->address = 0;
                        tag->qwc = 0;
                        tag++;
                        if ((U32)((char *)tag - (char *)chain_uncached) > 0x1000)
                            __assert(assert_file, 0x26d, assert_expression);
                        ready = 1;
                        sceDmaSend(sceDmaGetChan(2), dma_chain);
                    }
                } while (!ready);
            }
            subtitle_state[0] = 0;
            current = get_subtitle(subtitle_group, subtitle_key, frame, subtitle_state);
            if (current != subtitle)
                subtitle = current;
            wait_for_gif_dma();
            if (overlay) {
                int color;
                reset_text_draw();
                set_text_mode(3, 0);
                advance_fade(&overlay_fade);
                get_fade(&overlay_fade);
                submit_text_draw();
                set_overlay_render_state();
                color = get_fade(&overlay_fade);
                set_text_color((U32)color << 24);
                draw_overlay(overlay_position.x + 1, overlay_position.y + 1, overlay);
                set_text_color(color);
                draw_overlay(overlay_position.x, overlay_position.y, overlay);
                set_text_color(-1);
            }
            if (subtitle && !text_is_empty(subtitle)) {
                short x, y, width, height;
                int remaining;
                reset_text_draw();
                set_text_mode(3, 0);
                submit_text_draw();
                x = box_center_x(subtitle_box);
                y = box_center_y(subtitle_box);
                width = box_half_width(subtitle_box);
                height = box_half_height(subtitle_box);
                init_widget(&widget, x, y, width, height, 0x40602020);
                widget.flags |= 0x823;
                widget.text = (char *)subtitle;
                widget.b49 = 0;
                widget.b24 = 0;
                remaining = text_retries;
                do {
                    draw_widget(&widget);
                    if (widget.measured_extent < widget.y1)
                        break;
                    widget.y0 -= 16;
                } while (remaining--);
                widget.flags &= ~0x20U;
                draw_widget(&widget);
                end_text_draw();
            }
            back_height = gRT_BackBuffer.height;
            if (fading)
                shade -= shade_step;
            if (shade < 0)
                shade = 0;
            gRT_BackBuffer.height = 448;
            post_frame((U32)shade | (U32)shade << 8 | (U32)shade << 16 | 0xff000000U);
            gRT_BackBuffer.height = back_height;
            if (frame < movie->frames)
                BinkNextFrame(movie);
        }
    } while (!movie->error && !stop_movie() && frame != movie->frames);

    if (!stop_movie())
        completed = frame == movie->frames;
    begin_frame(1);
    list = db_dlist.list;
    load_matrix(&movie_matrix);
    update_matrix();
    update_matrices();
    select_target(&gRT_BackBuffer, 0);
    dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(list, 0x44);
    draw_rectangle(0, -32, (short)(gRT_BackBuffer.width + 128),
                   (short)(gRT_BackBuffer.height + 128), 0xff000000U, 0xffffffU);
    post_frame(0xff000000U);
    if (was_in_frame)
        begin_frame(0);
    if (!stop_movie())
        overlay = 0;
    release_movie(pixels);
    sceSdRemote(1, 0x8010, 0xf81, 0);
    sceSdRemote(1, 0x8010, 0x1081, 0);
    SND_ContinueSoundsImmediate__Fv();
    return completed;
}
