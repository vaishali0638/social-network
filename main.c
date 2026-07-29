#include <stdio.h>
#include <string.h>

#define MAX_USERS 20
#define MAX_FRIENDS 20

// User Structure
struct User
{
    char name[30];
    int friends[MAX_FRIENDS];
    int friendCount;
};

// Queue Structure (For BFS)
struct Queue
{
    int data[MAX_USERS];
    int front;
    int rear;
};

// Global Variables
struct User users[MAX_USERS];
int totalUsers = 0;

// Search User
int searchUser(char name[])
{
    for(int i = 0; i < totalUsers; i++)
    {
        if(strcmp(users[i].name, name) == 0)
        {
            return i;
        }
    }

    return -1;
}

// Queue Functions
void initializeQueue(struct Queue *q)
{
    q->front = 0;
    q->rear = -1;
}

int isEmpty(struct Queue *q)
{
    return q->front > q->rear;
}

void enqueue(struct Queue *q, int value)
{
    q->rear++;
    q->data[q->rear] = value;
}

int dequeue(struct Queue *q)
{
    int value = q->data[q->front];
    q->front++;

    return value;
}

// Add User
void addUser()
{
    if(totalUsers == MAX_USERS)
    {
        printf("\nUser Limit Reached!\n");
        return;
    }

    printf("\nEnter User Name: ");
    scanf("%s", users[totalUsers].name);

    users[totalUsers].friendCount = 0;

    totalUsers++;

    printf("\nUser Added Successfully!\n");
}

// Display All Users
void displayUsers()
{
    if(totalUsers == 0)
    {
        printf("\nNo Users Available!\n");
        return;
    }

    printf("\n========= USERS =========\n");

    for(int i = 0; i < totalUsers; i++)
    {
        printf("%d. %s\n", i + 1, users[i].name);
    }
}
// Add Friendship
void addFriendship()
{
    char user1[30];
    char user2[30];

    printf("\nEnter First User: ");
    scanf("%s", user1);

    printf("Enter Second User: ");
    scanf("%s", user2);

    int index1 = searchUser(user1);
    int index2 = searchUser(user2);

    if(index1 == -1 || index2 == -1)
    {
        printf("\nOne or Both Users Not Found!\n");
        return;
    }

    users[index1].friends[users[index1].friendCount] = index2;
    users[index1].friendCount++;

    users[index2].friends[users[index2].friendCount] = index1;
    users[index2].friendCount++;

    printf("\nFriendship Added Successfully!\n");
}

// Display Network
void displayNetwork()
{
    if(totalUsers == 0)
    {
        printf("\nNo Users Available!\n");
        return;
    }

    printf("\n========== SOCIAL NETWORK ==========\n");

    for(int i = 0; i < totalUsers; i++)
    {
        printf("\n%s : ", users[i].name);

        if(users[i].friendCount == 0)
        {
            printf("No Friends");
        }

        for(int j = 0; j < users[i].friendCount; j++)
        {
            int friendIndex = users[i].friends[j];

            printf("%s ", users[friendIndex].name);
        }

        printf("\n");
    }
}

// Mutual Friends[]
void mutualFriends()
{
    char user1[30];
    char user2[30];

    printf("\nEnter First User: ");
    scanf("%s", user1);

    printf("Enter Second User: ");
    scanf("%s", user2);

    int index1 = searchUser(user1);
    int index2 = searchUser(user2);

    if(index1 == -1 || index2 == -1)
    {
        printf("\nUser Not Found!\n");
        return;
    }

    printf("\nMutual Friends:\n");

    int found = 0;

    for(int i = 0; i < users[index1].friendCount; i++)
    {
        int friend1 = users[index1].friends[i];

        for(int j = 0; j < users[index2].friendCount; j++)
        {
            int friend2 = users[index2].friends[j];

            if(friend1 == friend2)
            {
                printf("%s\n", users[friend1].name);
                found = 1;
            }
        }
    }

    if(found == 0)
    {
        printf("No Mutual Friends.\n");
    }
}
// Shortest Connection using BFS
void shortestConnection()
{
    char start[30];
    char end[30];

    printf("\nEnter Start User: ");
    scanf("%s", start);

    printf("Enter End User: ");
    scanf("%s", end);

    int startIndex = searchUser(start);
    int endIndex = searchUser(end);

    if(startIndex == -1 || endIndex == -1)
    {
        printf("\nUser Not Found!\n");
        return;
    }

    struct Queue q;
    initializeQueue(&q);

    int visited[MAX_USERS] = {0};
    int parent[MAX_USERS];

    for(int i = 0; i < MAX_USERS; i++)
    {
        parent[i] = -1;
    }

    enqueue(&q, startIndex);
    visited[startIndex] = 1;

    while(!isEmpty(&q))
    {
        int current = dequeue(&q);

        if(current == endIndex)
        {
            break;
        }

        for(int i = 0; i < users[current].friendCount; i++)
        {
            int next = users[current].friends[i];

            if(!visited[next])
            {
                visited[next] = 1;
                parent[next] = current;
                enqueue(&q, next);
            }
        }
    }

    if(!visited[endIndex])
    {
        printf("\nNo Connection Found!\n");
        return;
    }

    int path[MAX_USERS];
    int count = 0;

    for(int v = endIndex; v != -1; v = parent[v])
    {
        path[count++] = v;
    }

    printf("\nShortest Connection:\n");

    for(int i = count - 1; i >= 0; i--)
    {
        printf("%s", users[path[i]].name);

        if(i != 0)
        {
            printf(" -> ");
        }
    }

    printf("\n");
}
int main()
{
    int choice;

    while(1)
    {
        printf("\n===============================\n");
        printf("   SOCIAL NETWORK SIMULATOR\n");
        printf("===============================\n");
        printf("1. Add User\n");
        printf("2. Add Friendship\n");
        printf("3. Display Users\n");
        printf("4. Display Network\n");
        printf("5. Mutual Friends\n");
        printf("6. Shortest Connection\n");
        printf("7. Exit\n");

        printf("\nEnter Choice: ");
        scanf("%d",&choice);

        switch(choice)
        {
            case 1:
                addUser();
                break;

            case 2:
                addFriendship();
                break;

            case 3:
                displayUsers();
                break;

            case 4:
                displayNetwork();
                break;

            case 5:
                mutualFriends();
                break;

            case 6:
                shortestConnection();
                break;

            case 7:
                printf("\nThank You!\n");
                return 0;

            default:
                printf("\nInvalid Choice!\n");
        }
    }

    return 0;
}