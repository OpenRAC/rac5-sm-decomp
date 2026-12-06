    Slot *s;
    SLOT_CHECK(index);
    SLOT_TABLE[index].value = value;
    s = &SLOT_TABLE[index];
    s->amount = amount;
    SLOT_TABLE[index].level = 0xFF;
    return s;
