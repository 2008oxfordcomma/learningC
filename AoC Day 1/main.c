/* Author: Dre Harm
 * Date: 12/13/26
 * Advent of Code Day 1
*/

#include <omp.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
  int key;
  int value;
} KeyValue;

int main(void) {
  int ch, lines = 0;
  char fileName[] = "input.txt";
  FILE *myFile = fopen(fileName, "r");

  do {
    ch = fgetc(myFile);
    if (ch == '\n') {
      lines++;
    }
  } while (ch != EOF);

  rewind(myFile);

  int input[lines];
  char line[100];

  int counter = 0;
  while (fgets(line, sizeof(line), myFile) != NULL) {
    input[counter] = atoi(line);
    counter++;
  }

  fclose(myFile);

  KeyValue occurances[lines]; // if each input is different, we need space to store each pair
  int length = 0;

  for (int i = 0; i < lines; i++) { // for each input
    // printf("Checking for key: %d\n", input[i]);
    bool exists = false;

    // check if input already exists
    for (int j = 0; j < length; j++) { // for each entry, check if there is an existing key
      if (occurances[j].key == input[i]) {
        exists = true;
        occurances[j].value++;
        // printf("%d does exist, current count: %d\n", occurances[j].key, occurances[j].value);
      }
    }

    // needs to be added
    if (!exists) {
      // printf("%d Does not exist, adding\n", input[i]);
      occurances[length] = (KeyValue){input[i], 1};
      length++;
    }
  }

  // loop through and find the biggestValue
  // move the biggest value into available slot in sortedArray
  // remove the biggestValue from originalList
  KeyValue sortedArray[length];
  int availableSortedArray = 0;
  int biggestKey = occurances[0].key, biggestValue = occurances[0].value, biggestIndex;
  
  for (int i = 0; i < length; i++) {

    for (int y = 0; y < length; y++) {
      // printf("%d\n", occurances[y].value);
      if (occurances[y].value != 0) {
        biggestKey = occurances[y].key;
        biggestValue = occurances[y].value;
        biggestIndex = y;
      }
    }

    // printf("Run: %d\n", i);
    for (int j = 0; j < length; j++) {
      
      if (occurances[j].value > biggestValue) {
        // printf("New biggest value found: %d @ %d\n", occurances[j].value, j);
        biggestKey = occurances[j].key;
        biggestValue = occurances[j].value;
        biggestIndex = j;
      }
    }

    // printf("Adding (%d, %d) to sorted array @ index: %d\n", biggestKey, biggestValue, availableSortedArray);
    
    sortedArray[availableSortedArray] = (KeyValue) {biggestKey, biggestValue};
    availableSortedArray++;
    occurances[biggestIndex].value = 0;

    //printf("\nOriginal List\n");
    //for (int x = 0; x < length; x++) {
      //printf("Key: %d, Value: %d\n", occurances[x].key, occurances[x].value);
    //}
  }
  
  int sum = sortedArray[length - 1].key;

  for (int i = 2; i <= 3; i++) {
    sum *= sortedArray[length - i].key;
  }

  printf("%d\n", sum);


  return 0;
}
