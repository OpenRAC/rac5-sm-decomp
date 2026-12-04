/* USA display-list packet for the four texture coordinates and vector inputs. */
typedef struct {
    unsigned int w[4];
} DLIB_GIFTAG;

extern char db_dlist[];
extern DLIB_GIFTAG g_cntTag[];
extern DLIB_GIFTAG D_001A59D0;
extern unsigned int *D_00256CA0;
extern int activate_microcode(int microcode) __asm__("func_0907F8");

static __inline__ void append_word(unsigned int value)
{
    unsigned int *next = D_00256CA0 + 1;
    D_00256CA0 = next;
    *next = value;
}

static __inline__ void write_texture_coordinate(float *out, const float *coordinate)
{
    out[0] = coordinate[0];
    out[1] = coordinate[1];
    out[2] = 1.0f;
}

static __inline__ void write_vector(float *out, const float *vector)
{
    out[0] = vector[0];
    out[1] = vector[1];
    out[2] = vector[2];
    out[3] = 1.0f;
}

void func_091120(const float *vector0, const float *coordinate0,
                 const float *vector1, const float *coordinate1,
                 const float *vector3, const float *coordinate3,
                 const float *vector2, const float *coordinate2,
                 unsigned int color)
{
    int *list;
    unsigned int *packet;
    unsigned int *vertices;
    unsigned int *end;

    activate_microcode(3);
    list = *(int **)(db_dlist + 0x54);
    *(DLIB_GIFTAG *)list[2] = g_cntTag[0];

    list = *(int **)(db_dlist + 0x54);
    packet = (unsigned int *)list[1];
    D_00256CA0 = packet;
    packet[0] = 0x01000404;
    color = ((color >> 1) & 0x7F000000U) | (color & 0x00FFFFFFU);
    append_word(0U);
    append_word(0U);
    append_word(0x6C018000);
    *(DLIB_GIFTAG *)(packet + 4) = D_001A59D0;
    packet += 8;

    D_00256CA0 = packet;
    packet[0] = 0x01000103;
    append_word(0U);
    append_word(0U);
    append_word(0x68048001);
    write_texture_coordinate((float *)(packet + 4), coordinate0);
    write_texture_coordinate((float *)(packet + 7), coordinate1);
    write_texture_coordinate((float *)(packet + 10), coordinate2);
    write_texture_coordinate((float *)(packet + 13), coordinate3);

    vertices = packet + 16;
    D_00256CA0 = vertices;
    vertices[0] = 0x01000103;
    append_word(0U);
    append_word(0U);
    append_word(0x6E048002);
    vertices[7] = color;
    vertices[4] = color;
    vertices[5] = color;
    vertices[6] = color;
    D_00256CA0 = vertices + 8;
    vertices[8] = 0U;
    append_word(0U);
    append_word(0U);
    append_word(0x6C048003);
    write_vector((float *)(vertices + 12), vector0);
    write_vector((float *)(vertices + 16), vector1);
    write_vector((float *)(vertices + 20), vector2);
    write_vector((float *)(vertices + 24), vector3);

    end = vertices + 32;
    D_00256CA0 = vertices + 28;
    vertices[28] = 0x01000404;
    append_word(0x13000000);
    append_word(0U);
    append_word(0x17000000);
    ++D_00256CA0;

    list = *(int **)(db_dlist + 0x54);
    list[1] = (int)end;
    list = *(int **)(db_dlist + 0x54);
    *(unsigned short *)list[2] = ((list[1] - list[2]) >> 4) - 1;
    list[2] = list[1];
    list[1] += 0x10;
}

/* The pinned compiler links 980 of 948 bytes and differs at entry.
 * Retry when the cursor aliasing and quadword save order are explained by a measured level profile.
 */
