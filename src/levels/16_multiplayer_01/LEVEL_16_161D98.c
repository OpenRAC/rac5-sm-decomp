/* USA LEVEL_16.REL [0x161d98, 0x161de8).
 * The actor dispatcher loads this callback from descriptor offset 0xdc.
 * It passes one actor pointer and discards the result.
 * The pinned GNU EE route links all 80 bytes in isolation. Review the
 * joint-index declaration chain before complete-module qualification.
 */
typedef struct {
    char reserved[0xbc];
    float position[3];
    float weight;
} CallbackState;

typedef struct {
    char reserved[0x45];
    unsigned char state;
    char reserved_46[0x12];
    CallbackState *data;
} Moby;

extern int D_001BDE48;
extern void func_070018(void *moby, float *position, int jointIndex);

void func_161D98(Moby *moby)
{
    if (moby->state == 11) {
        CallbackState *data = moby->data;
        func_070018(moby, data->position, D_001BDE48);
        data->weight = 1.0f;
    }
}
