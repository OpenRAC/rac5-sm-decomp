/* Write one effect record and keep the highest slot index reached. */
typedef int (*EffectRecordCallback)(void *object, int player);

struct EffectRecordQueue {
    unsigned char reserved[0x58];
    unsigned char *groups;
};

static __inline__ unsigned int *higher_index(unsigned int *slot, unsigned int *highest)
{
    return (*slot < *highest) ? highest : slot;
}

void func_159930(float scale, struct EffectRecordQueue *queue, unsigned int group_index,
                 void *object, const float *position, unsigned int control,
                 EffectRecordCallback callback, unsigned int slot_index)
{
    unsigned char *group;
    unsigned char *record;
    float *stored_position;
    unsigned int *highest;
    int slot_offset;

    slot_offset = slot_index * 28;
    group = queue->groups + group_index * 236;
    highest = (unsigned int *)(group + 0xE4);
    record = group + slot_offset;
    *(float *)(record + 0x10) = scale;
    *(EffectRecordCallback *)(record + 0x18) = callback;
    *(void **)record = object;
    *(unsigned int *)(record + 0x14) = control;
    stored_position = (float *)(record + 4);
    stored_position[0] = position[0];
    stored_position[1] = position[1];
    stored_position[2] = position[2];
    *highest = *higher_index(&slot_index, highest);
}
