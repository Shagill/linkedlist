#include<stdio.h>
#include<stdlib.h>

struct node{
    int data;
    struct node* next;
}*head=NULL,*last=NULL;


int Insert(int pos,int val){
    struct node *p = head;
    struct node *new = (struct node*)malloc(sizeof (struct node));
    if (!new) return 0;

    new->data = val;
    new->next = NULL;

    if (pos < -1) {
        free(new);
        return 0;
    }

    if (head == NULL) {
        if (pos >= -1 && pos <= 1) {
            head = last = new;
            return 1;
        }
        free(new);
        return 0;
    }

    if (pos == -1) {
        last->next = new;
        last = new;
        return 1;
    }

    if (pos == 0) {
        new->next = head;
        head = new;
        return 1;
    }

    for (int i = 0; i < pos - 1 && p != NULL; i++)
        p = p->next;

    if (p == NULL) {
        free(new);
        return 0;
    }

    new->next = p->next;
    p->next = new;
    if (new->next == NULL)
        last = new;

    return 1;
}

int Delete (int pos){
    if (head == NULL || pos < 0) {
        return -1;
    }
    int x;
    struct node *p = head, *q = NULL;
    if (pos == 1){
        x=head->data;
        head = head->next;
        free (p);
        return x;
    }
    else {
        for (int i = 0 ; i< pos-1;i++){
            q=p;
            p=p->next;
            if (p == NULL){ 
                return -1;
            }
        }
        q->next=p->next;
        if (p==last)
            last = q;
        x = p->data;
        free (p);
        return x;
    }
}


void Display(struct node* node){
    printf("The linked list is: \n");
    for (;node!=NULL; node = node->next){
        if (node->next == NULL)
            printf ("%d\n", node->data);
        else
        printf ("%d -> ", node->data);
    }
}


void DisplayReverse(struct node* node){
    if (node == NULL)
        return;
    DisplayReverse(node->next);
    printf ("%d ->", node->data);
}


int sum (struct node* node){
    int sum = 0;
    for (;node!=NULL; node = node->next){
        sum += node->data;
    }
    return sum;
}


int Fmax(struct node* node){
    if (node == NULL) return -1;
    else{
    int max= node->data;
    for (;node!=NULL; node = node->next){
        if (node->data > max)
            max = node->data;
    }
    return max;
    }
}


int Fmin(struct node* node){
     if (node == NULL) return INT16_MIN;
    else{
    int min= node->data;
    for (;node!=NULL; node = node->next){
        if (node->data < min)
            min = node->data;
    }
    return min;
    }
}


int RemoveDuplicate(){
    if (head == NULL) return 0;
    struct node *p=head->next, *q=head;
    while (p!=NULL)
    if (q->data != p->data){
        q=p;
        p=p->next;
    }
    else {
        q->next=p->next;
        if (p==last){
            last = q;
        }
        free(p);
        p=q->next;
    }
    return 1;
}

int ReverseList(){
    if (head == NULL) return 0;
    struct node *p = head, *q =NULL, *r = NULL;
    while (p!=NULL){
        r=q;
        q=p;
        p=p->next;
        q->next=r;
    }
    last = head;
    head = q;
    return 1;
}


int main(){
    int choice,i,x;
    printf("Enter your choice: ");

    do {
        printf("\n1.Insert \n2.Delete \n3.Display \n4.Max value \n5.Min value \n6.Sum of linked list \n7.Remove adjacent duplicates \n8.Reverse \npress 0 to exit.\n");
        scanf("%d", & choice);
        switch (choice) {
            case 1: 
                {printf("\nEnter the data and its position\n(You can press 0 for beginning and -1 for adding after last node): ");
                int val,pos;
                scanf("%d %d", &val, &pos);
                x = Insert(pos, val);
                if (x==0)
                    printf("\nInsertion failed! Invalid position.\n");
                else
                    printf("\nInsertion successful!\n");
                break;}
            case 2: 
                    {printf("\nEnter the position to delete \n");
                     int pos;   
                     scanf("%d", &pos);
                     x=Delete(pos);
                        if (x == -1)
                            printf("\nDeletion failed! Invalid position.\n");
                        else
                            printf("\nDeleted element is: %d\n", x);
                    }
            case 3:
                Display(head);
                break;
            case 6:
                printf("\nSum of linked list is: %d\n", sum(head));
                break;
            case 4:
                printf("\nMax value in linked list is: %d\n", Fmax(head));
                break;
            case 5:
                printf("\nMin value in linked list is: %d\n", Fmin(head));
                break;
            case 0:
                {
                    struct node * freeNode;
                while (head != NULL){
                    freeNode = head;
                    head = head->next;
                    free (freeNode);
                }
                printf("\nExiting...\n");
                break;
                }
            case 7:
                x=RemoveDuplicate();
                if (x==0)
                    printf("\nNo duplicates found or list is empty.\n");
                else
                    printf("\nDuplicates removed successfully!\n");
                break;    
            case 8:
                printf("\n1.Only display in reverse\n2.Reverse the links\n");
                scanf ("%d",&x);
                if (x==1){
                    printf("The linked list is:");
                    DisplayReverse(head);
                    printf("NULL\n");
                }
                else if (x==2){
                    x=ReverseList();
                    if (x==0)
                        printf("\nReversing failed! List is empty.\n");
                    else
                        printf("\nList reversed successfully!\n");
                     }
                else {
                    printf("Wrong input.");
                }
                break;
            default:
                printf("\nInvalid choice! Please try again.\n");

     }
    }while (choice != 0);
    return 0;
}