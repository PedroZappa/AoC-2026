
#include <stdio.h>

int main(int argc, char **argv) {
  // Open file
  FILE *fp = fopen("list.txt", "r");
  if (fp == NULL) {
    perror("list.txt");
    return 1;
  }

  // Count values (one per line)
  int len = 0;
  int ch;
  int last_ch = '\n';

  while ((ch = fgetc(fp)) != EOF) {
    if (ch == '\n')
      len++;
    last_ch = ch;
  }

  if (last_ch != '\n')
    len++;

  printf("len: %d\n", len);

  rewind(fp);

  // Create arrays
  int num[len];
  int reps[len];

  int unique = 0;
  int value;

  // Read values and count occurrences
  while (fscanf(fp, "%d", &value) == 1) {
    int found = 0;

    for (int i = 0; i < unique; i++) {
      if (num[i] == value) {
        reps[i]++;
        found = 1;
        break;
      }
    }

    if (!found) {
      num[unique] = value;
      reps[unique] = 1;
      unique++;
    }
  }

  // Sort by occurrence count (descending)
  for (int i = 0; i < unique - 1; i++) {
    int max_idx = i;

    for (int j = i + 1; j < unique; j++) {
      if (reps[j] > reps[max_idx]) {
        max_idx = j;
      }
    }

    // Swap repetitions
    int temp = reps[i];
    reps[i] = reps[max_idx];
    reps[max_idx] = temp;

    // Swap corresponding numbers
    temp = num[i];
    num[i] = num[max_idx];
    num[max_idx] = temp;
  }

  // Print top 3
  int top = (unique < 3 ? unique : 3);
  int res = 1;

  printf("Top %d recurrent numbers:\n", top);
  for (int i = 0; i < top; i++) {
    printf("%d: %d\n", num[i], reps[i]);
	res *= num[i];
  }
  printf("Result: %d\n", res);

  fclose(fp);

  return 0;
}
