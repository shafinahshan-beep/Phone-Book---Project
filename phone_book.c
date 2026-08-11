#include<stdio.h>
#include<string.h>

typedef struct 
{
  char name[50];
  char number[50];    // This will help me type down contacts without repeating 'struct' 
} Contact;

void addContact(Contact Book[], int *count);       // We added a pointer because after adding a contact the total number contact increases. So poiter helps to modify them 
void deleteContact(Contact Book[], int *count);
void displayContacts(Contact Book[], int count);
void searchContact(Contact Book[], int count);   // Function Prototypes

int main() {

    Contact phoneBook[10];
    int contactCount = 0;

    int choice = 0;

    do{
        printf("\nSelect an option:\n");
        printf("\n1. Contacts\n");
        printf("2. Save a Contact\n");
        printf("3. Delete a Contact\n");
        printf("4. Search Contact\n");
        printf("5. Exit\n");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            displayContacts(phoneBook, contactCount);
            break;
        case 2:
            addContact(phoneBook, &contactCount);
            break;
        case 3:
            deleteContact(phoneBook, &contactCount);
            break;
        case 4:
            searchContact(phoneBook, contactCount);
            break;
        case 5:
            printf("\nGoodbye!\n");   
            break; 

        default:
            printf("\nInvalid choice! PLease select 1-4\n");
          break;
        }
   
    }while(choice != 5);

    return 0;
}

void addContact(Contact Book[], int *count){

    if (*count >= 10) {
        printf("\nContact Stoarage is Full! Cannot add more contacts.\n");
        return;
    }

    while (getchar() != '\n');   // To elliminate the new line buffer from the 'scanf' 
    
    printf("Enter contact name: ");
    fgets(Book[*count].name, 50, stdin);
    Book[*count].name[strcspn(Book[*count].name, "\n")] = '\0';   // '\0' is the null terminator

    printf("Enter the number: ");
    fgets(Book[*count].number, 50, stdin);      // here the dot operator (.) let us access members from struct [e.g. name, number]
    Book[*count].number[strcspn(Book[*count].number, "\n")] = '\0';

    (*count)++;

    printf("Contact Added Successfully!\n");
}

void displayContacts(Contact Book[], int count){

    if(count == 0){
      printf("\nYou have no contact!\n");
      return;
    }

    printf("\nContact List:\n");

    for (int i = 0; i < count; i++)
    {
        printf("%d %s - %s\n", i + 1, Book[i].name, Book[i].number);
    }
    
    printf("\nTotal Contacts: %d\n", count);
}

void searchContact(Contact Book[], int count){

    if(count == 0){
      printf("\nYou have no contact!Nothing to search.\n");
      return;
    }

    char searchName[50];

    while (getchar() != '\n');

    printf("Enter a name for search: ");
    fgets(searchName, 50, stdin);
    searchName[strcspn(searchName, "\n")] = '\0';      // To remove the new line buffer

    int found = 0;                                     // A variable to find output from the search

    for(int i = 0; i < count; i++){
        if (strcmp(Book[i].name, searchName) == 0){
            printf("\nContact Found!\n");
            printf("Name: %s\n", Book[i].name);
            printf("Number: %s\n", Book[i].number);   // We did not use else because evry time the operation fails it will print the comment 
            found = 1;                                // That means if we had 10 contact it will show the comment 9 times
            break;
      }
    }
    
    if (found == 0){
        printf("\nSorry, no one was found with the name '%s'.\n", searchName);
    }
}

void deleteContact(Contact Book[], int *count){
    if(*count == 0){
        printf("\nYour Contact List is Epmty!\n");
        return;
    }

    char deleteName[50];

    while (getchar() != '\n');

    printf("Enter contact name you want to delete: ");
    fgets(deleteName, 50, stdin);
    deleteName[strcspn(deleteName, "\n")] = '\0';

    int found = 0;

    for(int i = 0; i < *count; i++){
       if (strcmp(Book[i].name, deleteName) == 0){
          found = 1;

          for(int j = i; j < *count - 1; j++){
              Book[j] = Book[j + 1];
          }

          (*count)--;

          printf("\nContact has been succesfully deleted!\n", deleteName);
          break;
       }

    }

    if (found == 0){
        printf("\nSorry no contact was found with the name '%s'.\n", deleteName);
    } 
}
