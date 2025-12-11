#include <math.h>
#include <stdio.h>
#include <stdlib.h>

void position_dial(char *stuff, int *zero_count, int *current_pos);
void position_dial_1(char *stuff, int *zero_count, int *current_pos);
int python_style_mod(int a, int b);

int main() {
  // so its pretty easy ,  we just need to count the number of  zero we get in
  // the rotation ot the dial dial is  a circle it is  from  0-99  (and left1
  // rotation from 0  will make it to the 99 (Cause one rotation is one click))

  char *line = NULL;
  size_t len = 0;
  int zero_count = 0;
  int current_pos = 50;
  int *ptr1 = &zero_count;
  int *ptr = &current_pos;
  int c;

  while (getline(&line, &len, stdin) != -1) {
    position_dial_1(line, &zero_count, &current_pos);
  }
  printf("zero_count: %d", zero_count);
  free(line);
  return 0;
}

int python_style_mod(int a, int b) {
  int quotient;
  quotient = (int)(floor((double)a / b));

  return (a - (b * quotient));
}
void position_dial(char *stuff, int *zero_count, int *current_pos) {

  int prev = *current_pos;
  int steps = atoi(stuff + 1);
  if (stuff[0] == 'L') {
    *current_pos = python_style_mod(*current_pos - steps, 100);
    if (*current_pos == 0)
      (*zero_count)++;
  }

  else {
    *current_pos = (prev + steps) % 100;
    if (*current_pos == 0)
      (*zero_count)++;
  }
}

// PART 2: IT only wants us to calculate the number of zero in the roatation
// crosses it could be  partial_cross , full_crosses (in which we crossed the
// zero) partial cross mostly from any position (except from 0)
void position_dial_1(char *stuff, int *zero_count, int *current_pos) {

  int prev = *current_pos;
  int steps = atoi(stuff + 1);

  int full_crosses = steps / 100;
  int remainder = steps % 100;
  int partial_cross = 0;

  if (stuff[0] == 'L') {

    if (prev == 0) {
      partial_cross = 0;
    } else {
      partial_cross = remainder >= prev;
    }

    *current_pos = python_style_mod(prev - steps, 100);
  }

  else {

    if (prev + remainder >= 100)
      partial_cross = 1;

    *current_pos = (prev + steps) % 100;
  }

  *zero_count += full_crosses + partial_cross;
}
