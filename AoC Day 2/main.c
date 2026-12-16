/* Author: Dre Harm
 * Date: 12/14/26
 * Advent of Code Day 2 Part 1
 */

#include <stdio.h>

int main(void) {
  char fileName[] = "input.txt";
  FILE *myFile = fopen(fileName, "r");

  char program[2000];
  char *programPointer = program;

  char waypoints[] = "roygbv";
  char *waypointPointer = waypoints + 1;

  int totalDistance = 1; // starting at 1 since we initially want look at 'o' instead of 'r'
  int currentDistance = 0;

  // load the input file into the program array
  int i = 0, c;
  while ((c = fgetc(myFile)) != EOF && c != '\n') {
    program[i] = (char)c;
    i++;
  }
  
  fclose(myFile);

  for (; *programPointer != '\0'; programPointer++) { // ex. o b b v b
    for (; *waypointPointer != '\0'; waypointPointer++) { // r o y g b v
      // there was a match
      if (*programPointer == *waypointPointer) {
        totalDistance += currentDistance;
        currentDistance = 1;
        if (*waypointPointer == 'v') waypointPointer = waypoints;
        else waypointPointer++;
        break;
      }

      // got to the last item in waypoint and need to loop
      if (*waypointPointer == 'v') {
        waypointPointer = waypoints;
        programPointer--;
        currentDistance++;
        break;
      }
      
      // increase the distance count since we're moving to the next waypoint
      currentDistance++;
    }
  }

  printf("Total Distance: %d\n", totalDistance);

  return 0;
}
