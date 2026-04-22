/*
Name : Yamen Majdi Rawhi Kharoub
ID : 1220432
Section No. : 3
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct node
{
    int cof;
    int pwr;
    struct node* Next;
    struct node* pre;
};
struct node* L[100];
struct node* sum;
struct node* diff;
struct node* product;

struct node* MakeEmpty(struct node* L);
int IsEmpty(struct node* L);
struct node* Find(int pwr, struct node* L);
void Insert(int cof, int pwr, struct node* L);
void PrintList(struct node* L);
void DeleteList(struct node* L);

void readFile();
void onePeice(char str[], int i);
void decide(char* equ, struct node* L);
void print_all_equ();
void add();
void sub();
void mul();
void printToFile();

char blank[100][50];
int i = 0;

void menu()
{
    printf("Menu :\n");
    printf("1. Load the polynomials file\n");
    printf("2. Print the polynomials\n");
    printf("3. Add the polynomials\n");
    printf("4. Subtract the polynomials\n");
    printf("5. Multiply the polynomials\n");
    printf("6. Print the results to the screen\n");
    printf("7. Print the results to the file\n");
    printf("8. Exit\n");
}

int main()
{
    sum = MakeEmpty(NULL);
    diff = MakeEmpty(NULL);
    product = MakeEmpty(NULL);

    menu();
    int ch;
    while (1)
    {
        printf("Enter your choice : ");
        scanf("%d", &ch);
        switch (ch)
        {
        case 1:
            readFile();
            printf("Loaded From input.txt File\n");
            break;
        case 2:
            print_all_equ();
            break;
        case 3:
            add();
            break;
        case 4:
            sub();
            break;
        case 5:
            mul();
            break;
        case 6:
            printf("Sum of polynomials: ");
            PrintList(sum);
            printf("Difference of polynomials: ");
            PrintList(diff);
            printf("Product of polynomials: ");
            PrintList(product);
            break;
        case 7:
            printToFile();
            break;
        case 8:
            printf("Exiting .. \n");
            exit(0);
        default:
            printf("Invalid choice. Try again.\n");
        }
    }
    return 0;
}

struct node* MakeEmpty(struct node* L)
{
    if (L != NULL)
        DeleteList(L);

    L = (struct node*)malloc(sizeof(struct node));
    struct node* tail = (struct node*)malloc(sizeof(struct node));
    if (L == NULL || tail == NULL)
    {
        printf("Out of memory!\n");
        exit(1);
    }

    L->Next = tail;
    tail->pre = L;
    L->pre = NULL;
    tail->Next = NULL;
    return L;
}

int IsEmpty(struct node* L)
{
    return L->Next == NULL || L->Next->Next == NULL;
}

struct node* Find(int pwr, struct node* L)
{
    struct node* P = L->Next;
    while (P != NULL && P->Next != NULL && P->pwr != pwr)
    {
        P = P->Next;
    }
    return P;
}

void Insert(int cof, int pwr, struct node* L)
{
    struct node* P = L;
    while (P->Next != NULL && P->Next->Next != NULL && P->Next->pwr > pwr)
    {
        P = P->Next;
    }
    struct node* temp = (struct node*)malloc(sizeof(struct node));
    if (temp == NULL)
    {
        printf("Out of memory!\n");
        exit(1);
    }

    temp->cof = cof;
    temp->pwr = pwr;
    temp->Next = P->Next;
    if (P->Next)
        P->Next->pre = temp;
    P->Next = temp;
    temp->pre = P;
}

void PrintList(struct node* L)
{
    struct node* P = L->Next;
    if (IsEmpty(L))
    {
        printf("Empty list\n");
    }
    else
    {
        while (P->Next != NULL)
        {
            printf("%dx^%d", P->cof, P->pwr);
            if (P->Next->Next != NULL)
                printf("+");
            P = P->Next;
        }
        printf("\n");
    }
}

void DeleteList(struct node* L)
{
    struct node* P = L->Next;
    struct node* temp;
    while (P != NULL && P->Next != NULL)
    {
        temp = P->Next;
        free(P);
        P = temp;
    }
    L->Next = NULL;
}

void readFile()
{
    int counter = 0;
    char c;

    FILE* inFile = fopen("input.txt", "r");
    if (inFile == NULL)
    {
        printf("Could not open file.\n");
        return;
    }

    c = fgetc(inFile);
    while (c != EOF)
    {
        if (c != ' ')
        {
            blank[i][counter] = c;
            counter++;
        }
        if (c == '\n')
        {
            blank[i][counter] = '\0';
            onePeice(blank[i], i);
            i++;
            counter = 0;
        }
        c = fgetc(inFile);
    }
    fclose(inFile);
}

void onePeice(char str[], int i)
{
    L[i] = MakeEmpty(NULL);
    char ary[100] = "\0";
    int count = 0;
    char c = str[count];

    while (c != '\0')
    {
        c = str[count];
        if (c == '-')
        {
            strcat(ary, "+-");
            count++;
        }
        else
        {
            strncat(ary, &c, 1);
            count++;
        }
    }

    char* token = strtok(ary, "+");
    while (token != NULL)
    {
        decide(token, L[i]);
        token = strtok(NULL, "+");
    }
}

void decide(char* equ, struct node* L)
{
    int f = 0, p = 0;
    sscanf(equ, "%dx^%d", &f, &p);
    Insert(f, p, L);
}

void print_all_equ()
{
    for (int j = 0; j < i; j++)
    {
        printf("%s\n", blank[j]);
    }
}
void add()
{
    if (!IsEmpty(sum))
        DeleteList(sum);
    for (int j = 0; j < i; j++)
    {
        struct node* temp = L[j]->Next;
        while (temp->Next != NULL)
        {
            struct node* found = Find(temp->pwr, sum);
            if (found == NULL || found->pwr != temp->pwr)
            {
                Insert(temp->cof, temp->pwr, sum);
            }
            else
            {
                found->cof += temp->cof;
                if (found->cof == 0)
                {
                    struct node* prev = found->pre;
                    prev->Next = found->Next;
                    if (found->Next)
                        found->Next->pre = prev;
                    free(found);
                }
            }
            temp = temp->Next;
        }
    }

    printf("The sum of polynomials is: ");
    PrintList(sum);
}
void sub()
{
    if (!IsEmpty(diff))
        DeleteList(diff);

    // Insert the first polynomial
    struct node* temp1 = L[0]->Next;
    while (temp1->Next != NULL)
    {
        Insert(temp1->cof, temp1->pwr, diff);
        temp1 = temp1->Next;
    }

    // Subtract the rest of the polynomials
    for (int j = 1; j < i; j++)
    {
        struct node* temp2 = L[j]->Next;
        while (temp2->Next != NULL)
        {
            struct node* found = Find(temp2->pwr, diff);
            if (found == NULL || found->pwr != temp2->pwr)
            {
                Insert(-temp2->cof, temp2->pwr, diff);
            }
            else
            {
                found->cof -= temp2->cof;
                if (found->cof == 0)
                {
                    struct node* prev = found->pre;
                    prev->Next = found->Next;
                    if (found->Next)
                        found->Next->pre = prev;
                    free(found);
                }
            }
            temp2 = temp2->Next;
        }
    }

    printf("The difference of polynomials is: ");
    PrintList(diff);
}

void mul()
{
    if (!IsEmpty(product))
        DeleteList(product);

    for (int j = 0; j < i; j++)
    {
        struct node* temp1 = L[j]->Next;
        while (temp1->Next != NULL)
        {
            for (int k = j + 1; k < i; k++)
            {
                struct node* temp2 = L[k]->Next;
                while (temp2->Next != NULL)
                {
                    int newCof = temp1->cof * temp2->cof;
                    int newPwr = temp1->pwr + temp2->pwr;
                    struct node* found = Find(newPwr, product);
                    if (found == NULL || found->pwr != newPwr)
                    {
                        Insert(newCof, newPwr, product);
                    }
                    else
                    {
                        found->cof += newCof;
                        if (found->cof == 0)
                        {
                            struct node* prev = found->pre;
                            prev->Next = found->Next;
                            if (found->Next)
                                found->Next->pre = prev;
                            free(found);
                        }
                    }
                    temp2 = temp2->Next;
                }
            }
            temp1 = temp1->Next;
        }
    }

    printf("The product of polynomials is: ");
    PrintList(product);
}

void printToFile()
{
    FILE* outFile = fopen("output.txt", "w");
    if (!outFile)
    {
        printf("Could not open file to write.\n");
        return;
    }

    fprintf(outFile, "Sum of polynomials: ");
    struct node* temp = sum->Next;
    while (temp != NULL && temp->Next != NULL)
    {
        fprintf(outFile, "%dx^%d", temp->cof, temp->pwr);
        if (temp->Next->Next != NULL)
            fprintf(outFile, " + ");
        temp = temp->Next;
    }
    fprintf(outFile, "\n");

    fprintf(outFile, "Difference of polynomials: ");
    temp = diff->Next;
    while (temp != NULL && temp->Next != NULL)
    {
        fprintf(outFile, "%dx^%d", temp->cof, temp->pwr);
        if (temp->Next->Next != NULL)
            fprintf(outFile, " + ");
        temp = temp->Next;
    }
    fprintf(outFile, "\n");

    fprintf(outFile, "Product of polynomials: ");
    temp = product->Next;
    while (temp != NULL && temp->Next != NULL)
    {
        fprintf(outFile, "%dx^%d", temp->cof, temp->pwr);
        if (temp->Next->Next != NULL)
            fprintf(outFile, " + ");
        temp = temp->Next;
    }
    fprintf(outFile, "\n");

    fclose(outFile);
    printf("Result written to output.txt\n");
}
