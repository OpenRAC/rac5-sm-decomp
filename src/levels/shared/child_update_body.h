    UpdateState *state = *(UpdateState **)((unsigned char *)object + 0x58);
    Child *child;
    ChildState *child_state;

    state->phase = 4;
    UPDATE_EFFECT(object, 4, 0, 1, 0.15f, 0.0f);
    UPDATE_PREPARE((char *)object);
    UPDATE_SELECT((char *)object, 2);
    child = state->child;
    child_state = child->state;
    child_state->methods->update(child, child_state);
