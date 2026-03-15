#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *next;
};

int Length(struct node *head){
    if (head == NULL) return 0;
    int length=1;
        struct node *x=head->next;
        while (x!=head){   
            length++;
            x=x->next;
        }
        return length; 
}

void Display (struct node *head){
    if (head == NULL){
        printf("The linked list is empty.\n");
        return;
    }
    struct node *p = head;
    do{
        if(p->next==head){
            printf("%d\n",p->data);
            p=p->next;
        }
        else{
            printf("%d ->", p->data);
            p=p->next;
        }
    }while(p!=head);
    return;
}


int Insert(struct node **head,int val,int pos){
    struct node *new = (struct node*) malloc (sizeof (struct node));
    int len;
    if(!new || pos <0){
        free(new);
        return 0;
    }

    if (*head == NULL && pos >0){
        free(new);
        return 0;
    }
    struct node *p=*head;

    if (pos > (len=Length(*head))){
        pos = pos % (len+1);
    }

    new->data=val;
    if (pos == 0){
        if (*head == NULL){
        *head = new;
        new->next = new;
        return 1;
        }else{
            while(p->next!= *head) p=p->next;
            p->next = new;
            new->next = *head;
            *head = new;
            return 1;
        }
    }
    
    else {
        for (int i=0; i<pos-1 ; i++){
            p=p->next;
        }   
        new->next=p->next;
        p->next=new;
        return pos;
    }
}


int Delete (struct node **head, int pos){
    if (*head == NULL || pos <= 0 || pos > Length (*head)){
        printf("\nCheck the position entered or the linked list is empty.\n");
        return 0;
    }

    struct node *p = *head,*q;
    if (pos == 1 && p!=p->next){
        while (p->next != *head){
            p=p->next;
        }q=p->next;
        p->next=q->next;
        *head = (*head)->next;
        free (q);
        printf("\nHead node deleted.\n");
        return 1;
    }

    else if (pos == 1 && p == p->next){
        free(p);
        *head = NULL;
        printf("\nHead node deleted.\n");
        return 1;
    }
    else{
        for (int i=0; i<pos-2; i++){
            p=p->next;
        }
        q=p->next;
        p->next=q->next;
        free(q);
        printf("\nNode at position %d deleted.\n", pos);
        return 1;
    }
}



int main (){
    printf("Here is the Circular Linked List Menu :\n");
    int choice,x,val,pos;
    struct node *head=NULL;
    
    do {
        printf("Enter your choice : \n1.Insert \n2.Delete \n3.Display \n4.Length \npress 0 to Exit\n");
        scanf("%d", &choice);
        switch (choice){
            
            case 1:
                printf("\nEnter value and position for node :\n");
                scanf("%d %d", &val, &pos);
                x=Insert(&head, val, pos);
                if (x==0)printf("\nNode insertion failed.\n"); 
                else printf("\nNode inserted successfully at position %d.\n", x);
                break;
            
            case 2:
                printf("Enter the position of node to be deleted (first index = 1): ");
                scanf("%d",&pos);
                x=Delete(&head,pos);
                if (x==0)printf("\nNode deletion failed.\n");
                else printf("\nNode deleted successfully.\n");
                break;

            case 3:
                Display(head);
                break;

            case 4:
                x=Length(head);
                if(x==0)printf("\nThe linked list is empty, or there is an error.\n");
                else printf("\nLength of list is %d\n", x);
                break;
            
            case 0:
                {
                    if (head != NULL){
                        struct node *freeNode =head->next;
                        while(freeNode != head){
                            struct node *temp = freeNode;
                            freeNode = freeNode->next;
                            free(temp);
                        }
                        free(head);
                        head = NULL;
                    }
                    printf("Exiting...");
                }
                break;
            
            default : 
                printf("Wrong option choosen, Choose wisely...");
                break;
        }

    }while (choice != 0);
    
    return 0;
}