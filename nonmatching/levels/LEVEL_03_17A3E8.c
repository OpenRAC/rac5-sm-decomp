/* USA LEVEL_03.REL:0x17A3E8. Rotates the entries and rescales one entry.
 * GNU EE divpad with -mno-check-zero-division emits 280 of 284 bytes and differs at +0x0C.
 * Reopen with the rotation loop and selected vector member live ranges separated.
 */
typedef struct {
    char unknown[8];
    float x;
    float y;
} Entry;

typedef struct {
    char unknown[0x58];
    Entry *entries;
} Emitter;

typedef struct {
    char unknown_00[0xC];
    Emitter *emitter;
    char unknown_10[0x20];
    unsigned int count;
} Effect;

extern unsigned char D_0020CEB4;
extern unsigned int D_0020C638;
extern float D_003B0DD8[2];
extern float sqrtf(float value);

void func_17A3E8(Effect *effect)
{
    unsigned int count = effect->count;

    if (count != 0 && D_0020CEB4 != 0) {
        Entry *entries = effect->emitter->entries;
        float cosine = D_003B0DD8[0];
        float sine = D_003B0DD8[1];
        Entry *entry = entries;
        Entry *end = entries + count;
        float inverse_length;

        do {
            float x = entry->x;
            float y = entry->y;

            entry->y = cosine * y + sine * x;
            entry->x = cosine * x - sine * y;
            entry++;
        } while (entry != end);

        entry = &entries[D_0020C638 % count];
        inverse_length = 1.0f / sqrtf(entry->x * entry->x + entry->y * entry->y);
        inverse_length *= 0.2f;
        entry->y *= inverse_length;
        entry->x *= inverse_length;
    }
}
