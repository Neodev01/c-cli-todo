#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TASKS 100
#define MAX_LEN 100

typedef struct
{
    char description[MAX_LEN];
    int completed;
} Task;

Task tasks[MAX_TASKS];
int taskCount = 0;

void addTask(char *desc);
void listTasks();
void saveToFile();
void loadFromFile();

int main()
{
    loadFromFile();

    int choice;
    char input[MAX_LEN];

    while (1)
    {
        printf("\n1. Add Task\n");
        printf("2. List Tasks\n");
        printf("3. Exit\n");
        printf("Choice: ");
        scanf("%d", &choice);
        getchar(); // consume newline

        switch (choice)
        {
        case 1:
            printf("Enter task: ");
            fgets(input, MAX_LEN, stdin);
            input[strcspn(input, "\n")] = 0;
            addTask(input);
            break;
        case 2:
            listTasks();
            break;
        case 3:
            saveToFile();
            exit(0);
        }
    }
}

void addTask(char *desc)
{
    if (taskCount >= MAX_TASKS)
    {
        printf("Task limit reached. \n");
        return;
    }
    strcpy(tasks[taskCount].description, desc);
    tasks[taskCount].completed = 0;
    taskCount++;
}

void listTasks()
{
    for (int i = 0; i < taskCount; i++)
    {
        printf("%d. [%s] %s\n",
               i + 1,
               tasks[i].completed ? "x" : " ",
               tasks[i].description);
    }
}

void saveToFile()
{
    FILE *file = fopen("tasks.txt", "w");
    if (!file)
        return;

    for (int i = 0; i < taskCount; i++)
    {
        fprintf(file, "%d|%s\n",
                i + 1,
                tasks[i].completed,
                tasks[i].description);
    }
    fclose(file);
}

void loadFromFile()
{
    FILE *file = fopen("tasks.txt", "r");
    if (!file)
        return;

    char line[MAX_LEN * 2];
    // while (fscanf(file, "%d|%[^\n]\n",
    while (fgets(line, sizeof(line), file))
    {
        if (sscanf(line, "%d|%[^\n]",
                   &tasks[taskCount].completed,
                   tasks[taskCount].description) == 2)
        {
            taskCount++;
        }
    }
    fclose(file);
}

// Features
// - Edit task
// - Check task
// - Delete task