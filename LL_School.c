#include<stdio.h>
#include<stdlib.h>
typedef struct Node{
    int data;
    struct Node* next;
    struct Node* prev;

}Node;
 Node* createNode(int data){
    Node* newNode=malloc(sizeof(Node));
    if(newNode==NULL){
        printf("Memory allocation failed\n");
        return NULL;
    }
    newNode->data=data;
    newNode->next=NULL;
    return newNode;
 }
 void TraverseAndPrintList(Node* head){
    Node* node=head;
    while(node){
        printf("%d->",node->data);
        node=node->next;
    }
    printf("NULL\n");
 }
 int findLowest(Node* head){
    if(head==NULL){
        printf("list is empty\n");
        return -1;
    }
    Node* curent=head;
    int lowest=head->data;
    while(curent){
        if(curent->data<lowest){
            lowest=curent->data;
        }
        curent=curent->next;
    }
    return lowest;
 }

 Node* insertNodeAtposition(Node* head,Node* newNode,int position){
    if(position==1){
        newNode->next=head;
        return newNode;
    }
    Node* currentNode=head;
    for(int i=1;i<position-1&&currentNode!=NULL;i++){
        currentNode=currentNode->next;
    }
    if(currentNode!=NULL){
        newNode->next=currentNode->next;
        currentNode->next=newNode;
    }
    return head;
    free(currentNode);

 }
 Node* deletespecificNode(Node *head,Node *deletedNode){
    if(head==deletedNode){
        Node* newNode=head->next;
        return newNode;
        
    }
    Node* currentNode=head;
    while(currentNode->next!=NULL && currentNode->next!=deletedNode){
        currentNode=currentNode->next;
    }
    if(currentNode->next==NULL){
        return head;
    }
    Node* temp=currentNode->next;
    currentNode->next=currentNode->next->next;
    return head;
 }
 int addTwolinkedList(Node* head1,Node* head2){
    Node* newNode=malloc(sizeof(Node));
 }
 int main(void){
    Node* node1=createNode(2);
    Node* node2=createNode(3);
    Node* node3=createNode(5);
    Node* node4=createNode(13);
  

    Node* node5=createNode(97);

    node1->next=node2;
    node2->next=node3;
    node3->next=node4;
    TraverseAndPrintList(node1);
    int lowest=findLowest(node1);
    printf("Lowest value in the list is: %d\n",lowest);

    printf("Original list:");
    TraverseAndPrintList(node1);

     node1=insertNodeAtposition(node1,node5,5);
    printf("After insertion:");
    TraverseAndPrintList(node1);

    node1=deletespecificNode(node1,node3);
    printf("Then after deletion:");
    TraverseAndPrintList(node1);


    //Doubly linked list;
    Node* nodeD1=createNode(3);
    nodeD1->prev=NULL;
    nodeD1->next=NULL;
    Node* nodeD2=createNode(5);
    nodeD2->prev=nodeD1;
    nodeD2->next=NULL;
    nodeD1->next=nodeD2;
    Node* nodeD3=createNode(13);
    nodeD3->prev=nodeD2;
    nodeD3->next=NULL;
    nodeD2->next=nodeD3;
    Node* nodeD4=createNode(02);
    nodeD4->prev=nodeD3;
    nodeD4->next=NULL;
    nodeD3->next=nodeD4;

    Node* current=nodeD1;
    printf("\n\n\nForward traversal:\n");
    while(current){
        printf("%d->",current->data);
        current=current->next;
    }
    printf("NULL\n");
    
    current=nodeD4;
    printf("\nBackward traversal:\n");
    while(current){
        printf("%d->",current->data);
        current=current->prev;
    }
    printf("NULL\n\n\n");   

    Node* node11=createNode(2);
    Node* node12=createNode(4);
    Node* node13=createNode(6);
    node11->next=node12;
    node12->next=node13;
    TraverseAndPrintList(node11);



    Node* node21=createNode(4);
    Node* node22=createNode(0);
    Node* node23=createNode(1);

    node21->next=node22;
    node22->next=node23;
    TraverseAndPrintList(node21);

    






    free(node1);
    free(node2);
    free(node3);
    free(node4);

    free(nodeD1);
    free(nodeD2);
    free(nodeD3);
    free(nodeD4);   
     
 }

