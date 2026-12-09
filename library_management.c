#include <stdio.h>
#include <string.h>

#define MAX 100
#define FILE_NAME "books.txt"

struct Book
{
    int id;
    char title[50];
    char author[50];
    int total;
    int issued;
};

struct Book books[MAX];
int count = 0;

void saveBooks()
{
    FILE *fp = fopen(FILE_NAME, "w");
    int i;

    if (fp == NULL)
    {
        printf("\nFile saving failed!");
        return;
    }

    for (i = 0; i < count; i++)
    {
        fprintf(fp, "%d|%s|%s|%d|%d\n",
                books[i].id, books[i].title,
                books[i].author, books[i].total,
                books[i].issued);
    }

    fclose(fp);
}

void loadBooks()
{
    FILE *fp = fopen(FILE_NAME, "r");

    if (fp == NULL)
        return;

    count = 0;

    while (count < MAX &&
           fscanf(fp, "%d|%49[^|]|%49[^|]|%d|%d\n",
                  &books[count].id, books[count].title,
                  books[count].author, &books[count].total,
                  &books[count].issued) == 5)
    {
        count++;
    }

    fclose(fp);
}

void addBook()
{
    if (count >= MAX)
    {
        printf("\nLibrary is full!");
        return;
    }

    printf("\nEnter Book ID: ");
    scanf("%d", &books[count].id);

    printf("Enter Book Title: ");
    scanf(" %49[^\n]", books[count].title);

    printf("Enter Author Name: ");
    scanf(" %49[^\n]", books[count].author);

    printf("Enter Total Copies: ");
    scanf("%d", &books[count].total);

    if (books[count].total < 1)
    {
        printf("\nInvalid number of copies!");
        return;
    }

    books[count].issued = 0;
    count++;
    saveBooks();

    printf("\nBook Added Successfully!");
}

void displayBooks()
{
    int i;

    if (count == 0)
    {
        printf("\nNo books available!");
        return;
    }

    printf("\n--------------- BOOK DETAILS ---------------\n");
    printf("ID TITLE              AUTHOR          TOTAL AVAILABLE\n");

    for (i = 0; i < count; i++)
    {
        printf("%-4d %-20s %-15s %-6d %d\n",
               books[i].id, books[i].title,
               books[i].author, books[i].total,
               books[i].total - books[i].issued);
    }
}

int findBook(int id)
{
    int i;

    for (i = 0; i < count; i++)
    {
        if (books[i].id == id)
            return i;
    }

    return -1;
}

void searchBook()
{
    int id, pos;

    printf("\nEnter Book ID to Search: ");
    scanf("%d", &id);

    pos = findBook(id);

    if (pos == -1)
    {
        printf("\nBook Not Found!");
    }
    else
    {
        printf("\nBook Found!");
        printf("\nBook ID     : %d", books[pos].id);
        printf("\nTitle       : %s", books[pos].title);
        printf("\nAuthor      : %s", books[pos].author);
        printf("\nTotal Copies: %d", books[pos].total);
        printf("\nAvailable   : %d",
               books[pos].total - books[pos].issued);
    }
}

void issueBook()
{
    int id, pos;

    printf("\nEnter Book ID to Issue: ");
    scanf("%d", &id);

    pos = findBook(id);

    if (pos == -1)
    {
        printf("\nBook Not Found!");
    }
    else if (books[pos].issued >= books[pos].total)
    {
        printf("\nNo Copies Available!");
    }
    else
    {
        books[pos].issued++;
        saveBooks();
        printf("\nBook Issued Successfully!");
    }
}

void returnBook()
{
    int id, pos;

    printf("\nEnter Book ID to Return: ");
    scanf("%d", &id);

    pos = findBook(id);

    if (pos == -1)
    {
        printf("\nBook Not Found!");
    }
    else if (books[pos].issued == 0)
    {
        printf("\nNo Issued Copy to Return!");
    }
    else
    {
        books[pos].issued--;
        saveBooks();
        printf("\nBook Returned Successfully!");
    }
}

int main()
{
    int choice;

    loadBooks();

    printf("\n========================================");
    printf("\n   LIBRARY MANAGEMENT SYSTEM");
    printf("\n========================================");

    do
    {
        printf("\n\n--------------- MAIN MENU ---------------");
        printf("\n1. Add New Book");
        printf("\n2. Display All Books");
        printf("\n3. Search Book");
        printf("\n4. Issue Book");
        printf("\n5. Return Book");
        printf("\n6. Exit");
        printf("\n-----------------------------------------");
        printf("\nEnter Your Choice: ");

        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                addBook();
                break;

            case 2:
                displayBooks();
                break;

            case 3:
                searchBook();
                break;

            case 4:
                issueBook();
                break;

            case 5:
                returnBook();
                break;

            case 6:
                printf("\nThank You! Visit Again.");
                break;

            default:
                printf("\nInvalid Choice! Try Again.");
        }

    } while (choice != 6);

    return 0;
}
