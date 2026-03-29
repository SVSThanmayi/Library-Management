#include<stdio.h>
#include<string.h>
int displayList(void);
int addBook(void);
int issueBook(void);
int returnBook(void);
int displayIssuedBook(void);
int main() 
{
    int choice;
    do
    {
        printf("\t\t****Menu Bar****\n\n1) Display Books List\n2) Add Books\n3) Issue Books\n4) Return Books\n5) Display Issued Books\n6) Exit\nEnter Your Choice");
        scanf("%d",&choice);
        switch(choice)
        {
            case 1:displayList(); break;
            case 2:addBook(); break;
            case 3:issueBook();
                    break;
            case 4:returnBook();
                    break;
            // case 5:displayIssuedBook();
            //         break;
            case 6:printf("Exiting");
                    break;
            default: printf("Invalid choice");
        }
    }while(choice!=6);
    return 0;
}
int displayList() {
    FILE *fp;
    int id, quantity;
    char title[50], author[50];
    fp=fopen("books.txt","r");
    if(fp==NULL)
    {
        printf("NO books available");
        return 0;
    } 
    printf("\n ID \t Title \t\t Author \t\t Quantity\n");
    while(fscanf(fp,"%d | %[^|] | %[^|] | %d\n",&id,title,author,& quantity)!=EOF)  
    printf("%d\t%s\t%s\t%d\n",id,title,author,quantity);
    fclose(fp);
    return 0;
}

int addBook() {
    FILE *fp;
    int id,quantity;
    char title[50],author[50];
    fp=fopen("books.txt","a");
    printf("Enter Book ID , Title , Author , Quantity");
    scanf("%d",&id);
    scanf(" %[^\n]",title);
    scanf(" %[^\n]",author);
    scanf("%d",&quantity);
    fprintf(fp,"%d | %s | %s | %d\n",id,title,author,quantity);
    fclose(fp);
    printf("Book added successfully");
    return 0;
}

int issueBook() {
    FILE *fp,*temp,*issued;
    int id,no,quantity,found = 0;
    char title[50],author[50];
    char member[50],issueDate[15];
    fp=fopen("books.txt", "r");
    temp=fopen("temp.txt", "w");
    issued=fopen("issued.txt", "a");
    if(fp==NULL) {
        printf("No books available!\n");
        return 0;
    }
    printf("Enter Book ID to Issue: ");
    scanf("%d", &no);
    printf("Enter Member Name: ");
    scanf(" %[^\n]", member);
    printf("Enter Issue Date (DD-MM-YYYY): ");
    scanf("%s", issueDate);
    while (fscanf(fp, "%d | %[^|] | %[^|] | %d\n",&id, title, author, &quantity) != EOF) 
    {
        if (id==no && quantity>0 && found==0) {
            quantity--;
            found = 1;
            fprintf(issued, "\n %d | %s | %s | %s | -\n",id, title, member, issueDate);
        }
        fprintf(temp,"%d | %s | %s | %d\n",id, title, author, quantity);
    }
    fclose(fp);
    fclose(temp);
    fclose(issued);
    remove("books.txt");
    rename("temp.txt", "books.txt");
    if (found)
        printf("Book issued successfully!\n");
    else
        printf("Book not available!\n");
    return 0;

}

int returnBook() {
    FILE *fp,*temp;
    int no, id, found = 0;
    char title[50], member[50], issueDate[15], returnDate[15], oldReturn[15];
    fp=fopen("issued.txt", "r");
    temp=fopen("temp.txt", "w");
    if (fp==NULL) {
        printf("No issued records!\n");
        return 0;
    }
    printf("Enter Book ID to Return: ");
    scanf("%d", &no);
    printf("Enter Return Date (DD-MM-YYYY): ");
    scanf("%s", returnDate);
    while (fscanf(fp, "%d | %[^|] | %[^|] | %[^|] | %s\n",&id, title, member, issueDate, oldReturn) != EOF) {
        if (id==no && strcmp(oldReturn, "-")==0 && found==0) {
            fprintf(temp, "%d | %s | %s | %s | %s\n",id, title, member, issueDate, returnDate);
            found = 1;
        } 
        else {
            fprintf(temp, "%d | %s | %s | %s | %s\n",id, title, member, issueDate, oldReturn);
        }
    }
    fclose(fp);
    fclose(temp);
    remove("issued.txt");
    rename("temp.txt", "issued.txt");
    if (found)
        printf("Book returned successfully!\n");
    else
        printf("Record not found or already returned!\n");
    return 0;
}

int displayIssuedBook() {
    FILE *fp;
    int id;
    char title[50], member[50], issueDate[15], returnDate[15];
    fp = fopen("issued.txt", "r");
    if (fp == NULL) {
        printf("No issued books!\n");
        return 0;
    }
    printf("\nID\tTitle\tMember\tIssue Date\tReturn Date\n");
    while (fscanf(fp, "%d | %[^|] | %[^|] | %[^|] | %s\n",&id, title, member, issueDate, returnDate) != EOF) {
        printf("%d\t%s\t%s\t%s\t%s\n",id, title, member, issueDate, returnDate);
    }
    fclose(fp);
    return 0;
}