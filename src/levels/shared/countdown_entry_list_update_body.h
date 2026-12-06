    Node *node;

    for (node = head->next; node != head; node = node->next) {
        Entry *first = node->entries + node->start;
        Entry *item = first;
        Entry *end = item + node->count;

        do {
            if (item->remaining < 0.0f) {
                if (item == first) {
                    ++first;
                    item = first;
                } else {
                    --end;
                    *item = *end;
                }
            } else {
                item->remaining -= item->step->decrement;
                ++item;
            }
        } while (item != end);

        node->count = end - first;
        node->start = first - node->entries;
    }
