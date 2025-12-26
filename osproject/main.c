// main.c
#include <stdio.h>
#include "list.h"

int main() {
    Node* head = NULL;

    append_node(&head, 1);
    append_node(&head, 2);
    append_node(&head, 3);
    append_node(&head, 4);

    printf("Linked List: ");
    print_list(head);

    free_list(head);
    return 0;
}