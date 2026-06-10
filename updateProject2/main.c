#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_WORD_LENGTH 20
typedef struct UndoStack{
        char UndoString [50];
        char Operation [6];
        int index;
        struct UndoStack* Next;
    }UndoStack;

typedef struct RedoStack{
        char RedoString [50];
        char Operation [6];
        int index;
        struct RedoStack* Next;
    }RedoStack;

typedef struct Queue{
        char QString [MAX_WORD_LENGTH];
        struct Queue* Next;
    }Queue;
Queue* front = NULL;
Queue* rear = NULL;

UndoStack* CreateUndoStack( );
int IsEmptyUndo( UndoStack* S );
void MakeEmptyUndo( UndoStack* S );
RedoStack* CreateRedoStack( );
int IsEmptyRedo( RedoStack* S );
void MakeEmptyRedo( RedoStack* S );
void pushRedo(char word[],char operation[] ,int index ,RedoStack* RedoList);
RedoStack* PopRedo( RedoStack* S );
int isEmptyQ();
void MakeEmptyQueue(Queue* Q);
void EnQueue(char word[],Queue* Q);
void DeQueue(char word[],Queue* Q);
void pushUndo(char word[],char operation[] ,int index, UndoStack* UndoList);
UndoStack* PopUndo( UndoStack* S );
char* CalaulateIndex(char* text, char* UpdateText , UndoStack* UndoList,char* userText);
char* InsertText (char* text ,char* UpdateText , char* userText ,int index);
char* CalculateIndexToDelete(char* text,char* UpdateText, UndoStack* UndoList);
char* DeleteString(char* text,char* UpdateText ,char* userText ,int index);
char* inputFile();
void UndoOperation(RedoStack* RedoList, UndoStack* UndoList, char* UpdateText, char* text , char* userText);
void RedoOperation(RedoStack* RedoList, UndoStack* UndoList , char* UpdateText , char* text,char* userText);
void DisplayMainMenu();

UndoStack* CreateUndoStack( )
{
    UndoStack* S;
    S =(UndoStack*)malloc(sizeof(struct UndoStack ));
    if( S == NULL )
        printf("Out of space!");
    S -> Next = NULL;
    MakeEmptyUndo( S );
    return S;
}
int IsEmptyUndo( UndoStack* S )
{
     return S -> Next == NULL;
}
void MakeEmptyUndo( UndoStack* S )
{
    if( S == NULL )
        printf( "Out of space!\n" );
    else
        while( !IsEmptyUndo( S ))
            PopUndo( S );
}
void pushUndo(char word[],char operation[] ,int index , UndoStack* UndoList )
{
     UndoStack* temp = (UndoStack*)malloc(sizeof(struct UndoStack));
     if(temp == NULL)
        printf("out of space!\n");
     else
     {
         strcpy(temp -> Operation ,operation);
         temp -> Operation[sizeof(temp -> Operation)- 1] = '\0';
         strcpy(temp -> UndoString ,word);
        temp -> UndoString[sizeof(temp -> UndoString) - 1] = '\0';
         temp -> index = index;
         temp -> Next = UndoList -> Next;
        UndoList -> Next = temp;
    }
}
UndoStack* PopUndo( UndoStack* S )
{
    UndoStack* firstCell;
    if(IsEmptyUndo( S ))
        printf("Empty stack\n" );
    else
    {
        firstCell = S -> Next;
        S -> Next = S -> Next -> Next;
       return firstCell;
    free(firstCell);
    }

}
RedoStack* CreateRedoStack( )
{
    RedoStack* S;
    S =(RedoStack*)malloc(sizeof(struct RedoStack ));
    if( S == NULL )
        printf("Out of space!");
    S -> Next = NULL;
    MakeEmptyRedo( S );
    return S;
}
int IsEmptyRedo( RedoStack* S )
{
    return S -> Next == NULL;
}
void MakeEmptyRedo( RedoStack* S )
{
    if( S == NULL )
        printf( "Out of space!" );
    else
        while( !IsEmptyRedo( S ))
            PopRedo( S );
}
void pushRedo(char word[],char operation[] ,int index ,RedoStack* RedoList)
{
     RedoStack* temp = (RedoStack*)malloc(sizeof(struct RedoStack));
     if(temp == NULL)
        printf("out of space!\n");
     else
     {
         strcpy(temp -> RedoString ,word);
         strcpy(temp -> Operation ,operation);
         temp -> index = index;
         temp -> Next = RedoList -> Next;
         RedoList -> Next = temp;
    }
}
RedoStack* PopRedo( RedoStack* S )
{
    RedoStack* firstCell;
    if(IsEmptyRedo( S ))
        printf("Empty stack" );
    else
    {
        firstCell = S -> Next;
        S -> Next = S -> Next -> Next;
        return firstCell;
    free(firstCell);
    }
}
int isEmptyQ()
{
    return (front == NULL);
}
void MakeEmptyQueue(Queue* Q)
{
    Queue* current = Q -> Next;
    while (current != NULL)
        {
          Queue* temp = current;
          current = current -> Next;
          free(temp);
        }
    Q -> Next = NULL;
    front = NULL;
    rear = NULL;
}
void EnQueue (char word [] ,Queue* Q)
{
   Queue* newNode = (Queue*)malloc(sizeof(struct Queue));
   if(newNode == NULL)
    {
        printf("Out of space..\n");
        return;
    }
   strcpy(newNode -> QString, word);
   printf("EnQ:%s\n",newNode -> QString);
   newNode -> Next = NULL;
   if(front == NULL && rear == NULL)
    {
        front = rear = newNode;
    }
    else
    {
       rear -> Next = newNode;
       rear = newNode;
    }
}
void DeQueue(char* word , Queue* Q)
{
    if(front == NULL && rear == NULL)
        printf("\nQueue is Empty");
    else
    {
        Queue* temp = front;
        strcpy(word,temp -> QString);
        front = front -> Next;
        //temp -> Next = NULL;
        free(temp);
    }
}
char* inputFile()
{
  FILE* file = fopen("input.txt", "r");
    if (file == NULL)
        {
        printf("Failed to open the file.\n");
        return 0;
        }
        fseek(file ,0 , SEEK_END);
        int size = ftell(file);
        fseek(file ,0 ,SEEK_SET);
        char* text = (char*)malloc(size + 1);
        if(text == NULL)
        {
            printf("Failed to allocate memory.\n");
            fclose(file);
            return 0;
        }
    char line[200];
    text[0] = '\0';
while (fgets(line, sizeof(line), file) != NULL)
        strcat(text, line);
    fclose(file);
    return text;
}
char* CalaulateIndex(char* text, char* UpdateText, UndoStack* UndoList ,char* userText)
{
        Queue* Q = (Queue*)malloc(sizeof(struct Queue));
            if (Q == NULL)
                {
                    printf("Out of memory.\n");
                    return;
                }
                Q->Next = NULL;
        char copy[500];
        printf("enter your text:\n");
        getchar();
        fgets(userText,600,stdin);
        strcpy(copy , userText);
        char* userTok = strtok(copy," \t\n");
        while(userTok != NULL)
        {
            EnQueue(userTok , Q);
            userTok = strtok(NULL," \t\n");
        }
        if(UpdateText == NULL)
            {
                UpdateText = (char*)malloc (sizeof(char) * (strlen(text) + strlen(userText) + 1 ));
                UpdateText[0] = '\000';
                strcpy(UpdateText,text);
            }
        int ansewr;
        printf("Where are you want to insert:\n1)At begin?\n2) At last?\n3) At specific place?\n ");
        scanf("%d",&ansewr);
        int index = -2;
        if(ansewr == 1)
        {
            index = 1;
        }
        else if (ansewr == 2)
        {
            index = -1;
        }
        else if(ansewr == 3)
         {
            printf("please enter where you would to insert the text(please write the previous word )\n");
            char word[20];
            getchar();
            fgets(word ,sizeof(word),stdin);
            word[strcspn(word, "\n")] = '\0';

            int indices[100];
            int count = 0;
            char* found = UpdateText;
            while ((found = strstr(found, word)) != NULL)
                {
                    indices[count++] = found - UpdateText;
                    found++;
                }

                    if (count >= 1)
                    {
                        printf("The word '%s' appears multiple times in the text. Enter the occurrence you want to insert before (1-%d): ", word, count);
                        int selectedOccurrence = 0;
                        scanf("%d", &selectedOccurrence);
                        if (selectedOccurrence < 1 || selectedOccurrence > count)
                        {
                            printf("Invalid occurrence number.\n");
                            return UpdateText;
                        }
                    index = indices[selectedOccurrence - 1];
                    }
                    else
                    {
                        printf("Your word Does not exist..\n");
                        return UpdateText;
                    }

            }
        else
            {
                printf("Wrong Option..\n");
                return UpdateText;
            }
        char operation [] = "Insert ";
        char* DeQword = malloc(50);
        if (DeQword == NULL)
            {
                printf("Memory allocation failed\n");
                return ;
            }
                if (front == NULL)
                    printf("NULL\n");
                while(front != NULL)
                {
                    DeQueue(DeQword ,Q);
                    pushUndo(DeQword ,operation ,index ,UndoList );
                }
                MakeEmptyQueue(Q);
                UndoStack* current = UndoList -> Next;
                printf("Undo Stack:\n");
                while (current != NULL) {
                    printf("Operation: %s, String: %s, Index: %d\n", current -> Operation, current -> UndoString, current -> index);
                    current = current -> Next;
                }

        UpdateText =  InsertText(text ,UpdateText ,userText, index);

        return UpdateText;
}
char* InsertText (char* text,char* UpdateText ,char* userText ,int index)
{
        char* temp = (char*)malloc (sizeof(char) * (strlen(text) + strlen(userText) + 1 ));
        userText[strcspn(userText, "\n")] = '\0';
         if(index == -1)
            {
                UpdateText[strcspn(UpdateText, "\n")] = '\0';
                strcat(UpdateText, " ");
                strcat(UpdateText, userText);
            }
        else if (index == 1)
            {
                strcpy(temp,userText);
                strcat(temp, " ");
                strcat(temp ,UpdateText );
                strcpy(UpdateText , temp);
                //free(temp);
            }
         else if(index > 0)
            {
                strncpy(temp,UpdateText , index - 1 );
                temp[index - 1] = '\0';
                strcat(temp ," ");
                strcat(temp, userText);
                strcat(temp, " ");
                strcat(temp, UpdateText + index - 1);
                strcpy(UpdateText , temp);
               // free(temp);
            }
            else
                printf("ERROR..\n");
    return UpdateText;
}
char* CalculateIndexToDelete(char* text,char* UpdateText , UndoStack* UndoList)
{
    char userText [600];
    if(UpdateText == NULL)
            {
                UpdateText = (char*)malloc (sizeof(char) * (strlen(text) + strlen(userText) + 1 ));
                UpdateText[0] = '\000';
                strcpy(UpdateText,text);
            }

    printf("enter the string that you want to delete it:\n");
        getchar();
        fgets(userText,600,stdin);
        userText[strcspn(userText, "\n")] = '\0';
        char* found = strstr(UpdateText,userText);
        int index = -1;
            if(found != NULL)
            {
                sscanf(found , "%s" ,userText);
                index = found - UpdateText + 1 ;
            }
            else
            {
                printf("your word Does not exist..\n");
                return;
            }
           char operation [] = "Delete";
           pushUndo(userText ,operation ,index , UndoList);
           UndoStack* current = UndoList -> Next;
                printf("Undo Stack:\n");
                while (current != NULL) {
                    printf("Operation: %s, String: %s, Index: %d\n", current -> Operation, current -> UndoString, current -> index);
                    current = current -> Next;
                }
           UpdateText =  DeleteString(text ,UpdateText ,userText, index);
           return UpdateText;
}
char* DeleteString(char* text,char* UpdateText ,char* userText ,int index)
{

           char* temp = (char*)malloc (sizeof(char) * (strlen(text) + strlen(userText) + 1 ));
           printf("%d\n",index);
            strncpy(temp,UpdateText , index );
            temp[index - 1] = '\0';
            strcat(temp, UpdateText + index + strlen(userText));
            strcpy(UpdateText , temp);
            //free(temp);
            return UpdateText;
}
int COUNT1 = 0;
int COUNT3 = 0;
void UndoOperation(RedoStack* RedoList, UndoStack* UndoList, char* UpdateText, char* text , char* userText)
{
    if (IsEmptyUndo(UndoList))
    {
        printf("No operations to undo.\n");
        return;
    }
    else
    {
        UndoStack* UndoNode = PopUndo(UndoList);
        pushRedo(UndoNode->UndoString, UndoNode->Operation, UndoNode -> index, RedoList);
       if(strcmp(UndoNode -> Operation ,"Inser") == 0)
       {
            if(UndoNode -> index == -1)
                UndoNode -> index = strlen(UpdateText) - strlen(UndoNode -> UndoString);
            else if(UndoNode -> index == 1)
                {
                    COUNT3 += strlen(UndoNode -> UndoString);
                    UndoNode -> index = strlen(userText) - COUNT3;
                }
            else if(UndoNode -> index > 0)
                    {
                        if((strlen(userText) - strlen(UndoNode -> UndoString)) == 0)
                            UndoNode -> index = UndoNode -> index;
                        else
                        {
                            COUNT1 += strlen(UndoNode -> UndoString);
                            UndoNode -> index = UndoNode -> index + strlen(userText) - COUNT1;
                        }
                    }
          UpdateText = DeleteString(text , UpdateText ,UndoNode -> UndoString , UndoNode -> index);
         // printf("update text after Undo:%s\n",UpdateText);

       }
       else if(strcmp(UndoNode -> Operation ,"Delet") == 0)
       {
            if(UndoNode -> index == -1)
                UndoNode -> index = strlen(UpdateText) - strlen(UndoNode -> UndoString);
            else if(UndoNode -> index == 1)
                UndoNode -> index = strlen(UpdateText) - strlen(text) - strlen(UndoNode -> UndoString);
           UpdateText = InsertText(text , UpdateText ,UndoNode -> UndoString ,UndoNode -> index);

       }

       else
        printf("ERROR OPERATION..\n");
                    printf("update text after Undo:%s\n",UpdateText);

    }
}
int COUNT = 0;
int COUNT2 = 0;
void RedoOperation(RedoStack* RedoList, UndoStack* UndoList , char* UpdateText , char* text,char* userText)
{
   if(RedoList == NULL)
   {
       printf("No Operation be insert or delete..\n");
       return;
   }
       RedoStack* RedoNode = PopRedo(RedoList);;
       pushUndo(RedoNode -> RedoString ,RedoNode -> Operation , RedoNode -> index ,UndoList);
        COUNT2 = 0;
       if(strcmp(RedoNode -> Operation ,"Inser") == 0)
       {
           if(RedoNode -> index == 1)
            {
                RedoNode -> index = 1 + COUNT;
                COUNT += strlen(RedoNode -> RedoString);
            }
            else if(RedoNode -> index > 0)
            {

                RedoNode -> index += COUNT2;
                COUNT2 += strlen(RedoNode -> RedoString) - 1;
            }
           InsertText(text , UpdateText ,RedoNode -> RedoString , RedoNode -> index);
       }
       else if(strcmp(RedoNode -> Operation ,"Delet") == 0)
       {
            DeleteString(text , UpdateText ,RedoNode -> RedoString , RedoNode -> index );
       }
        else
        printf("ERROR OPERATION..\n");
   printf("Redo text:%s\n",UpdateText);

}
void DisplayMainMenu()
{
     printf("Menu:\n");
        printf("1. Load the input file which contains the initial text.\n"
               "2. Print the loaded text.\n"
               "3. Insert strings to the text.\n"
               "4. Remove strings from the text.\n"
               "5. Perform Undo operation\n"
               "6. Perform Redo operation\n"
               "7. Print the Undo Stack and the Redo stack\n"
               "8. Save the updated text to the output file.\n"
               "9. Exit\n");
}
int main()
{
    char* text = NULL;
    char* UpdateText = NULL;
    char* userText = (char*)malloc(sizeof(char)*500);
    UndoStack* UndoList = CreateUndoStack();
    RedoStack* RedoList = CreateRedoStack();
     MakeEmptyUndo(UndoList);
    MakeEmptyRedo(RedoList);
    UndoStack* PrintUndo = CreateUndoStack();
    RedoStack* PrintRedo = CreateRedoStack();
    FILE* file = fopen("output.txt", "w");
    int flag = 0;
    int flag1 = 0;
    int choice;
    do{
    DisplayMainMenu();
    printf("Enter your choice: ");
    scanf("%d", &choice);
    switch (choice) {
            case 1:
                 text = inputFile();
                if (text != NULL)
                {
                    printf("The loaded done\n");
                    flag = 1;
                }
                else
                    printf("Failed to read text from file.\n");
                break;
            case 2:
                if(flag == 0)
                    printf("No text loaded yet. Please choose option 1 to load text.\n");
                else
                {
                  printf("%s\n",text);
                }
                break;
            case 3:
                if(flag != 0)
                {
                    UpdateText = CalaulateIndex(text, UpdateText , UndoList ,userText);
                    printf("%s\n",UpdateText);
                    flag1 = 1;
                }
                else
                    printf("To insert text to the original text press option 1.\n");

                break;
            case 4:
                if(flag != 0)
                {
                 UpdateText = CalculateIndexToDelete(text, UpdateText , UndoList);
                    printf("%s\n",UpdateText);
                    flag1 = 1;
                }
                else
                    printf("No text to delete from it.\n");
                break;
            case 5:
                if(flag != 0 && flag1 != 0)
                {
                    UndoOperation(RedoList,UndoList , UpdateText ,text ,userText);
                    printf("Undo Operation Done\n");
                }
                else
                    printf("Undo stack Is Empty.\n");
                break;
            case 6:
                if(flag != 0 && flag1 != 0)
                {
                    RedoOperation(RedoList,UndoList , UpdateText ,text,userText );
                    printf("Undo Operation Done\n");
                }
                else
                    printf("Redo stack Is Empty.\n");
                break;

            case 7:
                if(flag != 0)
                {
                    //To print undo stack
               printf("Undo Stack:\n");
                printf("Token\tOperation\tindex\n");
                while(!IsEmptyUndo(UndoList))
                {
                    UndoStack* top = PopUndo(UndoList);
                    printf("%s\t%s\t\t%3d\n",top -> UndoString,top -> Operation,top -> index);
                    pushUndo(top -> UndoString,top -> Operation,top -> index,PrintUndo );
                    free(top);
                }
                while(!IsEmptyUndo(PrintUndo))
                {
                    UndoStack* top = PopUndo(PrintUndo);
                    pushUndo(top -> UndoString,top -> Operation,top -> index,UndoList );
                    free(top);
                }
                //To print Redo stack
               printf("Redo Stack:\n");
                printf("Token\tOperation\tindex\n");
                while(!IsEmptyRedo(RedoList))
                {
                    RedoStack* top2 = PopRedo(RedoList);
                    printf("%s\t%s\t\t%3d\n",top2 -> RedoString,top2 -> Operation,top2 -> index);
                    pushRedo(top2 -> RedoString,top2 -> Operation,top2 -> index,PrintRedo );
                    free(top2);
                }
                while(!IsEmptyRedo(PrintRedo))
                {
                    RedoStack* top2 = PopRedo(PrintRedo);
                    pushRedo(top2 -> RedoString,top2 -> Operation,top2 -> index,RedoList );
                    free(top2);
                }
                free(PrintUndo);
                free(PrintRedo);
                }
                else
                    printf("EMPTY STACKS..\n");

                break;

            case 8:
                if(flag != 0)
                {
                    if (file == NULL)
                    {
                        printf("Failed to open the file.\n");
                        return 0;
                    }
                    if(flag1 == 0)
                        fprintf(file,"%s", text);
                    else
                        fprintf(file, "%s", UpdateText);
                printf("Updated text saved to output.txt.\n");
                UndoStack* ptr = PopUndo(UndoList);
                free(ptr);
                RedoStack* ptr2 = PopRedo(UndoList);
                free(ptr2);
                }
                else
                {
                    printf("No text to save.\n");
                }

                fclose(file);
             break;
             case 9:
                printf("Exiting the program...\n");
                exit(0);
                break;
             default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
}while (choice != 9);
    return 0;

}
