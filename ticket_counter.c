#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX 20

// Customer structure
struct Customer
{
    int id;
    char name[30];
    int anger;
};

// Question structure
struct Question
{
    char question[100];
    char option1[50];
    char option2[50];
    char option3[50];
    char answer;
};

// Queue and Question Bank
struct Customer queue[MAX];
struct Question q[MAX];

int front = -1, rear = -1;
int qCount = 0;

int score = 0;
int sold = 0;
int lives = 3;

// Function to add customer (ENQUEUE)
void addCustomer()
{
    int id;

    if (rear == MAX - 1)
    {
        printf("\nQueue is full!");
        return;
    }

    if (front == -1)
        front = 0;

    rear++;

    printf("\nEnter Customer ID: ");
    scanf("%d", &id);

    queue[rear].id = id;

    printf("Enter Customer Name: ");
    scanf(" %29[^\n]", queue[rear].name);

    queue[rear].anger = 0;

    printf("\nCustomer added successfully!");
}

// Function to display customers
void displayCustomers()
{
    int i;

    if (front == -1)
    {
        printf("\nQueue is empty!");
        return;
    }

    printf("\n--- Customer Queue (FIFO) ---\n");

    for (i = front; i <= rear; i++)
    {
        printf("\nID: %d", queue[i].id);
        printf("\nName: %s", queue[i].name);
        printf("\nAnger: %d/3\n", queue[i].anger);
    }
}

// Function to remove customer (DEQUEUE)
void removeCustomer()
{
    int i;

    if (front == -1)
    {
        printf("\nQueue is empty!");
        return;
    }

    printf("\nCustomer %s removed.", queue[front].name);

    for (i = front; i < rear; i++)
    {
        queue[i] = queue[i + 1];
    }

    rear--;

    if (rear == -1)
        front = -1;
}

// Function to update customer
void updateCustomer()
{
    int id, i;

    printf("\nEnter Customer ID to update: ");
    scanf("%d", &id);

    for (i = front; i <= rear && front != -1; i++)
    {
        if (queue[i].id == id)
        {
            printf("Enter new name: ");
            scanf(" %29[^\n]", queue[i].name);

            printf("\nCustomer updated successfully!");
            return;
        }
    }

    printf("\nCustomer not found!");
}

// Function to delete customer
void deleteCustomer()
{
    int id, i, j;

    printf("\nEnter Customer ID to delete: ");
    scanf("%d", &id);

    for (i = front; i <= rear && front != -1; i++)
    {
        if (queue[i].id == id)
        {
            for (j = i; j < rear; j++)
                queue[j] = queue[j + 1];

            rear--;

            if (rear == -1)
                front = -1;

            printf("\nCustomer deleted successfully!");
            return;
        }
    }

    printf("\nCustomer not found!");
}

// Function to add question
void addQuestion()
{
    if (qCount == MAX)
    {
        printf("\nQuestion bank is full!");
        return;
    }

    printf("\nEnter Question: ");
    scanf(" %99[^\n]", q[qCount].question);

    printf("Enter Option A: ");
    scanf(" %49[^\n]", q[qCount].option1);

    printf("Enter Option B: ");
    scanf(" %49[^\n]", q[qCount].option2);

    printf("Enter Option C: ");
    scanf(" %49[^\n]", q[qCount].option3);

    printf("Enter Correct Answer (A/B/C): ");
    scanf(" %c", &q[qCount].answer);

    qCount++;

    printf("\nQuestion added successfully!");
}

// Function to display questions
void displayQuestions()
{
    int i;

    if (qCount == 0)
    {
        printf("\nNo questions available!");
        return;
    }

    for (i = 0; i < qCount; i++)
    {
        printf("\nQuestion %d: %s", i + 1, q[i].question);
        printf("\nA. %s", q[i].option1);
        printf("\nB. %s", q[i].option2);
        printf("\nC. %s", q[i].option3);
        printf("\nCorrect Answer: %c\n", q[i].answer);
    }
}

// Function to update question
void updateQuestion()
{
    int n;

    displayQuestions();

    if (qCount == 0)
        return;

    printf("\nEnter Question Number to update: ");
    scanf("%d", &n);

    if (n < 1 || n > qCount)
    {
        printf("\nInvalid Question Number!");
        return;
    }

    n--;

    printf("Enter new Question: ");
    scanf(" %99[^\n]", q[n].question);

    printf("Enter Option A: ");
    scanf(" %49[^\n]", q[n].option1);

    printf("Enter Option B: ");
    scanf(" %49[^\n]", q[n].option2);

    printf("Enter Option C: ");
    scanf(" %49[^\n]", q[n].option3);

    printf("Enter Correct Answer (A/B/C): ");
    scanf(" %c", &q[n].answer);

    printf("\nQuestion updated successfully!");
}

// Function to delete question
void deleteQuestion()
{
    int n, i;

    displayQuestions();

    if (qCount == 0)
        return;

    printf("\nEnter Question Number to delete: ");
    scanf("%d", &n);

    if (n < 1 || n > qCount)
    {
        printf("\nInvalid Question Number!");
        return;
    }

    for (i = n - 1; i < qCount - 1; i++)
        q[i] = q[i + 1];

    qCount--;

    printf("\nQuestion deleted successfully!");
}

// Function to serve customer (GAME)
void serveCustomer()
{
    char ans;
    int n;

    if (front == -1)
    {
        printf("\nNo customers waiting!");
        return;
    }

    if (qCount == 0)
    {
        printf("\nPlease add questions first!");
        return;
    }

    printf("\nCustomer: %s", queue[front].name);

    n = rand() % qCount;

    printf("\n\n%s\n", q[n].question);
    printf("\nA. %s", q[n].option1);
    printf("\nB. %s", q[n].option2);
    printf("\nC. %s", q[n].option3);

    printf("\n\nEnter your answer: ");
    scanf(" %c", &ans);

    if (ans >= 'a' && ans <= 'z')
        ans = ans - 32;

    if (ans == q[n].answer)
    {
        printf("\nCorrect Answer!");
        printf("\nTicket Sold Successfully!");

        score += 10;
        sold++;

        removeCustomer();
    }
    else
    {
        printf("\nWrong Answer!");

        queue[front].anger++;

        printf("Customer Anger: %d/3",
               queue[front].anger);

        if (queue[front].anger >= 3)
        {
            printf("\nCustomer left angrily!");

            lives--;

            removeCustomer();
        }
    }

    printf("\nLives Remaining: %d", lives);
}

// Function to display score
void displayScore()
{
    printf("\n--------- GAME STATUS ---------");
    printf("\nScore: %d", score);
    printf("\nTickets Sold: %d", sold);
    printf("\nLives Remaining: %d", lives);
    printf("\n-------------------------------");
}

// Main function
int main()
{
    int choice;

    srand(time(NULL));

    // Initial question bank
    strcpy(q[0].question, "Which data structure follows FIFO?");
    strcpy(q[0].option1, "Stack");
    strcpy(q[0].option2, "Queue");
    strcpy(q[0].option3, "Tree");
    q[0].answer = 'B';

    strcpy(q[1].question, "Which data structure follows LIFO?");
    strcpy(q[1].option1, "Queue");
    strcpy(q[1].option2, "Array");
    strcpy(q[1].option3, "Stack");
    q[1].answer = 'C';

    strcpy(q[2].question, "Which operation inserts an element in Queue?");
    strcpy(q[2].option1, "Push");
    strcpy(q[2].option2, "Enqueue");
    strcpy(q[2].option3, "Pop");
    q[2].answer = 'B';

    qCount = 3;

    do
    {
        printf("\n\n================================");
        printf("\n       TICKET COUNTER GAME");
        printf("\n================================");

        printf("\n1. Add Customer");
        printf("\n2. Display Customers");
        printf("\n3. Update Customer");
        printf("\n4. Delete Customer");
        printf("\n5. Add Question");
        printf("\n6. Display Questions");
        printf("\n7. Update Question");
        printf("\n8. Delete Question");
        printf("\n9. Serve Customer");
        printf("\n10. Display Score");
        printf("\n11. Exit");

        printf("\n\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                addCustomer();
                break;

            case 2:
                displayCustomers();
                break;

            case 3:
                updateCustomer();
                break;

            case 4:
                deleteCustomer();
                break;

            case 5:
                addQuestion();
                break;

            case 6:
                displayQuestions();
                break;

            case 7:
                updateQuestion();
                break;

            case 8:
                deleteQuestion();
                break;

            case 9:
                if (lives > 0)
                {
                    serveCustomer();

                    if (lives == 0)
                        printf("\nGAME OVER!");
                    else if (front == -1)
                        printf("\nYOU WIN! All customers served!");
                }
                else
                {
                    printf("\nGAME OVER! No lives remaining.");
                }
                break;

            case 10:
                displayScore();
                break;

            case 11:
                printf("\nThank you for playing!");
                break;

            default:
                printf("\nInvalid choice!");
        }

    } while (choice != 11);

    return 0;
}