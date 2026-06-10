// Sara Al Souqi 1221618
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
typedef struct Town {
    char TownName[50];
    double population;
    struct Town* Next;
    struct Town* prev;
} Town;

typedef struct District {
    char DistrictName[50];
    Town* TownList;
    struct District* Next;
    struct District* prev;
} District;

typedef District* list;
District* buckets[27];
District* createList()
{
    District* newList = (District*)malloc(sizeof(struct District));
    if (newList == NULL) {
        return NULL;
    } else {
        newList->Next = NULL;
        newList->prev = NULL;
        newList->TownList = (Town*)malloc(sizeof(struct Town));
        if (newList->TownList == NULL) {
            free(newList);
            return NULL;
        } else {
            newList->TownList->Next = NULL;
            newList->TownList->prev = newList;
        }
    }
    return newList;
}

void insertNodeDistrict(char DistrictName[], list DistrictList, list posDistrict)
{
    list ptrDistrict = (District*)malloc(sizeof(struct District));
    if (ptrDistrict == NULL) {
        printf("Memory allocation failed for DistrictNode\n");
        return;
    }
    strcpy(ptrDistrict->DistrictName, DistrictName);
    ptrDistrict->Next = NULL;
    ptrDistrict->prev = NULL;
    if (posDistrict->Next == NULL) {
        posDistrict->Next = ptrDistrict;
        ptrDistrict->prev = posDistrict;
    } else {
        ptrDistrict->Next = posDistrict->Next;
        posDistrict->Next = ptrDistrict;
        ptrDistrict->prev = posDistrict;
        ptrDistrict->Next->prev = ptrDistrict;
    }
    Town* TownHead = (Town*)malloc(sizeof(struct Town));
    ptrDistrict->TownList = TownHead;
    TownHead->Next = NULL;
    TownHead->prev = ptrDistrict;
}

void insertNodeTown(double population, char townName[], Town* posTown)
{
    Town* ptrTown = (Town*)malloc(sizeof(struct Town));
    if (ptrTown == NULL) {
        printf("Memory allocation failed for Town Linked list\n");
        return;
    }

    strcpy(ptrTown->TownName, townName);
    ptrTown->population = population;

    ptrTown->Next = NULL;
    ptrTown->prev = NULL;
    if (posTown->Next != NULL) {
        ptrTown->Next = posTown->Next;
        posTown->Next = ptrTown;
        ptrTown->prev = posTown;
        ptrTown->Next->prev = ptrTown;
    } else {
        posTown->Next = ptrTown;
        ptrTown->prev = posTown;
    }
}

District* searchDistrict(char DistrictName[], District* DistrictList)
{
    District* p = DistrictList->Next;
    while (p != NULL) {
        if (strcmp(p->DistrictName, DistrictName) == 0) {
            return p;
        }
        p = p->Next;
    }
    return NULL;
}

Town* searchTown(char TownName[], Town* TownList)
{
    Town* pTown = TownList->Next;
    while (pTown != NULL) {
        if (strcmp(pTown->TownName, TownName) == 0) {
            return pTown;
        }
        pTown = pTown->Next;
    }
    return NULL;
}

void printData(District* districtList)
{
    if (districtList == NULL || districtList -> Next == NULL) {
        printf("List is empty\n");
        return;
    }
    District* district = districtList->Next;
    while (district != NULL) {
        printf("District: %s\n", district->DistrictName);

        Town* town = district->TownList->Next;
        while (town != NULL) {
            printf("  Town: %s\n", town->TownName);
            printf("  Population: %.2f\n", town->population);

            town = town->Next;
        }

        district = district->Next;
    }
}

void freeList(District* districtList)
{
    if (districtList == NULL) {
        return;
    }
    District* district = districtList->Next;
    while (district != NULL) {
        Town* town = district->TownList->Next;
        while(town != NULL) {
            Town* temp = town;
            town = town->Next;
            free(temp);
        }

        District* temp = district;
        district = district->Next;
        free(temp);
    }

    free(districtList);
}

list inputFile(District* DistrictList)
{
    FILE* file = fopen("districts.txt", "r");
    if (file == NULL) {
        printf("Failed to open the file.\   `n");
        return 1;
    }

    if (DistrictList == NULL) {
        printf("Failed to create the district list.\n");
        return 1;
    }

    char line[100];
    char* districtName;
    char* townName;
    double population = 0.0;
    while (fgets(line, sizeof(line), file) != NULL) {
            if (line[0] == '\n' || line[0] == '\0') {
            break;
        }
         districtName = strtok(line, "|");
         townName = strtok(NULL, "|");
         double population = atof(strtok(NULL, "|"));

        District* foundDistrict = searchDistrict(districtName, DistrictList);
        if (foundDistrict == NULL) {
            insertNodeDistrict(districtName, DistrictList, DistrictList);
            foundDistrict = DistrictList->Next;
        }

        Town* foundTown = searchTown(townName, foundDistrict->TownList);
        if (foundTown == NULL) {
            insertNodeTown(population, townName, foundDistrict->TownList);
        }
    }

    fclose(file);
    return DistrictList;
}

void DeleteDistrictNode(District* DistrictList ,char DistrictName [])
{
    District* del = DistrictList;
        if(DistrictList == NULL)
        {
            printf("\nDoes not exist list\n");
            return;
        }
        del = searchDistrict(DistrictName , del);
        if(del != NULL)
        {
            if(del -> TownList != NULL)
            {
                Town* delTown = del -> TownList;
                Town* nextTown = delTown -> Next;
                while(nextTown != NULL)
                {
                   if(nextTown -> Next != NULL)
                   {
                       nextTown -> Next -> prev = delTown;
                   }
                   delTown -> Next = nextTown -> Next;
                   nextTown -> Next = NULL;
                   nextTown -> prev = NULL;
                   free(nextTown);
                   nextTown = delTown -> Next;
                }
                del -> TownList = NULL;
                delTown -> prev = NULL;
                free(delTown);
            }
            District* prevDel = del -> prev;
            if(del -> Next != NULL)
            {
                del -> Next -> prev = prevDel;
            }
            prevDel -> Next = del -> Next;
            del -> Next = NULL;
            del -> prev = NULL;
            free(del);
        }
        else
        {
            printf("\nDoes not exist\n");
        }
}

void DeleteTownNode(District* DistrictList , char DistrictName[] ,char TownName[])
{
   District* del = DistrictList;

        if(DistrictList == NULL)
        {
            printf("\nDoes not exist list\n");
            return;
        }
        del = searchDistrict(DistrictName , del);
        if(del != NULL)
        {
           Town* delTown = searchTown(TownName ,del -> TownList);

           if(delTown != NULL)
           {
               Town* prevTown = delTown -> prev;
               if(delTown -> Next != NULL)
                    {
                        delTown -> Next -> prev = prevTown;
                        delTown -> Next = NULL;
                    }
                   prevTown-> Next = delTown -> Next;
                   delTown -> prev = NULL;
                   free(delTown);
           }
            else
            {
                printf("\nThe Town Does Not Exist\n");
            }
           }
        else
        {
            printf("The District Does Not Exist");
        }
}

void calculatePalestinePopulation(District* DistrictList)
{
    // Implement the functionality to calculate the population of Palestine
    double totalPopulation = 0.0;
    if (DistrictList == NULL || DistrictList->Next == NULL) {
        printf("No districts available.\n");
        return;
    }

    District* district = DistrictList->Next;
    while (district != NULL) {
        Town* town = district->TownList->Next;
        while (town != NULL) {
            totalPopulation += town->population;
            town = town->Next;
        }
        district = district->Next;
    }

    printf("The total population of Palestine: %.2f\n", totalPopulation);
}

void calculatePopulation(District* DistrictList)
{
    // Implement the functionality to calculate the maximum and minimum town population
    double maxPopulation = 0.0;
    double minPopulation = -1.0; // To identify the first town's population as the minimum
    char maxPopulationTown[50];
    char minPopulationTown[50];

    if (DistrictList == NULL || DistrictList->Next == NULL) {
        printf("No districts available.\n");
        return;
    }

    District* district = DistrictList->Next;
    while (district != NULL) {
        Town* town = district->TownList->Next;
        while (town != NULL) {
            if (town->population > maxPopulation) {
                maxPopulation = town->population;
                strcpy(maxPopulationTown, town->TownName);
            }
            if (minPopulation == -1 || town->population < minPopulation) {
                minPopulation = town->population;
                strcpy(minPopulationTown, town->TownName);
            }
            town = town->Next;
        }
        district = district->Next;
    }

    printf("The maximum town population: %.2f (Town: %s)\n", maxPopulation, maxPopulationTown);
    printf("The minimum town population: %.2f (Town: %s)\n", minPopulation, minPopulationTown);
}
void saveToFile(District* DistrictList)
{
    FILE* file = fopen("sorted_districts.txt", "w");
    if (file == NULL) {
        printf("Failed to open the file for writing.\n");
        return;
    }

    if (DistrictList == NULL || DistrictList->Next == NULL) {
        printf("No districts available to save.\n");
        fclose(file);
        return;
    }

    District* district = DistrictList->Next;
    while (district != NULL) {
        fprintf(file, "%s | ", district->DistrictName);

        double totalPopulation = 0.0;
        Town* town = district->TownList->Next;
        while (town != NULL) {
            fprintf(file, "%s | %.2f\n", town->TownName, town->population);
            totalPopulation += town->population;
            town = town->Next;
        }

        fprintf(file, "Total Population: %.2f\n", totalPopulation);

        district = district->Next;
    }

    fclose(file);
}
District* RadixSort(District* originalDistrictList)
{
    int maxLength = 0;
    District* currentDistrict = originalDistrictList->Next;

    // Find the maximum length of town names
    while (currentDistrict != NULL) {
        Town* currentTown = currentDistrict->TownList->Next;
        while (currentTown != NULL) {
            int len = strlen(currentTown->TownName);
            if (len > maxLength) {
                maxLength = len;
            }
            currentTown = currentTown->Next;
        }
        currentDistrict = currentDistrict->Next;
    }

    // Create a new list to hold the sorted districts
    District* sortedDistrictList = (District*)malloc(sizeof(struct District));
    sortedDistrictList->Next = NULL;
    sortedDistrictList->prev = NULL;

    // Create buckets for each character position
    list buckets[27]; // 26 letters + space
    for (int i = 0; i < 27; i++) {
        buckets[i] = (District*)malloc(sizeof(struct District));
        buckets[i]->Next = NULL;
        buckets[i]->prev = NULL;
        buckets[i]->TownList = (Town*)malloc(sizeof(struct Town));
        buckets[i]->TownList->Next = NULL;
        buckets[i]->TownList->prev = buckets[i];
    }

    // Sort by each character position, starting from the least significant
    for (int pos = maxLength - 1; pos >= 0; pos--) {
        // Distribute towns into buckets based on the character at the current position
        currentDistrict = originalDistrictList->Next;
        while (currentDistrict != NULL) {
            Town* currentTown = currentDistrict->TownList->Next;
            while (currentTown != NULL) {
                int index;
                if (currentTown->TownName[pos] == '\0') {
                    index = 26; // space
                } else {
                    index = tolower(currentTown->TownName[pos]) - 'a';
                }
                insertNodeTown(currentTown->population, currentTown->TownName, buckets[index]->TownList);
                currentTown = currentTown->Next;
            }
            currentDistrict = currentDistrict->Next;
        }

        // Concatenate the buckets back to the sorted list in ascending order
        sortedDistrictList->Next = NULL;
        for (int i = 0; i < 27; i++) {
             District* ptr = buckets[i]->Next;
            while (buckets != NULL) {
                // Create a copy of the district
                District* newDistrict = (District*)malloc(sizeof(struct District));
                strcpy(newDistrict->DistrictName, ptr->DistrictName);
                newDistrict->Next = sortedDistrictList->Next;
                if (sortedDistrictList->Next != NULL) {
                    sortedDistrictList->Next->prev = newDistrict;
                }
                newDistrict->prev = sortedDistrictList;
                sortedDistrictList->Next = newDistrict;

                // Copy the town list of the district
                newDistrict->TownList = (Town*)malloc(sizeof(struct Town));
                newDistrict->TownList->Next = NULL;
                newDistrict->TownList->prev = newDistrict;
                Town* currentTown = buckets[i]->TownList->Next;
                while (currentTown != NULL) {
                    insertNodeTown(currentTown->population, currentTown->TownName, newDistrict->TownList);
                    currentTown = currentTown->Next;
                }

                // Free the bucket
                District* nextBucket = buckets[i]->Next;
                free(buckets[i]->TownList); // Free the town list in the bucket
                free(buckets[i]); // Free the bucket
                buckets[i] = nextBucket;
            }
            buckets[i]->Next = NULL; // Reset the bucket
        }
    }

    // Free the buckets
    for (int i = 0; i < 27; i++) {
        free(buckets[i]);
    }

    return sortedDistrictList;
}
Town* insertionSort(Town* townList)
 {
    if (townList == NULL || townList->Next == NULL) {
        return townList; // List is already sorted or empty
    }

    Town* sortedList = townList;
    townList = townList->Next;
    sortedList->Next = NULL;

    while (townList != NULL) {
        Town* current = townList;
        townList = townList->Next;

        if (current->population < sortedList->population) {
            current->Next = sortedList;
            sortedList = current;
        } else {
            Town* temp = sortedList;

            while (temp->Next != NULL && temp->Next->population < current->population) {
                temp = temp->Next;
            }

            current->Next = temp->Next;
            temp->Next = current;
        }
    }

    return sortedList;
}
int main()
{
    list DistrictList = createList();
    list SortedList = createList();
    int choice;
    char DistrictName [50] ,TownName [50];
    double population;
    District* foundDistrict;
    Town* foundTown;

    do {
        printf("\nMenu:\n");
        printf("1. Load the input file (Palestinian districts and their town with population)\n");
        printf("2. Print the loaded information before sorting (as in the input file format)\n");
        printf("3. Sort the districts alphabetically using Radix sort\n");
        printf("4. Sort the towns for each district based on population in ascending order\n");
        printf("5. Print the sorted information\n");
        printf("6. Add a new district to the list of sorted districts (and sort the list)\n");
        printf("7. Add a new town to a certain district\n");
        printf("8. Delete a town from a specific district\n");
        printf("9. Delete a complete district (and sort the list)\n");
        printf("10. Calculate the population of Palestine, the max and min town population\n");
        printf("11. Print the districts and their total population (without towns details)\n");
        printf("12. Change the population of a town, after prompting the user to enter the district name\n");
        printf("13. Save to output file\n");
        printf("14. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                DistrictList = inputFile(DistrictList);
                break;
            case 2:
                printData(DistrictList);
                break;
            case 3:
                DistrictList = inputFile(DistrictList);
               SortedList = RadixSort(DistrictList);

                break;
            case 4:
               SortedList = SortedList->Next;
                while (SortedList != NULL) {
                    insertionSort(SortedList->TownList);
                    SortedList = SortedList->Next;
                    }
                break;
            case 5:
                printData(SortedList);
                break;
            case 6:

                printf("please inter the distrect name");
                scanf("%s",DistrictName);
                 foundDistrict = searchDistrict(DistrictName, DistrictList);
                if(foundDistrict == NULL){
                    insertNodeDistrict(DistrictName ,DistrictList,foundDistrict);
                SortedList = RadixSort(DistrictList);
                }
                    else
                        printf("its already exist");

                break;
            case 7:
                printf("enter district name and its twon and its population");
                scanf("district name :%s   ,town name:%s ,population: %f ", DistrictName , TownName ,&population);
                 foundDistrict = searchDistrict(DistrictName, DistrictList);
                if (foundDistrict != NULL) {
                       foundTown = searchTown(TownName,foundDistrict -> TownList);
                      if(foundTown == NULL)
                      {
                          insertNodeTown(population,TownName,foundTown);
                      }
                      else
                        printf("its already exist");
                }
                else
                printf("the district does not exist");
                    //insertNodeDistrict(districtName, DistrictList, DistrictList);
                break;
            case 8:
            printf("enter district name and its twon ");
                scanf("district name :%s   ,town name:%s ", DistrictName , TownName );
                 foundDistrict = searchDistrict(DistrictName, DistrictList);
                if (foundDistrict != NULL) {
                      Town* foundTown = searchTown(TownName,foundDistrict -> TownList);
                      if(foundTown != NULL)
                      {
                          DeleteTownNode(DistrictList , DistrictName,TownName);
                      }
                      else
                        printf("not founed town");
                }
                else
                printf("the district does not exist");
                break;
            case 9:
            printf("enter district name ");
                scanf("district name :%s   ", DistrictName );
                 foundDistrict = searchDistrict(DistrictName, DistrictList);
                if (foundDistrict != NULL)
                    DeleteDistrictNode(DistrictList,DistrictName);
                else
                    printf("Does not exist");
                                    break;
            case 10:
                calculatePalestinePopulation(DistrictList);
                break;
            case 11:
                calculatePopulation(DistrictList);

                break;
            case 12:
                printf("enter district name and its twon and its population");
                scanf("district name :%s   ,town name:%s ,population: %f ", DistrictName , TownName ,&population);
                 foundDistrict = searchDistrict(DistrictName, DistrictList);
                if (foundDistrict != NULL) {
                       foundTown = searchTown(TownName,foundDistrict -> TownList);
                      if(foundTown != NULL)
                      {
                        foundTown -> population = population;
                      }
                      else
                        printf("Does not exict");
                }
                else
                {
                    printf("not found the district ");
                }
                break;
            case 13:
                saveToFile(DistrictList);
                break;
            case 14:
                freeList(DistrictList);
                printf("Exiting program.\n");
                break;
            default:
                printf("Invalid choice. Please enter a number between 1 and 14.\n");
                break;
        }
    } while (choice != 14);

    return 0;
}
