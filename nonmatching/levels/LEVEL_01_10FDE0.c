/* USA LEVEL_01.REL:0x10FDE0, 592 bytes. Decodes a stream with CRC accumulation, timer-based yields and a refill callback.
 * Pinned GCC -O2 -G0 with GNU EE as and SN ld: 564 linked bytes,
 * 143 differing words by position, first differing byte +0x4.
 * Reopen when the next source hypothesis can be tested. Recover the local cursors and CRC callback live ranges through the decoder loop.
 */

typedef unsigned char Byte;
typedef Byte *(*RefillCallback)(Byte *end);

extern RefillCallback D_00206D84;
extern Byte *D_00206D88;
extern unsigned int D_00217140[];
extern void func_10FC20(Byte **source, Byte **dest, unsigned int *crc);
extern unsigned int func_10F870(Byte **source, Byte **dest, unsigned int *crc);
extern long long GetTimerSystemTime(void);
extern int DelayThread(int microseconds);

static inline unsigned int address_distance(const Byte *first, const Byte *second)
{
    unsigned int distance = (unsigned int)first - (unsigned int)second;
    if ((int)distance < 0)
        return 0u - distance;
    return distance;
}

int func_10FDE0(Byte *source, Byte *dest, unsigned int size, unsigned int *crc,
                Byte *input_end, RefillCallback refill)
{
    Byte *input = source;
    Byte *output = dest;
    int direction = (unsigned int)source < (unsigned int)dest;
    long long last_yield;

    *crc = 0;
    D_00206D84 = refill;
    D_00206D88 = input_end;
    func_10FC20(&input, &output, crc);
    last_yield = GetTimerSystemTime();

    while (address_distance(input, source) < size) {
        unsigned int count;
        if (last_yield + 0x168000 < GetTimerSystemTime()) {
            DelayThread(800);
            last_yield = GetTimerSystemTime();
        }
        count = func_10F870(&input, &output, crc);
        if (count != 3 && address_distance(input, source) < size) {
            if (count == 0) {
                func_10FC20(&input, &output, crc);
            } else {
                unsigned int i;
                for (i = 0; i < count; ++i) {
                    *output = *input;
                    *crc = (*crc >> 8) ^ D_00217140[*input ^ (*crc & 0xff)];
                    ++input;
                    if (D_00206D84 && D_00206D88 &&
                        (unsigned int)input >= (unsigned int)D_00206D88 - 0x20u)
                        D_00206D88 = D_00206D84(D_00206D88);
                    ++output;
                }
            }
        }
        if (direction != ((unsigned int)input < (unsigned int)output))
            return 0;
    }
    *crc = ~*crc;
    return address_distance(output, dest);
}
