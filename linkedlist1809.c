#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

/*this code acatullay shows mahdi's own style not fully copy or think like him it's mahdi's aura of coding (obviously try this according to your approach)
things i have learnt from mahdi's code 
1.code smell is commenting and it actually creates problem and not eyecatching 
2.Try to make functions or methods instead it is a very nice practice
*/
struct Node *createNode(struct Node *head, int data) {
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));

    newNode->data = data;
    newNode->next = NULL;

    if(head == NULL) return newNode;

    struct Node *temp = head;
    struct Node *ptr = head->next;

    while(ptr != NULL) {
        temp = ptr;
        ptr = ptr->next;
    }

    temp->next = newNode;
    return head;
}

void traverseNode(struct Node *head) {
    struct Node *current = head;

    while(current != NULL) {
        printf("[%d] -> ", current->data);
        current = current->next;
    }
}

int coundNodes(struct Node *head) {
    int count = 0;
    struct Node *temp = head;

    while(temp != NULL) {
        count++;
        temp = temp->next;
    }
    return count;
}

int searchUnsortedList(struct Node *head, int querry) {
    struct Node *temp = head;
    int pos = 0;

    while(temp != NULL) {
        pos++;
        if(temp->data == querry) {
            printf("Item found!\n");
            return pos;
        }
        temp = temp->next;
    }
    printf("Item not found!\n");
    return -1;
}

int searchSortedList(struct Node *head, int querry) {
    struct Node *temp = head;
    int pos = 0;

    while(temp != NULL) {
        pos++;
        if(temp->data == querry) {
            printf("Item found!\n");
            return pos;
        }
        else if(temp->data > querry) {
            break;
        }
        temp = temp->next;
    }
    printf("Item not found!\n");
    return -1;
}

struct Node *insertNode(struct Node *head, int data, int position) {
    int totalNodes = coundNodes(head);

    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    newNode->data = data;

    if(position == 1) {
        newNode->next = head;
        return newNode;
    }
    
    else if(position-1 <= totalNodes) {
        struct Node *before = head;
        for(int i = 1; i < position-1; i++) {
            before = before->next;
        }
        struct Node *savedPtr = before->next;
        before->next = newNode;
        newNode->next = savedPtr;
    }
    else printf("Position out of bound!\n");
    return head;
}

struct Node *deleteNode(struct Node **head, int position) {
    int totalNodes = coundNodes(*head);
    if(position < 1 || position > totalNodes) {
        printf("Position out of bounds!\n");
    }  
    else if(position == 1) {
        struct Node *after = (*head)->next;
        free(*head);
        *head = after;
    }
    else {
        struct Node *before = *head;
        for(int i = 1; i < position-1; i++) {
            before = before->next;
        }
        struct Node *delPtr = before->next;
        struct Node *after = delPtr->next;

        before->next = after;
        free(delPtr);
    }
    return *head;
}

void freeList(struct Node **head) {
    struct Node *current = *head;
    struct Node *after;

    while(current != NULL) {
        after = current->next;
        free(current);
        current = after;
    }
}

struct Node* reverseList(struct Node *head) {
    int totalNodes = coundNodes(head);
    
    if(totalNodes <= 1) return head;

    struct Node *before = NULL;
    struct Node *current = head;
    struct Node *after = current->next;

    while(current != NULL) {
        current->next = before;
        before = current;
        current = after;
        if(current != NULL) after = current->next;
    }
    head->next = NULL;
    head = before;

    return head;
}

struct Node *mergeSortedList(struct Node *list1, struct Node *list2) {
    struct Node *head = NULL;

    struct Node *i = list1, *j = list2;

    while(i != NULL && j != NULL) {
        if(i->data <= j->data) {
            head = createNode(head, i->data);
            i = i->next;
        }
        else {
            head = createNode(head, j->data);
            j = j->next;
        }
    }
    while(i != NULL) {
        head = createNode(head, i->data);
        i = i->next;
    }
    while(j != NULL) {
        head = createNode(head, j->data);
        j = j->next;
    }

    return head;
}

int main() {
    struct Node *listHead1 = NULL;
    struct Node *listHead2 = NULL;

    listHead1 = createNode(listHead1, 5);
    createNode(listHead1, 9);
    createNode(listHead1, 12);

    listHead2 = createNode(listHead2, 1);
    createNode(listHead2, 7);
    createNode(listHead2, 8);
    createNode(listHead2, 13);
    createNode(listHead2, 15);
    createNode(listHead2, 16);

    traverseNode(listHead1);
    printf("\n");
    
    traverseNode(listHead2);
    printf("\n");

    struct Node *list3 = mergeSortedList(listHead1, listHead2);

    traverseNode(list3);
    printf("\n");

    list3 = reverseList(list3);

    traverseNode(list3);
    printf("\n");

    freeList(&listHead1);
    freeList(&listHead2);
    freeList(&list3);
    
    return 0;
}