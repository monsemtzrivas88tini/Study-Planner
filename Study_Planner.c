/*
Name: Monserrat Martinez
Date: 12 / 06 / 2026
*/

#include <stdio.h>
#include <string.h>

struct Task
{
    char name[100];
    char subject[50];
    char dueDate[20];
    int completed;
};

void loadTasks( struct Task tasks[], int *count );
void saveTasks( struct Task tasks[], int count );
void addTask( struct Task tasks[], int *count );
void viewTasks( struct Task tasks[], int count );
void completeTask( struct Task tasks[], int count );
void deleteTask( struct Task tasks[], int *count );
void searchTask( struct Task tasks[], int count );

int main( void )
{
    struct Task tasks[100];
    int option;
    int count = 0;

    loadTasks( tasks, &count );

    do
    {
        printf( "\n========== STUDY PLANNER ==========\n" );
        printf( "1. Add Task\n" );
        printf( "2. View All Tasks\n" );
        printf( "3. Mark Task as Completed\n" );
        printf( "4. Delete Task\n" );
        printf( "5. Search Task\n" );
        printf( "6. Save Tasks\n" );
        printf( "7. Exit\n" );
        printf( "Select an option: " );
        scanf( "%d", &option );

        switch( option )
        {
            case 1:
                addTask( tasks, &count );
                break;

            case 2:
                viewTasks( tasks, count );
                break;

            case 3:
                completeTask( tasks, count );
                break;

            case 4:
                deleteTask( tasks, &count );
                break;

            case 5:
                searchTask( tasks, count );
                break;

            case 6:
                saveTasks( tasks, count );
                printf( "\nTasks saved successfully!\n" );
                break;

            case 7:
                saveTasks( tasks, count );
                printf( "\nThank you for using Study Planner!\n" );
                break;

            default:
                printf( "\nInvalid option. Try again.\n" );
        }

    }
    while( option != 7 );

    return 0;
}

void loadTasks( struct Task tasks[], int *count )
{
    FILE *filePtr;

    filePtr = fopen( "tasks.txt", "r" );

    if( filePtr == NULL )
    {
        return;
    }

    while( *count < 100 &&
           fscanf( filePtr, " %99[^|]|%49[^|]|%19[^|]|%d",
                   tasks[ *count ].name,
                   tasks[ *count ].subject,
                   tasks[ *count ].dueDate,
                   &tasks[ *count ].completed ) == 4 )
    {
        (*count)++;
    }

    fclose( filePtr );
}

void saveTasks( struct Task tasks[], int count )
{
    FILE *filePtr;
    int i;

    filePtr = fopen( "tasks.txt", "w" );

    if( filePtr == NULL )
    {
        printf( "\nFile could not be opened.\n" );
        return;
    }

    for( i = 0; i < count; i++ )
    {
        fprintf( filePtr, "%s|%s|%s|%d\n",
                 tasks[ i ].name,
                 tasks[ i ].subject,
                 tasks[ i ].dueDate,
                 tasks[ i ].completed );
    }

    fclose( filePtr );
}

void addTask( struct Task tasks[], int *count )
{
    if( *count < 100 )
    {
        printf( "\nEnter task name: " );
        scanf( " %99[^\n]", tasks[ *count ].name );

        printf( "Enter subject: " );
        scanf( " %49[^\n]", tasks[ *count ].subject );

        printf( "Enter due date: " );
        scanf( " %19[^\n]", tasks[ *count ].dueDate );

        tasks[ *count ].completed = 0;

        (*count)++;

        saveTasks( tasks, *count );

        printf( "\nTask added successfully!\n" );
    }
    else
    {
        printf( "\nTask limit reached.\n" );
    }
}

void viewTasks( struct Task tasks[], int count )
{
    int i;

    printf( "\n========== YOUR TASKS ==========\n" );

    if( count == 0 )
    {
        printf( "No tasks available.\n" );
    }
    else
    {
        for( i = 0; i < count; i++ )
        {
            printf( "\nTask %d\n", i + 1 );
            printf( "Name: %s\n", tasks[ i ].name );
            printf( "Subject: %s\n", tasks[ i ].subject );
            printf( "Due Date: %s\n", tasks[ i ].dueDate );

            if( tasks[ i ].completed == 1 )
            {
                printf( "Status: Completed\n" );
            }
            else
            {
                printf( "Status: Pending\n" );
            }
        }
    }
}

void completeTask( struct Task tasks[], int count )
{
    int number;

    viewTasks( tasks, count );

    if( count > 0 )
    {
        printf( "\nEnter the task number to complete: " );
        scanf( "%d", &number );

        if( number >= 1 && number <= count )
        {
            tasks[ number - 1 ].completed = 1;

            saveTasks( tasks, count );

            printf( "\nTask marked as completed!\n" );
        }
        else
        {
            printf( "\nInvalid task number.\n" );
        }
    }
}

void deleteTask( struct Task tasks[], int *count )
{
    int number;
    int i;

    viewTasks( tasks, *count );

    if( *count > 0 )
    {
        printf( "\nEnter the task number to delete: " );
        scanf( "%d", &number );

        if( number >= 1 && number <= *count )
        {
            for( i = number - 1; i < *count - 1; i++ )
            {
                tasks[ i ] = tasks[ i + 1 ];
            }

            (*count)--;

            saveTasks( tasks, *count );

            printf( "\nTask deleted successfully!\n" );
        }
        else
        {
            printf( "\nInvalid task number.\n" );
        }
    }
}

void searchTask( struct Task tasks[], int count )
{
    char search[100];
    int i;
    int found = 0;

    printf( "\nEnter task name or subject to search: " );
    scanf( " %99[^\n]", search );

    for( i = 0; i < count; i++ )
    {
        if( strstr( tasks[ i ].name, search ) != NULL ||
            strstr( tasks[ i ].subject, search ) != NULL )
        {
            printf( "\nTask %d\n", i + 1 );
            printf( "Name: %s\n", tasks[ i ].name );
            printf( "Subject: %s\n", tasks[ i ].subject );
            printf( "Due Date: %s\n", tasks[ i ].dueDate );

            if( tasks[ i ].completed == 1 )
            {
                printf( "Status: Completed\n" );
            }
            else
            {
                printf( "Status: Pending\n" );
            }

            found = 1;
        }
    }

    if( found == 0 )
    {
        printf( "\nNo matching tasks found.\n" );
    }
}