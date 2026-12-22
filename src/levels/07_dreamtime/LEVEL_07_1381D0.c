/* RAC5 role
 * Symbol: func_1381D0
 * Name: EncodeRunLengthStep
 * Kind: descriptive
 * Subsystem: Compression / Run-length encoder
 * Confidence: high
 * Behavior: Runs one step of a run-length encoder. On the first call it
 *   writes a header: either one byte with the input size, or the text RE00,
 *   the size in four bytes and four bytes left free for the packed size. It
 *   then packs the input into repeat blocks and literal blocks of at most 128
 *   bytes until the budget, given in units of 128 bytes, is used. It sets the
 *   overflow byte when the output limit is reached; at the end of the input it
 *   writes the packed size into the header. It returns the state: 0 new, 1
 *   running, 2 finished.
 * Evidence: func_137E78 counts equal bytes at the start of the data and
 *   func_137EE0 counts bytes without a repeat; a repeat block has the high bit
 *   set in its length byte. LEVEL_01:0x135198 fills the same record. What data
 *   the game packs with it is not known.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1381D0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x1381D0 */
typedef struct {
    int state;
    const unsigned char *in;
    unsigned char *out;
    int w0C;
    long left;
    long d18;
    long written;
    long limit;
    long read;
    unsigned char overflow;
    char pad39[3];
    unsigned char *size;
    int w40;
    unsigned char small;
} Encoder;

extern unsigned char func_137E78(const unsigned char *data, unsigned int maximum);
extern unsigned char func_137EE0(const unsigned char *data, unsigned int maximum);

static __inline__ void WriteByte(Encoder *e, unsigned char value)
{
    *e->out++ = value;
}

static __inline__ void WriteLength(Encoder *e, long length)
{
    int value = length;
    unsigned char *bytes = (unsigned char *)&value;

    *e->out++ = bytes[0];
    *e->out++ = bytes[1];
    *e->out++ = bytes[2];
    *e->out++ = bytes[3];
}

int func_1381D0(Encoder *e, int budget)
{
    unsigned int allowed;
    unsigned int used;

    switch (e->state) {
    case 0:
        if (e->small) {
            WriteByte(e, e->left);
            e->size = e->out++;
            e->written += 2;
        } else {
            *e->out++ = 'R';
            *e->out++ = 'E';
            *e->out++ = '0';
            *e->out++ = '0';
            e->written += 4;
            WriteLength(e, e->left);
            e->size = e->out;
            e->out += 4;
            e->written += 8;
        }
        e->state = 1;
    case 1:
        allowed = budget << 7;
        used = 0;
        while (e->written < e->limit && used < allowed && e->state == 1 && e->left > 0) {
            int maximum = e->left > 0x80 ? 0x80 : e->left;
            unsigned char literal = 0;
            unsigned char first = *e->in;
            unsigned char run = func_137E78(e->in, maximum);

            if (run == 0) {
                literal = func_137EE0(e->in, maximum);
            }
            used += run + literal;
            if (run != 0) {
                e->in += run;
                e->left -= run;
                *e->out++ = (run - 1) | 0x80;
                e->written++;
                e->read++;
                *e->out++ = first;
                e->read++;
                e->written++;
            } else {
                unsigned int i;

                *e->out++ = literal - 1;
                e->written++;
                for (i = 0; i < literal; i++) {
                    *e->out++ = *e->in++;
                    e->read++;
                }
                e->left -= literal;
                e->written += literal;
            }
        }
        if (e->written >= e->limit) {
            e->state = 2;
            e->overflow = 1;
        } else if (e->left <= 0) {
            if (e->small) {
                *e->size = e->written;
            } else {
                *(int *)e->size = e->written;
            }
            e->state = 2;
        }
        break;
    case 2:
        break;
    }
    return e->state;
}
