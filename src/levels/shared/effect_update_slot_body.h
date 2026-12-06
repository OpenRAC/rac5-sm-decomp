    EffectUpdateSlot *slot = &UPDATE_SLOTS[index];

    UPDATE_SLOT(slot);
    /* The original checks the threshold in states 3 and 5. Both exits
       commit the pending state. */
    if (slot->state == 3 || slot->state == 5) {
        if (slot->threshold > 1.0f) {
            slot->state = slot->pending_state;
            return;
        }
    }
    slot->state = slot->pending_state;
