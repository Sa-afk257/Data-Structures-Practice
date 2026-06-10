//Sara Al Souqi
//1221618
//section:3
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
# define WORD_MAX 50
int numberOfWord = 0;    // to find the number of word to calculate the size of hash table based on it.
int TableSize = 0;
int newTableSize = 0;
typedef struct AVLnode *AVLNode;

struct AVLnode
{
    char* Element; // String element stored in the node
    AVLNode Left;     // Pointer to the left child
    AVLNode Right;    // Pointer to the right child
    int Height;       // Height of the node
    int frequency ;   // Frequency of the element
    int count;
};

typedef struct Hash
{
    char word[WORD_MAX];
    int frequency;
}Hash;
// Function prototypes for AVL
AVLNode inputFile(AVLNode tree);
AVLNode Insert(char* X, AVLNode T);
AVLNode Delete(int X, AVLNode T);
void PrintInOrder( AVLNode t);
int Height( AVLNode P );
AVLNode singleRotateWithLeft(AVLNode K2);
AVLNode singleRotateWithRight(AVLNode K1);
AVLNode doubleRotateWithLeft(AVLNode K3);
AVLNode doubleRotateWithRight(AVLNode K1);
AVLNode findMin(AVLNode T);
int max(int a, int b);
AVLNode createAVLTree();
void DisplayMainMenu();

// Function prototypes for Hash Table
int counter = 0;
int i = 0;
int tableSize();
int isPrime(int n);
unsigned long int hash(char* key, Hash* hashTable);
int checkLoadFactor(int counter);
Hash* HashInsert(char* word , int frequency ,Hash* hashTable);
void traverseInOrderFromAVLToHash(AVLNode t ,Hash* hashTable );
int HashSearch(char* word, Hash* hashTable ,int* hashIndex2);
void HashDelete(char* word, Hash* hashTable);
void WordCountStatistics(Hash* hashTable, int frequencyThreshold);

int main()
{
    char* word = (char*)malloc(sizeof(char)*WORD_MAX);
    AVLNode tree = NULL;
    tree = createAVLTree(  );   // Create an empty AVL tree
    tree = inputFile(tree);     // Read input from the file and populate the AVL tree
    Hash* hashTable;
    int* hashIndex2 = 0;
    int frequency = 0 , flag = 0 , frequencyThreshold = 0;
int choice;
    do{
    DisplayMainMenu();
    printf("Enter your choice: ");
    scanf("%d", &choice);
    switch (choice) {
            case 1:
                printf("The loaded done\n");
                  break;
            case 2:
                printf("The creation of AVL is done\n");
                break;
            case 3:
                //Insert a word to the AVL tree
               printf("Please enter the word to insert it on the AVL Tree\n");
               getchar();
               scanf("%s",word);
              tree =  Insert(word , tree);
                printf("The Insert operation done\n");
                break;
            case 4:
                //Delete word from the AVL Tree
                printf("Please enter the word to delete it from the AVL Tree\n");
                scanf("%s",word);
                tree = Delete(word , tree);
                printf("The Delete operation done\n");
                   break;
            case 5:
                // Print the tree in in-order traversal
                printf("print the tree (In-Order):\n");
                printf("  The word  :   frequency\n");
                PrintInOrder(tree);
                 break;
            case 6:
                //Hash Table Creation
                flag = 1;
                TableSize = tableSize();
                hashTable = (Hash*)malloc(TableSize* sizeof(struct Hash));
                for (int i = 0; i < TableSize; i++)
                    {
                     strcpy(hashTable[i].word, "1");
                     hashTable[i].frequency = 0;
                    }
                    //traverse the tree and insert each word and its frequency into a hash table.
                    traverseInOrderFromAVLToHash(tree ,hashTable);
                    printf("The creation of Hash table is done\n");
                break;
            case 7:
                // Insert a Word to the Hash Table
                if(flag == 0)
                {
                    printf("To insert new word to hash table you should at first make creation for Hash Table .. please enter option 6\n");
                }
                else
                {
                    printf("Please enter the word to insert it on the Hash Table\n");
                    getchar();
                    scanf("%s",word);
                     hashTable = HashInsert(word,frequency,hashTable);
                     printf("The Insert operation done\n");
                }
                break;
            case 8:
                //Delete word from the Hash Table
                if(flag == 0)
                {
                    printf("To Delete the word from hash table you should at first make creation for Hash Table .. please enter option 6\n");
                }
                else
                {
                    printf("Please enter the word to Delete it from the Hash Table\n");
                    getchar();
                    scanf("%s",word);
                    HashDelete(word , hashTable);
                    printf("The Delete operation done\n");
                }
                  break;
            case 9:
                // search for a word and retrieve the frequency of that word directly from the hash table.
                if(flag == 0)
                {
                    printf("To make search for word in hash table you should at first make creation for Hash Table .. please enter option 6\n");
                }
                else
                {
                    printf("Please enter the word to search it on the Hash Table\n");
                    getchar();
                    scanf("%s",word);
                     frequency = HashSearch(word,hashTable, &hashIndex2 );
                     if(frequency == 0)
                        printf("Does Not Exist!!\n");
                    else
                        printf("index:%d ,Frequency = %d\n",hashIndex2,frequency);
                }
                break;
            case 10:
                // statistics such as total number of unique words, most frequent word, and words repeated more than specific threshold in the tree from the hash table
                if(flag == 0)
                {
                    printf("To print the hash table you should at first make creation for Hash Table .. please enter option 6\n");
                }
                else
                    printHashTable(hashTable);
                    printf("Enter the frequency threshold: ");
                    scanf("%d", &frequencyThreshold);
                    WordCountStatistics(hashTable , frequencyThreshold);
                break;
             default:

                printf("Invalid choice. Please try again.\n");
                break;
        }
}while (choice != 11);

    return 0;
}
void DisplayMainMenu()
{
     printf("Menu:\n");
        printf("1. Load data from the file.\n"
               "2. Create the AVL tree.\n"
               "3. Insert a word to the AVL tree.\n"
               "4. Delete a word from the AVL tree.\n"
               "5. Print the words as sorted in the AVL tree.\n"
               "6. Create the Hash Table.\n"
               "7. Insert a word to the Hash table.\n"
               "8. Delete a word from the hash table.\n"
               "9. Search for a word in the hash table and print its frequency.\n"
               "10. Print words statistics.\n"
               "11. Exit the application.\n");
}
AVLNode inputFile( AVLNode tree)
{
    // Function to read input from a file and insert words into the AVL tree
FILE* file = fopen("input.txt", "r");
    if (file == NULL)
        {
        printf("Failed to open the file.\n");
        return 0;
        }
        char line[200];
    while (fgets(line, sizeof(line), file) != NULL)
        {
            if (line[0] == '\n' || line[0] == '\0')
            {
                break;
            }
        // Tokenize the line
        char *userTok = strtok(line, " \t\n");
        while (userTok != NULL) {
            // Process each token
            char* cleanToken = (char*)malloc(sizeof(char)* strlen(userTok));
            int index = 0;
        // Clean the token by converting to lowercase and removing non-alphabetic characters
            for (int i = 0; userTok[i] != '\0'; i++)
            {
                    char lowerChar = tolower(userTok[i]);
                    if (lowerChar >= 'a' && lowerChar <= 'z')
                    {
                            cleanToken[index++] = lowerChar;
                    }
            }
            cleanToken[index] = '\0'; // Null-terminate the cleaned token
            // Insert the cleaned token into the AVL tree
            tree = Insert(cleanToken,tree);

            userTok = strtok(NULL, " \t\n"); // Get the next token
        }
    }
    fclose(file);
    return tree;
}
AVLNode createAVLTree()
{
    // Function to create an empty AVL tree
    return NULL;
}
int max(int a, int b)
{
    // Function to get the maximum of two integers
    return (a > b) ? a : b;
}
int Height(AVLNode T)
{
    // Function to get the height of a node
    if (T == NULL)
        return -1;
    else
        return T -> Height;
}
AVLNode singleRotateWithLeft(AVLNode K2)
{
    if (K2 == NULL) {
        return NULL;
    }

    // Check if K2->Left is NULL
    if (K2->Left == NULL) {
        return K2;
    }
    AVLNode K1 = K2 -> Left;
    K2 -> Left = K1 -> Right;
    K1 -> Right = K2;
    K2 -> Height = max(Height(K2 -> Left), Height(K2 -> Right)) + 1;
    K1 -> Height = max(Height(K1->Left), K2->Height) + 1;
    return K1;
}
AVLNode singleRotateWithRight(AVLNode K1)
{
    AVLNode K2 = K1 -> Right;
    K1 -> Right = K2 -> Left;
    K2 -> Left = K1;
    K1 -> Height = max(Height(K1 -> Left), Height(K1 -> Right)) + 1;
    K2 -> Height = max(Height(K2 -> Right), K1 -> Height) + 1;
return K2;
}
AVLNode doubleRotateWithLeft(AVLNode K3)
{
    K3 -> Left = singleRotateWithRight(K3 -> Left);
    return singleRotateWithLeft(K3);
}
AVLNode doubleRotateWithRight(AVLNode K1)
{
    K1 -> Right = singleRotateWithLeft(K1 -> Right);
    return singleRotateWithRight(K1);
}
AVLNode findMin(AVLNode T)
{
    if (T == NULL)
        return NULL;
    else if (T -> Left == NULL)
        return T;
    else
        return findMin(T -> Left);
}
AVLNode Insert(char* X, AVLNode T)
{
    if (T == NULL)
        {
            T = (AVLNode)malloc(sizeof(struct AVLnode));
            if (T == NULL)
            {
                printf("Out of memory!\n");
                exit(1);
            }

            T -> Element = malloc(strlen(X) + 1);
            strcpy(T->Element, X);
            T -> frequency = 1;
            T -> count =  ++numberOfWord;
            T -> Height = 1;
            T -> Left = T -> Right = NULL;
            return T;
        }

    else if (strcmp(X , T -> Element) < 0)
        {
            T -> Left = Insert(X, T -> Left);
            if (Height(T -> Left) - Height(T -> Right) == 2)
            {
                if (X < T -> Left -> Element)
                    T = singleRotateWithLeft(T);
                else
                    T = doubleRotateWithLeft(T);
            }
        }

    else if (strcmp(X , T -> Element) > 0)
        {
            T -> Right = Insert(X, T -> Right);
            if (Height(T -> Right) - Height(T -> Left) == 2)
            {
                if (X > T -> Right -> Element)
                    T = singleRotateWithRight(T);

                else

                    T = doubleRotateWithRight(T);
            }
        }
    else
        T -> frequency++;

    T -> Height = max(Height(T -> Left), Height(T -> Right)) + 1;
    return T;
}
AVLNode Delete(int X, AVLNode T)
{
    AVLNode temp;
    if (T == NULL)
        {
            printf("Element not found\n");
            return T;
        }

    else if (strcmp(X , T -> Element) < 0)
        {
            T -> Left = Delete(X, T -> Left);
            if (Height(T -> Right) - Height(T -> Left) == 2)
            {
                if (Height(T -> Right -> Left) > Height(T -> Right -> Right))
                    T = doubleRotateWithRight(T);
                else
                    T = singleRotateWithRight(T);

            }
        }
    else if (strcmp(X , T -> Element) > 0)
        {
            T -> Right = Delete(X, T -> Right);
            if (Height(T -> Left) - Height(T -> Right) == 2)
            {
                if (Height(T -> Left -> Right) > Height(T -> Left -> Left))
                    T = doubleRotateWithLeft(T);
                else
                    T = singleRotateWithLeft(T);
            }
        }

    else
        {
                if (T -> Left == NULL && T -> Right == NULL)
                {
                    free(T);
                    T = NULL;
                }

                else if (T -> Left == NULL)
                {
                    temp = T;
                    T = T -> Right;
                    free(temp);
                }

                else if (T -> Right == NULL)
                {

                    temp = T;
                    T = T -> Left;
                    free(temp);
                }
                else
                {

                    temp = findMin(T -> Right);
                    strcpy(T -> Element , temp -> Element);
                    T -> frequency = temp -> frequency;
                    T -> Right = Delete(T -> Element, T -> Right);
                    if (Height(T -> Left) - Height(T -> Right) == 2)
                    {
                        if (Height(T -> Left -> Right) > Height(T -> Left -> Left))
                            T = doubleRotateWithLeft(T);
                        else
                            T = singleRotateWithLeft(T);
                    }
                }
    }

    if (T != NULL)
        T -> Height = max(Height(T -> Left), Height(T -> Right)) + 1;
    numberOfWord--;
    return T;
}
void PrintInOrder(AVLNode t)
{
    if (t != NULL)
    {
        PrintInOrder(t -> Left);
        printf("%10s  :  %5d\n", t -> Element, t -> frequency);
        PrintInOrder(t -> Right);
    }
}
//--------------------------------------------------------
// Hash function
int tableSize()
{
   TableSize = 2* numberOfWord;
   while (!isPrime(TableSize))
        TableSize++;
    return TableSize;
}
int isPrime(int n)
{
    if (n <= 1) {
        return 0;  // 1 is not a prime number
    }

    if (n == 2) {
        return 1;  // 2 is a prime number
    }

    if (n % 2 == 0) {
        return 0;  // All even numbers except 2 are not prime
    }

    int j;
    for (j = 3; j * j <= n; j += 2)
    {
        if (n % j == 0)
        {
            return 0;
        }
    }

    return 1;
}
unsigned long int hash(char* key ,Hash* hashTable)   // function to calculate hash index
{
    unsigned long int hashValue = 0;
    printf("key:%s\n",key);
    while( *key != '\0' )
    {
        hashValue = (hashValue << 5 ) + *key++;
    }
    if(hashValue < 0)
        hashValue *= -1;
    printf("hashValue:%d\n",hashValue);
    return hashValue ;
}
int checkLoadFactor(int counter)
{
    if (((float)counter/(float)TableSize) > 0.75)
        return 0;
    return 1;
}
void traverseInOrderFromAVLToHash(AVLNode t ,Hash* hashTable )  // function to traverse data from AVL to hash table
{
     if (t != NULL)
    {
        traverseInOrderFromAVLToHash(t -> Left , hashTable);
        hashTable = HashInsert(t -> Element ,t -> frequency, hashTable);
        traverseInOrderFromAVLToHash(t -> Right ,hashTable);
    }
}
Hash* HashInsert(char* word , int frequency ,Hash* hashTable)
{
    unsigned long int hashValue = hash(word , hashTable);
    int hashIndex = hashValue % TableSize;       //calculate the index
    int newIndex = 0 , flag = 0;;
    int R = numberOfWord;
    while(!isPrime(R))      //to get prime number less than size
        R--;
    if (checkLoadFactor(counter))       //check if the table filled more than 0.75 of table size
    {
        //hash table is possible 4 cases :
        if ( strcmp(hashTable[hashIndex].word, "1") == 0 )  //first case: the index is empty
            {
                //insert at empty index
                strcpy(hashTable[hashIndex].word, word);
                if(frequency == 0)  //in case when delete word the frequency become 0
                    hashTable[hashIndex].frequency = 1;
                else
                hashTable[hashIndex].frequency = frequency;
                counter++;
            }
            else if(strcmp(hashTable[hashIndex].word, word) == 0)   //second case: the word in index is already exist
            {
                //case that the word already exist then increase the frequency
                hashTable[hashIndex].frequency += 1;
            }
            else if(strcmp(hashTable[hashIndex].word, "2") == 0)    //third case: in case the user delete word then if he want to insert string :
            {
                for(i = 0 ; newIndex < TableSize ; i++ ) //check all collision possible
                    {
                        newIndex = (hashIndex + i * (R - (hashValue % R))) % TableSize;
                        hashIndex = newIndex;
                        if(strcmp(hashTable[hashIndex].word, "1") == 0) //first if the index contain the initial value that mean not collision happen more
                            break;
                        if(strcmp(hashTable[hashIndex].word, word) == 0) //if the word already exist
                        {
                            hashTable[hashIndex].frequency ++;
                            flag = 1;
                            break;
                        }
                        else // if there are word already store in index then will make continue to check all collision happened
                            continue;
                    }
                    if(flag == 0) // in case if the word will insert it does not exist
                    {
                        i = 0;
                        hashIndex = hashValue % TableSize;
                         while ((strcmp(hashTable[hashIndex].word, "1") != 0 && strcmp(hashTable[hashIndex].word, "2") != 0)&& (strcmp(hashTable[hashIndex].word, word) != 0 ) )
                            {
                                //collision case
                                newIndex = (hashIndex + i * (R - (hashValue % R))) % TableSize;
                                hashIndex = newIndex;
                                i++;
                            }
                           strcpy(hashTable[hashIndex].word, word);
                           if(frequency == 0)  //in case when delete word the frequency become 0
                                hashTable[hashIndex].frequency = 1;
                            else
                                hashTable[hashIndex].frequency = frequency;
                            counter++;
                    }
            }
              else //fourth case: insert new word and collision happen
                {
                    while ((strcmp(hashTable[hashIndex].word, "1") != 0 && strcmp(hashTable[hashIndex].word, "2") != 0)&& (strcmp(hashTable[hashIndex].word, word) != 0 ) )
                    {
                        //collision case
                        newIndex = (hashIndex + i * (R - (hashValue % R))) % TableSize;
                        hashIndex = newIndex;
                        i++;
                    }
                    if ( strcmp(hashTable[hashIndex].word, "1") == 0  || strcmp(hashTable[hashIndex].word, "2") == 0 )
                    {
                        //insert at empty index
                        strcpy(hashTable[hashIndex].word, word);
                        if(frequency == 0)  //in case when delete word the frequency become 0
                            hashTable[hashIndex].frequency = 1;
                        else
                            hashTable[hashIndex].frequency = frequency;
                            counter++;
                    }
                    else
                    {
                        //case that the word already exist then increase the frequency
                        hashTable[hashIndex].frequency += 1;
                    }
                }

            }
    else // in case the table has element more than 0.75 of table size in this case should make Rehash
    {
        //ReHash case
        i = 0;
        int prevSize = TableSize;
        newTableSize = TableSize*2 ;
        while(!isPrime(newTableSize))
            newTableSize++;
        TableSize = newTableSize;
        Hash* NewHashTable = (Hash*)malloc(newTableSize * sizeof(struct Hash));
        for (int j = 0; j < newTableSize; j++)
        {
            strcpy(NewHashTable[j].word, "1");
            NewHashTable[j].frequency = 0;
        }
        counter = 0;
        for(int i = 0 ; i < prevSize ; i++)
        {
            if (strcmp(hashTable[i].word, "1") != 0)
                NewHashTable = HashInsert(hashTable[i].word , hashTable[i].frequency , NewHashTable);
        }
        hashTable = NewHashTable;
     }
     i = 0;
    return hashTable;
   }
int HashSearch(char* word, Hash* hashTable ,int* hashIndex2)
{
    int newIndex = 0;
    i = 0;
    int R = numberOfWord;
    while(!isPrime(R))
        R--;
    unsigned long int hashValue = hash(word , hashTable);
    int hashIndex = hashValue % TableSize;
    while ( ( strcmp(hashTable[hashIndex].word, "2") == 0 || strcmp(hashTable[hashIndex].word, word) != 0 ) )
    {
        i++;
        newIndex = (hashIndex + i * (R - (hashValue % R))) % TableSize;
        hashIndex = newIndex;
    }
    *hashIndex2 = hashIndex;
    return hashTable[hashIndex].frequency;
}
void HashDelete(char* word, Hash* hashTable)
{
    int* flag = 0;
    int* hashIndex2 = 0;
    int frequency = HashSearch(word,hashTable ,&hashIndex2 );
    int hashIndex = hashIndex2;
    if(frequency == 0)
    {
        printf("Does Not Exist!!\n");
        return;
    }
    else
    {
        strcpy(hashTable[hashIndex].word, "2");
        hashTable[hashIndex].frequency = 1;
    }

}
void printHashTable(Hash* hashTable)
{
    printf("Hash Table:\n");
    for (int i = 0; i < TableSize; i++)
        {
        if (strcmp(hashTable[i].word, "1") != 0)
        {
            printf("Index %d: Key = %s, Frequency = %d\n", i, hashTable[i].word, hashTable[i].frequency);
        }
    }
}
void WordCountStatistics(Hash* hashTable, int frequencyThreshold)
{
    int totalUniqueWords = 0;
    int mostWordFrequency = 0;
    char mostFrequentWord[WORD_MAX] = "";
     int wordsAboveThreshold = 0;
    for (int i = 0; i < TableSize; i++)
    {
        if (hashTable[i].word[0] != "1" || hashTable[i].word[0] != "2")
            {
                if(hashTable[i].frequency == 1)
                    totalUniqueWords++;
                if(hashTable[i].frequency > frequencyThreshold)
                {
                    wordsAboveThreshold++;
                }
                if(mostWordFrequency < hashTable[i+1].frequency)
                {
                    strcpy(mostFrequentWord, hashTable[i+1].word);
                    mostWordFrequency = hashTable[i+1].frequency;
                }
            }
    }
    printf("Total Unique Words: %d\n", totalUniqueWords);
    printf("Most Frequent Word: '%s' (Frequency: %d)\n", mostFrequentWord, mostWordFrequency);
    printf("Words Repeated More Than %d Times: %d\n", frequencyThreshold, wordsAboveThreshold);

}
