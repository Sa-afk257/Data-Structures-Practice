//Sara Al Souqi    1221618
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#define MAX_LENGTH 20
#define INFF 9999999
int numVertices = 8;
int numCourses = 12;
typedef struct college
{
    char* disCollege;
    int distance;
    struct college* Next;
}College;
typedef struct AdjacencyList
{
    char* srcCollege;
    College* College;
}AdjacencyList;

typedef struct ListOfVertices
{
    char* CollegeVertix;
    int distance;
    char* ParentCollege;
    struct ListOfVertices* Next;
}ListOfVertices;

typedef struct Queue
{
    char* Vertix;
    int distance;
    struct Queue* Next;
}Queue;
    Queue* front = NULL;
    Queue* rear = NULL;

typedef struct HeapArray
{
    char* CollegeName;
    int distance;
    char* CollegeParent;
}HeapArray;
//////////////////////////

typedef struct Course
{
    char* Course;
    int indegree;
    struct Course* Next;
}Course;
typedef struct AdjacencyListCourses
{
    char* Prerequisite;
    Course* Courses;
}AdjacencyListCourses;
typedef struct DataCourse
{
    char* Course;
    int Indegree;
}DataCourse;
typedef struct Stack{
        char* course;
        int indegree;
        struct Stack* Next;
    }Stack;
Stack* CreateStack( );
Stack* Pop( Stack* S );
void loadBuildings(AdjacencyList** Graph);
void CreateGraph(AdjacencyList** Graph);
ListOfVertices* CreateList();
void AddEdge(char* srcCollege, char* disCollege , int distance,AdjacencyList** Graph);
int size = 0;
int count2 = 0;
int count = 0;
int main()
{
    ListOfVertices* List ;
    AdjacencyList** Graph = (AdjacencyList**)malloc(numVertices * sizeof(struct AdjacencyList*));
    CreateGraph(Graph);
    if (Graph == NULL)
    {
        printf("Error: Memory allocation failed.\n");
        return 1;
    }
    AdjacencyListCourses** Graph2 = (AdjacencyListCourses**)malloc(numVertices * sizeof(struct AdjacencyListCourses*));
    CreateGraphCourse(Graph2);
    char* Source = (char*)malloc(sizeof(char)* MAX_LENGTH);
        if (Source == NULL)
        {
            printf("Error: Memory allocation failed.\n");
            return;
        }
        char* Destination = (char*)malloc(sizeof(char)* MAX_LENGTH);
        if (Destination == NULL)
        {
            printf("Error: Memory allocation failed.\n");
            return;
        }
        DataCourse** inDegreeArray = (DataCourse**)malloc(numCourses * sizeof(struct DataCourse*));
        CreateDataIndegree(inDegreeArray);


         Queue* QList = (Queue*)malloc(sizeof(struct Queue));
        if (QList == NULL)
        {
            printf("Out of memory.\n");
            return;
        }
    QList -> Next = NULL;
     MakeEmptyQueue(QList);
     Queue* QPrint = (Queue*)malloc(sizeof(struct Queue));
        if (QPrint == NULL)
        {
            printf("Out of memory.\n");
            return;
        }
    QPrint -> Next = NULL;
     MakeEmptyQueue(QPrint);

       // Stack* stack = CreateStack();
       // MakeEmptyStack(stack);
    int choice;

    while (1) {
        printf("Choose an option:\n");
        printf("1. Load the two files\n");
        printf("2. Calculate the shortest distance between two buildings\n");
        printf("3. Print the shortest route between two buildings and the total distance\n");
        printf("4. Sort the courses using the topological sort\n");
        printf("5. Print the sorted courses\n");
        printf("6. Exit the application\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                loadBuildings(Graph);
                break;
            case 2:
                // 2. Calculate the shortest distance between two buildings
                printf("Please enter source city:\n");
                    scanf("%s", Source);
                printf("Please enter destination city:\n");
                    scanf("%s", Destination);
                    PrintGraph(Graph);
                Dijkstra(Source,Destination,Graph,List);
                break;
            case 3:
                // 3. Print the shortest route between two buildings and the total distance
                printf("Enter the numbers of the two buildings: ");
                //scanf("%d %d", &building1, &building2);
                //PrintShortestRoute(buildings, building1, building2, CalculateShortestDistance(buildings, building1, building2));
                break;
            case 4:
                // 4. Sort the courses using the topological sort
                loadCourses(Graph2,inDegreeArray);
                PrintGraphCourse(Graph2);
                TopologicalSort(inDegreeArray, Graph2, QList ,QPrint);
//                printf("\nSTACK\n");
//                while(!IsEmptyStack(stack))
//                {
//                    Stack* top2 = Pop(stack);
//                    printf("%s\t\t%3d\n",top2 -> course,top2 -> indegree);
//                    free(top2);
//                }
                break;
            case 5:
                // 5. Print the sorted courses
                printf("The sorted courses are:\n");
                //PrintSortedCourses(stack);
                break;
            case 6:
                // 6. Exit the application
                printf("Exiting the application.\n");
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    }

    return 0;
}
void CreateGraph(AdjacencyList** Graph)
{
    for(int i = 0 ; i < numVertices ; i++)
    {
        Graph[i] = (AdjacencyList*)malloc(sizeof(struct AdjacencyList));
        if(Graph[i] == NULL)
        {
            printf("Error: Memory allocation failed.\n");
            return ;
        }
        Graph[i] -> srcCollege = NULL;
        Graph[i] -> College = NULL;
  }
}
void loadBuildings(AdjacencyList** Graph)
{
   FILE* file = fopen("input_buildings.txt","r");
   if(file == NULL)
   {
       printf("ERROR: File couldn't be opened\n");
       return;
   }
   char srcCollege[20];
   char disCollege[20];
   int distance = 0 ;
   char line[200];
   char* tok;
   if(fgets(line, sizeof(line), file) != NULL)
   {
      tok = strtok(line ,"#");
      strcpy(srcCollege , tok);
      tok = strtok(NULL ,"#");
      strcpy(disCollege , tok);
      tok = strtok(NULL ,"#");
      distance = atoi(tok);
    AddEdge(srcCollege ,disCollege,distance,Graph);

   }
   while (fgets(line, sizeof(line), file) != NULL)
   {
       if (line[0] == '\n' || line[0] == '\0')
        {
            break;
        }
      tok = strtok(line ,"#");
      strcpy(srcCollege , tok);
      tok = strtok(NULL ,"#");
      strcpy(disCollege , tok);
      tok = strtok(NULL ,"#");
      distance = atoi(tok);



      AddEdge(srcCollege ,disCollege,distance ,Graph);
     }

fclose(file);
}
void AddEdge(char* srcCollege, char* disCollege , int distance ,AdjacencyList** Graph)
{
    int flag = search(srcCollege ,Graph);
    if(flag == -1)
    {
        int i = 0;
        while (i < numVertices && Graph[i] -> srcCollege != NULL)
            i++;
        if (i == numVertices)
        {
            printf("Error: Graph is full.\n");
            return;
        }
        Graph[i] -> srcCollege = (char*)malloc(MAX_LENGTH * sizeof(char));
        if (Graph[i] -> srcCollege == NULL)
        {
            printf("Error: Memory allocation failed.\n");
            return;
        }
        strcpy(Graph[i] -> srcCollege, srcCollege);
       College* newCollege = (College*)malloc(sizeof(struct college));
        if (newCollege == NULL)
        {
            printf("Error: Memory allocation failed.\n");
            return;
        }
        newCollege -> disCollege = (char*)malloc(sizeof(char)* MAX_LENGTH);
        if (newCollege -> disCollege == NULL)
        {
            printf("Error: Memory allocation failed.\n");
            return;
        }
        strcpy(newCollege -> disCollege , disCollege);
        newCollege -> distance = distance;
        newCollege -> Next = NULL;
        Graph[i] -> College = newCollege;
    }
    else
    {
        College* current = Graph[flag] -> College;
        while (current->Next != NULL)
        {
            current = current -> Next;
        }
       College* newCollege = (College*)malloc(sizeof(struct college));
        if (newCollege == NULL)
        {
            printf("Error: Memory allocation failed.\n");
            return;
        }
        newCollege -> disCollege = (char*)malloc(sizeof(char)* MAX_LENGTH);
        if (newCollege -> disCollege == NULL)
        {
            printf("Error: Memory allocation failed.\n");
            return;
        }
        strcpy(newCollege -> disCollege , disCollege);
        newCollege -> distance = distance;
        newCollege -> Next = NULL;
        current -> Next = newCollege;
    }
}
void PrintGraph(AdjacencyList** Graph)
{
    for (int i = 0; i < numVertices; i++)
    {
        if(Graph[i] -> srcCollege != NULL)
            printf("Source College: %s\n ", Graph[i] -> srcCollege);

        College* curr = Graph[i] -> College;
        while (curr != NULL && curr -> disCollege != NULL) {
            printf(" Destination College:%s, Distance: %d \n ", curr -> disCollege, curr -> distance);
            curr = curr -> Next;
        }
        printf("\n");
    }
}
int search (char* srcCollege ,AdjacencyList** Graph )
{
    for(int i = 0 ; i < numVertices ; i++)
    {
        if (Graph[i] -> srcCollege != NULL && strcmp(Graph[i] -> srcCollege, srcCollege) == 0)
        {
            return i;
        }
    }
   return -1;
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
void EnQueue (char* word ,Queue* Q)
{
   Queue* newNode = (Queue*)malloc(sizeof(struct Queue));
   if(newNode == NULL)
    {
        printf("Out of space..\n");
        return;
    }
    newNode -> Vertix = (char*)malloc(sizeof(char)* MAX_LENGTH);
    if (newNode -> Vertix == NULL)
    {
        printf("Error: Memory allocation failed.\n");
        return;
    }
   strcpy(newNode -> Vertix, word);
   printf("\nEnQ::%s\n",newNode -> Vertix);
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
    {
        printf("\nQueue is Empty");
        return;
    }
        Queue* temp = front;
        strcpy(word,temp -> Vertix);
        front = front -> Next;
        temp -> Next = NULL;
        printf("DEQUEUE : %s\n",temp -> Vertix);
        free(temp);
}
ListOfVertices* CreateList()
{
  ListOfVertices* List = (ListOfVertices*)malloc(sizeof(struct ListOfVertices));
  if(List == NULL)
  {
      printf("Failed Allocate Memory..\n");
      return NULL;
  }
    List -> CollegeVertix = NULL;
    List->distance = INFF;
    List->ParentCollege = NULL;
    List->Next = NULL;
    return List;
}
void insertToList(char* ParentCollege ,char* minVertix ,int distance ,ListOfVertices* List)
{
    int find = 0;
    ListOfVertices* current = List;
    ListOfVertices* prev = NULL;
    if(current -> Next != NULL)
    {
        current = current -> Next;
    while(current != NULL)
    {
            if(strcmp(current -> CollegeVertix ,minVertix) == 0)
            {
                if (current->distance > distance) {
                current -> distance = distance;
                //current -> distance += distance;
                strcpy(current -> ParentCollege , ParentCollege);
                find = 1;
               // printf("\nLIST222222: CollegeVertix: %s , ParentCollege: %s , distance: %d\n",current->CollegeVertix , current -> ParentCollege  ,current -> distance);

                break;
            }

        }
        current = current -> Next;

    }
    }
if(find == 0)
{
    ListOfVertices* NewNode = (ListOfVertices*)malloc(sizeof(ListOfVertices));
            NewNode -> CollegeVertix = strdup(minVertix);
            NewNode ->distance = distance;
            NewNode ->ParentCollege = strdup(ParentCollege);
            if(List -> Next == NULL)
            {
                List -> Next = NewNode;
                NewNode -> Next = NULL;
            }
            else
            {
                current = List;
                while(current != NULL)
                {
                    prev = current;
                    current = current -> Next;

                }
               prev -> Next = NewNode;
               NewNode ->  Next = NULL;

            }
            //printf("LIST222222: CollegeVertix: %s , ParentCollege: %s , distance: %d\n",NewNode ->CollegeVertix , NewNode -> ParentCollege  ,NewNode  -> distance);
}
}

HeapArray* CreateHeap(HeapArray* heap)
{
    heap = (HeapArray*)malloc(sizeof(struct HeapArray)* numVertices);
    if (heap == NULL) {
        printf("Failed to allocate memory.\n");
        return NULL;
    }
    for (int i = 0; i < numVertices; i++) {
    heap[i].CollegeName = (char*)malloc(sizeof(char)* MAX_LENGTH);
    if(heap[i].CollegeName  == NULL)
    {
        printf("Failed Allocate Memory..\n");
        for (int j = 0; j < i; j++) {
                free(heap[j].CollegeName);
                free(heap[j].CollegeParent);
            }
            free(heap);
            return NULL;
    }
    //heap -> CollegeName = NULL;
    heap[i].distance = INFF;
    heap[i].CollegeParent = (char*)malloc(sizeof(char)* MAX_LENGTH);
    if(heap[i].CollegeParent  == NULL)
    {
        printf("Failed Allocate Memory..\n");
        for (int j = 0; j <= i; j++) {
                free(heap[j].CollegeName);
                free(heap[j].CollegeParent);
            }
            free(heap);
            return NULL;
    }
    }
    return heap;
}

void insertToHeap (HeapArray** heap ,char* College ,char* CollegeParent , int distance)
{
    heap[size] = (HeapArray**)malloc(sizeof(struct HeapArray*));
    if(heap[size] == NULL)
    {
        printf("Failed Allocate Memory..\n");
        free(heap);
        return NULL;
    }
    heap[size] -> CollegeName = (char*)malloc(sizeof(char)* MAX_LENGTH);
    if(heap[size] -> CollegeName  == NULL)
    {
        printf("Failed Allocate Memory..\n");
        free(heap[size] -> CollegeName);
        return NULL;
    }
     heap[size] -> CollegeParent = (char*)malloc(sizeof(char)* MAX_LENGTH);
    if(heap[size] -> CollegeParent  == NULL)
    {
        printf("Failed Allocate Memory..\n");
        free(heap[size] -> CollegeParent);
        return NULL;
    }
//printf("here heap ???????\n");
          heap[size] -> distance = distance;
          strcpy(heap[size] -> CollegeParent,CollegeParent);
          strcpy(heap[size] -> CollegeName,College);
        //printf("%d  %s  %s\n",heap[size] -> distance,heap[size] -> CollegeParent,heap[size] -> CollegeName);
        size++;
         // found = 1;
          //break;
    }
void heapSort(HeapArray** heap , int size)
{
    for(int i = size/2 ; i >= 0 ;i--)
    {
        heapify(heap , size , i);
    }
    for (int i = size - 1; i >= 0; i--) {
        swap(&heap[0], &heap[i]);
        heapify(heap, i, 0);
    }
}
void heapify(HeapArray** heap, int size ,int index)
{
    int left = 2 * index + 1;
    int right = 2 * index;
    int smallest = index;

    if (left < size && heap[left] -> distance <  heap[smallest] -> distance)
        smallest = left;

    if (right < size && heap[right] -> distance < heap[smallest] -> distance)
        smallest = right;

    if (smallest != index)
    {
        swap(&heap[index],&heap[smallest]);
        heapify(heap,size, smallest);
    }

}
void Dijkstra(char* srcCollege , char* desCollege ,AdjacencyList** Graph ,ListOfVertices* List)
{
    Queue* QList = (Queue*)malloc(sizeof(struct Queue));
        if (QList == NULL)
        {
            printf("Out of memory.\n");
            return;
        }
    QList -> Next = NULL;
     MakeEmptyQueue(QList);

   int index = search(srcCollege , Graph );
   //printf("index:%d\n",index);
   if(index == -1)
   {
       if(QList == NULL)
      return;
   }
    List = CreateList();
   int sizeheap = 40;

////////////////////////////
   HeapArray** heap = (HeapArray**)malloc(sizeof(struct HeapArray*)* sizeheap);
   if(heap == NULL)
    {
        printf("Failed Allocate Memory..\n");
        free(heap);
        return NULL;
    }

    for(int i = 0 ; i < numVertices ; i++)
      EnQueue(Graph[i] -> srcCollege , QList);

  ///////////////////////////////////////////////////////////////////
  insertToHeap(heap , Graph[index] -> srcCollege , "NULL" , 0 );
heapSort(heap , size);
  HeapArray* minVertix = heap[size - 1];
  //printf("minVertix :%s   %s   %d\n,",minVertix -> CollegeName , minVertix -> CollegeParent ,minVertix -> distance);

  insertToList(minVertix -> CollegeParent, minVertix -> CollegeName ,minVertix -> distance ,List);
  //printf("\nLIST : CollegeVertix: %s , ParentCollege: %s , distance: %d\n",List->CollegeVertix , List -> ParentCollege  ,List -> distance);
  //printf("LIST: CollegeVertix: %s , ParentCollege: %s , distance: %d\n",List->CollegeVertix , List->ParentCollege  ,List->distance);

   heap[size - 1] -> distance = INFF;
   DeQueue(minVertix -> CollegeName, QList);

   index = search(minVertix -> CollegeName , Graph);
   //printf("index:%d\n",index);
   if(index == -1)
   {
       if(QList == NULL)
      //printf("NOT FOUND..\n");
      return;
   }
    College* ptrCollege = Graph[index] -> College;
    while(front != NULL && rear != NULL)
   {
  while( ptrCollege != NULL && ptrCollege -> disCollege != NULL)
  {
      insertToHeap(heap , ptrCollege -> disCollege , Graph[index] -> srcCollege ,ptrCollege -> distance );
     ptrCollege = ptrCollege -> Next;
  }
  for(int j = 0 ; j < size ; j++)

  heapSort(heap , size);
    minVertix = heap[size - 1];
    //printf("minVertix :%s   %s   %d\n,",minVertix -> CollegeName , minVertix -> CollegeParent ,minVertix -> distance);
    insertToList(minVertix -> CollegeParent , minVertix -> CollegeName ,minVertix -> distance ,List);
    //printf("\nLIST : CollegeVertix: %s , ParentCollege: %s , distance: %d\n",List->CollegeVertix , List -> ParentCollege  ,List -> distance);
    heap[size - 1] -> distance = INFF;
    DeQueue(minVertix -> CollegeName,QList);
    index = search(minVertix -> CollegeName , Graph);
    if(index == -1)
   {
      printf("NOT FOUND..\n");
      return;
   }
    ptrCollege = Graph[index] -> College;
}

ListOfVertices* curr = List;
//while(curr != NULL)
//{
//    printf("LIST END: CollegeVertix: %s , ParentCollege: %s , distance: %d\n",List->CollegeVertix , List -> ParentCollege  ,List -> distance);
//    curr = curr -> Next;
//}
}
void swap(int* a, int* b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}





void CreateGraphCourse(AdjacencyListCourses** Graph)
{
    for(int i = 0 ; i < numCourses ; i++)
    {
        Graph[i] = (AdjacencyListCourses*)malloc(sizeof(struct AdjacencyListCourses));
        if(Graph[i] == NULL)
        {
            printf("Error: Memory allocation failed.\n");
            return ;
        }
        Graph[i] -> Courses = NULL;
        Graph[i] -> Prerequisite = NULL;
  }
}
void CreateDataIndegree(DataCourse** inDegreeArray)
{
    for(int i = 0 ; i < numCourses ; i++)
    {
        inDegreeArray[i] = (DataCourse*)malloc(sizeof(struct DataCourse));
        if(inDegreeArray[i] == NULL)
        {
            printf("Error: Memory allocation failed.\n");
            return ;
        }
        inDegreeArray[i]->Course = (char*)malloc(sizeof(char)* MAX_LENGTH);
        strcpy(inDegreeArray[i] -> Course, "NULL");
        inDegreeArray[i] -> Indegree = 0;
  }
}
void loadCourses(AdjacencyListCourses** Graph ,DataCourse** inDegreeArray)
{
   FILE* file = fopen("input_courses.txt","r");
   if(file == NULL)
   {
       printf("ERROR: File couldn't be opened\n");
       return;
   }
   char Prerequisite[20];
   char Course[20];
   char line[200];
   char* tok;
   if(fgets(line, sizeof(line), file) != NULL)
   {
      tok = strtok(line ,"#\n");
      strcpy(Course , tok);
      tok = strtok(NULL ,"#\n");
      strcpy(Prerequisite , tok);
    AddEdgeCourse(Prerequisite ,Course,Graph,inDegreeArray);

   }
   while (fgets(line, sizeof(line), file) != NULL)
   {
       if (line[0] == '\n' || line[0] == '\0')
        {
            break;
        }
      tok = strtok(line ,"#\n");
      strcpy(Course , tok);
      tok = strtok(NULL ,"#\n");
      strcpy(Prerequisite , tok);



      AddEdgeCourse(Prerequisite ,Course,Graph,inDegreeArray);
     }

fclose(file);
}

void AddEdgeCourse(char* Prerequisite, char* course ,AdjacencyListCourses** Graph ,DataCourse** inDegreeArray )
{
    int flag = searchCourse(Prerequisite ,Graph);

    if(flag == -1)
    {
        int flag1 = searchIndegree(inDegreeArray , course );
        Prerequisite[strcspn(Prerequisite, "\n")] = '\0';
        int flag2 = searchIndegree(inDegreeArray ,Prerequisite);
        int i = 0;
        while (i < numCourses && Graph[i] -> Prerequisite != NULL)
            i++;
        if (i == numCourses)
        {
            printf("Error: Graph is full.\n");
            return;
        }
        Graph[i] -> Prerequisite = (char*)malloc(MAX_LENGTH * sizeof(char));
        if (Graph[i] -> Prerequisite == NULL)
        {
            printf("Error: Memory allocation failed.\n");
            return;
        }
        strcpy(Graph[i] -> Prerequisite, Prerequisite);
        count++;
       Course* newCourse = (Course*)malloc(sizeof(struct Course));
        if (newCourse == NULL)
        {
            printf("Error: Memory allocation failed.\n");
            return;
        }
        newCourse -> Course = (char*)malloc(sizeof(char)* MAX_LENGTH);
        if (newCourse -> Course == NULL)
        {
            printf("Error: Memory allocation failed.\n");
            return;
        }

        strcpy(newCourse -> Course , course);
        newCourse -> Next = NULL;
        Graph[i] -> Courses = newCourse;
        if(flag1 != -1)
        {
          inDegreeArray[flag1]->Indegree++;
        }
        else
        {
           strcpy(inDegreeArray[count2]->Course , course);
           inDegreeArray[count2]->Indegree = 1;
           count2++;
        }
        if(flag2 == -1)
        {
            Prerequisite[strcspn(Prerequisite, "\n")] = '\0';
            strcpy(inDegreeArray[count2]->Course , Prerequisite);
          count2++;
        }

    }
    else
    {
         int flag1 = searchIndegree(inDegreeArray , course );
        Course* current = Graph[flag] -> Courses;
        while (current->Next != NULL)
        {
            current = current -> Next;
        }
       Course* newCourse = (Course*)malloc(sizeof(struct Course));
        if (newCourse == NULL)
        {
            printf("Error: Memory allocation failed.\n");
            return;
        }
        newCourse -> Course = (char*)malloc(sizeof(char)* MAX_LENGTH);
        if (newCourse -> Course == NULL)
        {
            printf("Error: Memory allocation failed.\n");
            return;
        }
        strcpy(newCourse -> Course , course);
        newCourse -> Next = NULL;
        current -> Next = newCourse;
        if(flag1 != -1)
        {
          inDegreeArray[flag1]->Indegree++;
        }
        else
        {
           strcpy(inDegreeArray[count2]->Course , course);
           inDegreeArray[count2]->Indegree = 1;
           count2++;
        }

    }

}
void PrintGraphCourse(AdjacencyListCourses** Graph)
{
    for (int i = 0; i < numCourses; i++)
    {
        if(Graph[i] -> Prerequisite != NULL)
            printf("Course pre: %s\n ", Graph[i] -> Prerequisite);

        Course* curr = Graph[i] -> Courses;
        while (curr != NULL && curr -> Course != NULL) {
            printf(" Course:%s \n ", curr -> Course);
            curr = curr -> Next;
        }
        printf("\n");
    }
}
int searchCourse (char* Prerequisite ,AdjacencyListCourses** Graph )
{
    for(int i = 0 ; i < numCourses ; i++)
    {
        if (Graph[i] -> Prerequisite != NULL && strcmp(Graph[i] -> Prerequisite, Prerequisite) == 0)
        {
            return i;
        }
    }
   return -1;
}
int searchIndegree(DataCourse** inDegreeArray ,char* word)
{
        for(int i = 0 ; i < numCourses ; i++)
        {
            if ( strcmp(inDegreeArray[i]->Course, word) == 0)
            {
                return i;
            }
        }
    return -1;
}
//Stack* CreateStack( )
//{
//    Stack* S;
//    S =(Stack*)malloc(sizeof(struct Stack ));
//    if( S == NULL )
//        printf("Out of space!");
//    S -> Next = NULL;
//    MakeEmptyStack( S );
//    return S;
//}
//int IsEmptyStack( Stack* S )
//{
//     return S -> Next == NULL;
//}
//void MakeEmptyStack( Stack* S )
//{
//    if( S == NULL )
//        printf( "Out of space!\n" );
//    else
//        while( !IsEmptyStack( S ))
//            Pop( S );
//}
//Stack* Pop( Stack* S )
//{
//    Stack* firstCell;
//    if(IsEmptyStack( S ))
//        printf("Empty stack\n" );
//    else
//    {
//        firstCell = S -> Next;
//        S -> Next = S -> Next -> Next;
//       return firstCell;
//    free(firstCell);
//    }
//
//}
//void push(char* course,int indegree , Stack* stack )
//{
//     Stack* temp = (Stack*)malloc(sizeof(struct Stack));
//     if(temp == NULL)
//        printf("out of space!\n");
//     else
//     {
//         temp ->  course = (char*)malloc(MAX_LENGTH * sizeof(char));
//         strcpy(temp -> course ,course);
//         temp -> indegree = indegree;
//         temp -> Next = stack -> Next;
//        stack -> Next = temp;
//    }
//}

//int counter = 0;
//char word[MAX_LENGTH];
void PrintQueue(Queue* Q) {
    Queue* current = front;
    printf("\n\nQueue contents:\n ");
    while (current != NULL) {
        printf("%s\n ", current->Vertix);
        current = current->Next;
    }
    printf("\n");
}
void TopologicalSort(DataCourse** inDegreeArray ,AdjacencyListCourses** Graph ,Queue* Q )
{

    Course* ptrCourse;
    char* word = (char*)malloc(sizeof(char)* MAX_LENGTH);
for(int f = 0 ; f < numCourses  ; f++)
    {
        printf("%d::Course:%s , Indegree:%d\n",f, inDegreeArray[f]->Course,inDegreeArray[f]->Indegree);
    }
for(int i = 0 ; i < numCourses ; i++)
     {
        if(inDegreeArray[i] -> Indegree == 0)
         {
             EnQueue(inDegreeArray[i] -> Course , Q);
         }
     }
     PrintQueue(Q);
     int index = 0;
         while(!isEmptyQ() && inDegreeArray[index] -> Indegree >= 0)
         {
             DeQueue(word , Q);
             PrintQueue(Q);
             printf("\nPRINT\n");
             EnQueue(word , QPrint);
             index = searchCourse(word , Graph);
             if(index != -1)
             {
                 ptrCourse = Graph[index] -> Courses;
                 while(ptrCourse != NULL && ptrCourse -> Course != NULL )
                 {
                     printf("ptrCourse -> Course:: %s\n", ptrCourse -> Course);
                     index = searchIndegree(inDegreeArray , ptrCourse -> Course );
                     printf("index::%d\n",index);
                     inDegreeArray[index] -> Indegree--;
                     printf("inDegreeArray[index] -> Indegree::%d\n",inDegreeArray[index] -> Indegree);
                     if(inDegreeArray[index] -> Indegree == 0)
                     {
                         printf("*********** %s\n",inDegreeArray[index] -> Course);
                         EnQueue(inDegreeArray[index] -> Course ,Q);
                     }

                    ptrCourse = ptrCourse -> Next;
                 }
                 printf("\n\n");
                 PrintQueue(Q);
             }
             else
             {
                DeQueue(word , Q);
                printf("PRINT\n");
                EnQueue(word , QPrint);
             }


         }
         //print
         while(!isEmptyQ())
         {
             DeQueue(word , QPrint);
             printf("%s\n",word);
         }
//if(counter < numCourses)
//    {
//     for(int i = 0 ; i < numCourses ; i++)
//     {
//        if(inDegreeArray[i] -> Indegree == 0)
//         {
//             inDegreeArray[i] -> Course[strcspn(inDegreeArray[i] -> Course, "\n")] = '\0';
//             //push(inDegreeArray[i] -> Course ,inDegreeArray[i] -> Indegree , stack );
//             counter++;
//             inDegreeArray[i] -> Indegree = -1;
//         }
//     }
//     char s1[MAX_LENGTH],s2[MAX_LENGTH];
//
//     for(int i = 0 ; i < numCourses ; i++)
//     {
//         if(inDegreeArray[i] -> Indegree == -1)
//         {
//             for(int j = 0 ; j < numCourses ;j++)
//            {
//                Graph[j]->Prerequisite[strcspn(Graph[j]->Prerequisite, "\n")] = '\0';
//                inDegreeArray[i] -> Course[strcspn(inDegreeArray[i] -> Course, "\n")] = '\0';
//                if(strcmp(inDegreeArray[i] -> Course , Graph[j]->Prerequisite) == 0)
//                {
//                    ptrCourse = Graph[j] -> Courses;
//                    while(ptrCourse != NULL)
//                    {
//                        strcpy(s2,ptrCourse -> Course);
//                        //s2[strcspn(s2, "\n")] = '\0';
//                        for(int k = 0 ; k < numCourses ; k++)
//                        {
//                            strcpy(s1 ,inDegreeArray[k]->Course );
//
//                            //s1[strcspn(s1, "\n")] = '\0';
//
//                            if(strcmp(s1, s2) == 0)
//                            {
//                                inDegreeArray[k]->Indegree--;
//                                inDegreeArray[i] -> Indegree == -99;
//
//                            }
//
//                        }
//                          ptrCourse = ptrCourse -> Next;
//                    }
//                   // break;
//                }
//
//            }
//         }
//
//     }
//
//  }
//}
}

