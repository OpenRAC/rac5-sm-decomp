    ActorState *state = actor->state;
    float joint[3];
    Vec3 *offset;
    Actor *linked;
    Actor *child;

    func_0804F8(actor, joint, 4);
    func_1C8A38(joint, 0.02f);
    if (state->linked != 0) {
        offset = (Vec3 *)func_1C36F0((char *)state->linked);
        Add3(&state->linked->position, joint, offset);

        linked = state->linked;
        AddScaled3(&linked->position, &linked->direction, -0.2f);

        child = state->linked;
        child->type->methods->update(child);
    }
