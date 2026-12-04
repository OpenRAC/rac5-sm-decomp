/* USA LEVEL_01.REL:0x0E7690. Measured with pinned.
 * Linked 404 of 420 bytes with 99 differing words.
 * First difference at +0x0.
 * Reopen after qualifying the guarded remainder lowering and recovering the float live ranges.
 */
struct RequestVector {
    float x, y, z;
};

struct ParticleRange {
    int request;
    float first_min, first_max;
    float second_min, second_max;
    unsigned int start_count, end_count;
    unsigned int start_delay, end_delay;
    float rate;
    unsigned int color, flags, texture;
};

extern int rand(void);
extern unsigned int func_1EB278(float value);
extern void func_0E8450(int request, const struct RequestVector *position,
                        const struct RequestVector *direction, unsigned int count,
                        unsigned int delay, unsigned int rate, unsigned int color,
                        unsigned int flags, unsigned int texture, float first,
                        float second);

void func_0E7690(const struct RequestVector *position,
                const struct RequestVector *direction,
                const struct ParticleRange *range)
{
    unsigned int count = range->start_count;
    int count_span = (int)(range->end_count - count);
    float first, second, minimum;
    unsigned int delay, rate;
    int delay_span;

    count += count_span != 0 ? rand() % count_span : 0;
    minimum = range->first_min;
    first = range->first_max - minimum;
    first = minimum + first * ((float)rand() * 4.656613e-10f);

    minimum = range->second_min;
    second = range->second_max - minimum;
    second = minimum + second * ((float)rand() * 4.656613e-10f);
    delay = range->start_delay;
    delay_span = (int)(range->end_delay - delay);
    delay += delay_span != 0 ? rand() % delay_span : 0;

    rate = func_1EB278(range->rate * (float)count);
    func_0E8450(range->request, position, direction, count, delay, rate,
                range->color, range->flags, range->texture, first, second);
}
