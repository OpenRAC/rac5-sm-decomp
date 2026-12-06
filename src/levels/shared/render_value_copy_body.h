    RenderContext *context = func_099328(D_001EF418, 0);
    const Values *current = (const Values *)((unsigned int)context + 0x40);

    if (current != 0) {
        unsigned int index = 0;
        unsigned int count = func_0171B8();

        if (count != 0) {
            do {
                Values *item = (Values *)func_017268(index);
                item->first = current->first;
                item->third = current->third;
                ++index;
            } while (index < count);
        }
    }
