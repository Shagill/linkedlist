#include <stdio.h>
#include <stdlib.h>

struct node {
    struct node *prev;
    int data;
    struct node *next;
};

int Insert(struct node **head, struct node **last, int val, int pos){
    struct node *newNode = (struct node*)malloc(sizeof(struct node));
    if (!newNode || pos < -1 || pos == 0){
        free (newNode);
        return 0;
    }

    if (*head == NULL && pos > 1){
        free (newNode);
        return 0;
    }

    newNode -> data = val;

    if (pos == 1){
        if (*head == NULL){
            *head = newNode;
            newNode -> prev = newNode -> next = NULL;
            *last = *head;
            return 1;  
        }else{
        (*head) -> prev = newNode;
        newNode -> next = *head;
        newNode -> prev = NULL;
        *head = newNode;
        return 1;
        }
    }

    else if (pos == -1){
        if (*head == NULL){
            *head = newNode;
            newNode -> prev = newNode -> next = NULL;
            *last = *head;
            return 1;  
        }else{
            newNode -> next = (*last) -> next;
            newNode -> prev = *last;
            (*last) -> next = newNode;
            *last = newNode;
            return 1;
        }
    }

    else {
        struct node *p = *head;
        for (int i=0 ; i<pos-2 && p!=NULL ; i++){
            p = p -> next;
        }if(p == NULL){
            free (newNode);
            return 0;
        }else{
            newNode->next = p->next;
            newNode->prev = p;
            if(p->next != NULL){p->next->prev = newNode;}
            p->next = newNode;
            if (p == *last){*last = newNode;}
            return 1;
        }
    }

}

int Delete (struct node **head, struct node **last, int pos, int *val){
    if (*head == NULL || pos < -1 || pos == 0) return 0;

    if (pos == -1){
        struct node *q = *last;
         if (*head == *last){
            *head = NULL;
            *last = NULL;
            *val = q -> data;
            free (q);
            return 1;
        }
        *last = (*last) -> prev;
        (*last) -> next = NULL;
        *val = q -> data;
        free (q);
        return 1;
    } 

    else if (pos == 1){
        struct node *q = *head;
        if (*head == *last){
            *head = NULL;
            *last = NULL;
            *val = q -> data;
            free (q);
            return 1;
        }
        *head = (*head) -> next;
        (*head) -> prev = NULL;
        *val = q -> data;
        free (q);
        return 1;
    }

    else {
        struct node *q = *head;
        for (int i=0; i<pos-1 && q!=NULL; i++){
            q = q->next;
        }if (q!=NULL){
            q -> prev -> next = q -> next;
            if (q -> next != NULL) q -> next -> prev = q -> prev;
            *val = q -> data;
            if (q == *last) {
                *last = q -> prev;
            }
            free (q);
            return 1;
        }else{
            return 0;
           }        
    }
}

int Display (struct node *head){
    if(head == NULL) return 0;
    else {
        struct node *p = head;
        while (p != NULL){
            if (p->next == NULL){
                printf(" %d", p->data);
                p = p->next;
            }else{
                printf(" %d ->", p->data);
                p = p->next;
            }
        }
    }
    return 1;
}

int main (){
    int choice,x,val,pos;
    struct node *head=NULL, *last = NULL;
    printf("\nHere is the Doubly Linked List menu: ");
    
    do{
        printf("\nEnter your choice : \n1.Insert \n2.Delete \n3.Display \n0.Exit\n");
        scanf("%d", &choice);
        switch (choice){
            default :
                printf("\nInvalid choice,try again\n");
                break;

            case 1:
                printf("\nInsert options: \n1.Insert at beginning \n2.Insert at position \n3.Insert at end\n");
                scanf("%d", &x);
                switch (x){
                    default : 
                        printf("\nWrong option choosen, try again.\n");
                        break;
                    case 1:
                        {
                            printf("\nEnter value to insert at beginning: ");
                            scanf ("%d", &val);
                            x=Insert(&head, &last, val, 1);
                            if (x==0)
                                printf("\nInsertion failed! Check the position.\n");
                            else
                                printf("\nInsertion successful!\n");
                        }
                        break;
                    case 2:
                        {
                            printf("\nEnter value and position to insert: ");
                            scanf ("%d %d", &val, &pos);
                            x=Insert(&head, &last, val, pos);
                            if (x==0)
                                printf("\nInsertion failed! Check the position.\n");
                            else
                                printf("\nInsertion successful!\n");
                        }
                        break;
                    case 3:  
                        {
                            printf("\nEnter value to insert at end: ");
                            scanf ("%d", &val);
                            x=Insert(&head, &last, val, -1);
                            if (x==0)
                                printf("\nInsertion failed! Check the position.\n");
                            else
                                printf("\nInsertion successful!\n");
                        }
                        break;     
                }
                break;
            
            case 2: 
                printf("\nEnter the position to delete (press -1 for last node): ");
                scanf("%d", &pos);
                x = Delete (&head,&last,pos,&val);
                if (x == 0) printf("\nDeletion failed! Check the position.\n");
                else printf("\nDeletion successful! Deleted value is %d\n", val);
                break;
                
            case 3:
                x = Display (head);
                if (x == 0) printf("\nThe list is empty.\n");
                break;
            
            case 0:
                while(head != NULL){
                    struct node *p = head;
                    head = head -> next;
                    free (p);
                }
                break;
        }
    }while (choice != 0);
    return 0;
}