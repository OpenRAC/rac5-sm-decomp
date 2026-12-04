/*
 * Pinned route with division checks disabled: 420/420 bytes at both placements,
 * 75 differing words, first difference at +0x04. Revisit the lifetimes of
 * the original and new ring indices and the blend weight.
 */
/* Advances the three-slot transform queue and composes the active samples. */
typedef struct {
    float m[3][3];
} Mat3;

typedef struct {
    Mat3 rotation;
    float translation[3];
} Transform;

typedef void (*Sampler)(Transform *, void *, float);

typedef struct {
    Sampler sample;
    float weight;
    float step;
    unsigned int parameters[19];
} RingSlot;

typedef struct {
    RingSlot slots[3];
    unsigned int head;
    int count;
} Queue;

extern void func_0E98E8(void *out);
extern void func_0EC7A8(Mat3 *out, Mat3 *a, Mat3 *b);

void func_0FCF38(Transform *out, Queue *queue)
{
    Transform sample;
    float *translation;
    int count = queue->count;
    unsigned int head = queue->head;
    int first = 0;
    int i;
    float weight = 1.0f;

    func_0E98E8(out);
    if (count != 0) {
        i = 0;
        do {
            RingSlot *slot = &queue->slots[(head + i) % 3];
            slot->weight += slot->step;
            if (slot->weight >= 1.0f) {
                slot->step = 0.0f;
                first = i;
                slot->weight = 1.0f;
            }
            ++i;
        } while (i < count);

        head = (head + first) % 3;
        count -= first;
        i = count - 1;
        queue->count = count;
        queue->head = head;
        translation = out->translation;
        for (; i >= 0; --i) {
            RingSlot *slot = &queue->slots[(head + i) % 3];

            slot->sample(&sample, slot->parameters, weight * slot->weight);
            func_0EC7A8(&out->rotation, &sample.rotation, &out->rotation);
            translation[0] += sample.translation[0];
            translation[1] += sample.translation[1];
            translation[2] += sample.translation[2];
            weight *= 1.0f - slot->weight;
        }
    }
}
