    void *hit[2];
    Node *head = &effect->nodes;
    Node *node = head->next;

    func_0EBDB0(hit, head, 36, 0);
    for (; node != head; node = node->next) {
        func_0EBEA0(node, node->data + node->first * 36,
                    -effect->displacement, head, 36, 0);
    }
