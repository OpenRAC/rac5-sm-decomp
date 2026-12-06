    unsigned char index = obj->entry;
    Sequence *sequence = obj->sequence;
    Actor *actor = obj->actor;
    int item_index = actor->index;
    int handle = actor->handle;
    SEQUENCE_ITEM_CALL((&sequence->entries[index])->table->items[item_index], handle, actor);
