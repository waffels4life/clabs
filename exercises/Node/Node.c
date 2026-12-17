#include <stdlib.h>

typedef struct Node {
    int value;
    struct Node* next;
} Node;

Node* addNodeToTail(Node *head, const int value) {
    Node *temp = (Node *)malloc(sizeof *temp);
    temp -> value = value;
    temp -> next = NULL;

    if (!head) {
        head = temp;
    } else {
        Node *p = head;
        while (p -> next) {
            p = p -> next;
        }
        p -> next = temp;
    }

    return head;
}