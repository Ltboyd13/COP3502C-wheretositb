// Logan Boyd
// Where to Sit?

#include <stdio.h>
#include <string.h>

#define MAX_PEOPLE 10
#define MAX_NAME_LEN 20

// variables
int has_popcorn[MAX_PEOPLE];
int cannot_sit_next_to[MAX_PEOPLE][MAX_PEOPLE];
char names[MAX_PEOPLE][MAX_NAME_LEN]; // 2D array to store names
int num_people, num_pairs;            // number of people and number of pairs
int valid_permutations = 0;           // number of valid permutations

// function to check if a seating arrangement is valid
int is_valid(int arrangement[])
{
    for (int i = 0; i < num_people; i++)
    {
        // Check if adjacent pairs are not allowed to sit next to each other
        if (i < num_people - 1 && cannot_sit_next_to[arrangement[i]][arrangement[i + 1]])
            return 0;
        if (i > 0 && cannot_sit_next_to[arrangement[i]][arrangement[i - 1]])
            return 0;

        // Check if everyone has access to popcorn
        int has_access_to_popcorn = has_popcorn[arrangement[i]];
        if (i > 0) // Check the left neighbor
            has_access_to_popcorn |= has_popcorn[arrangement[i - 1]];
        if (i < num_people - 1) // Check the right neighbor
            has_access_to_popcorn |= has_popcorn[arrangement[i + 1]];

        if (!has_access_to_popcorn)
            return 0;
    }
    return 1;
}


// function to generate all seating arrangements and count valid ones
int generate_arrangements(int arrangement[], int n) {
    if (valid_permutations) return 1;  // Stop if a valid arrangement has already been found

    if (n == num_people) {
        if (is_valid(arrangement)) {
            for (int i = 0; i < num_people; i++) {  // Print the valid arrangement
                printf("%s\n", names[arrangement[i]]);
            }
            valid_permutations = 1;  // Set the flag to true
            return 1;
        }
        return 0;
    } else {
        for (int i = n; i < num_people; i++) {
            // Swap elements at indices n and i
            int temp = arrangement[n];
            arrangement[n] = arrangement[i];
            arrangement[i] = temp;

            // Generate arrangements for the next position
            if (generate_arrangements(arrangement, n + 1)) return 1;  // Stop if a valid arrangement is found

            // Swap elements back to restore the original array
            temp = arrangement[n];
            arrangement[n] = arrangement[i];
            arrangement[i] = temp;
        }
    }
    return 0;
}


int main(int argc, char *argv[])
{

    FILE *fp = fopen(argv[1], "r"); // open file for reading
    if (fp == NULL)
    {
        printf("File not found\n");
        return 1;
    }

    fscanf(fp, "%d %d", &num_people, &num_pairs); // read number of people and number of pairs
    for (int i = 0; i < num_people; i++)
    {
        fscanf(fp, "%s %d", names[i], &has_popcorn[i]); // read names and popcorn status
    }

    // read pairs who cannot sit next to each other
    for (int i = 0; i < num_pairs; i++)
    {
        char name1[MAX_NAME_LEN], name2[MAX_NAME_LEN];
        fscanf(fp, "%s %s", name1, name2);
        int index1 = -1, index2 = -1;
        for (int j = 0; j < num_people; j++)
        {
            if (strcmp(names[j], name1) == 0)
            {
                index1 = j;
            }
            if (strcmp(names[j], name2) == 0)
            {
                index2 = j;
            }
        }
        cannot_sit_next_to[index1][index2] = 1;
        cannot_sit_next_to[index2][index1] = 1;
    }

    // in main function, after reading data
    int arrangement[MAX_PEOPLE];
    for (int i = 0; i < num_people; i++)
        arrangement[i] = i;
    generate_arrangements(arrangement, 0);


    fclose(fp); // close file

    return 0;
}
