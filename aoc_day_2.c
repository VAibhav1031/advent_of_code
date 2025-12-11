#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

bool isRepetetive(char *number);
unsigned long long sumInvalidIds(char *start_id, char *end_id);

unsigned long long power_of_10(int exp) {
  unsigned long long res = 1;
  for (int i = 0; i < exp; i++)
    res *= 10;

  return res;
}

int main() {

  // we have to make the best parsing to do  , causeit is a one line  input ,
  // which has some stuff to know start_id and end_id are separated by the  '-'
  // which is there
  int c;
  char current[100] = "";
  char start_id[100] = "";
  char end_id[100] = "";

  unsigned long long total_invalid_id = 0;
  char *current_char;

  char *p_start_id = start_id;
  char *p_end_id = end_id;

  while ((c = getchar()) != EOF && c != '\n') {
    if (c == '-') {
      strcpy(p_start_id, current);
      current[0] = '\0';
      continue;
    }
    if (c == ',') {
      strcpy(p_end_id, current);
      total_invalid_id += sumInvalidIds(p_start_id, p_end_id);

      current[0] = '\0';
      start_id[0] = '\0';
      end_id[0] = '\0';
      continue;
    }

    if (strlen(current) < 99) {
      // Append the character. Using a temporary string for strcat is necessary
      // for characters, but can be done more simply with string indexing:
      int len = strlen(current);
      current[len] = (char)c;
      current[len + 1] = '\0';
    }
  }
  if (strlen(start_id) > 0 && strlen(current) > 0) {
    strcpy(end_id, current);
    total_invalid_id += sumInvalidIds(start_id, end_id);
  }
  printf("\n%lld\n", total_invalid_id);

  //
  unsigned long long total_invalid_id_1 = sumInvalidIds("24", "47");
  printf("Normal checking : %lld", total_invalid_id_1);
  return EXIT_SUCCESS;
}
void create_repetitive(char *dest, const char *half, int half_len) {
  strncpy(dest, half, half_len);
  dest[half_len] = '\0';
  strncat(dest, half, half_len);
}
bool isRepetetive(char *number) {
  int length = strlen(number);

  if (length % 2 == 0) {
    int mid = length / 2;
    // we could use normal integer based variable to do or the pointer

    int j = mid;
    for (int i = 0; i <= mid - 1 && j < length; i++, j++) {
      if (number[i] != number[j]) {
        return false;
      }
    }
    return true;
  }
  return false;
}

unsigned long long sumInvalidIds(char *start_id, char *end_id) {

  // we have to first know what size we have to find the repetitive
  unsigned long long total_sum = 0;
  unsigned long long start_id_val = strtoull(start_id, NULL, 10);
  unsigned long long end_id_val = strtoull(end_id, NULL, 10);

  int _upto_n = strlen(end_id);
  int _base_n = strlen(start_id);

  int base_size = _base_n % 2 == 0 ? _base_n : _base_n + 1;
  int end_size = _upto_n % 2 == 0 ? _upto_n : _upto_n - 1;

  for (int i = base_size; i <= end_size; i += 2) {
    int half_len = i / 2;
    unsigned long long H_start, H_end;
    unsigned long long current_count = 0;

    if (i > _base_n) {
      H_start = power_of_10(half_len - 1);
    } else {

      char H_A_str[half_len + 1];
      char R_A_str[i + 1];

      strncpy(H_A_str, start_id, half_len);
      H_A_str[half_len] = '\0';
      unsigned long long H_A = strtoull(H_A_str, NULL, 10);

      // create repetitive
      sprintf(R_A_str, "%llu%llu", H_A, H_A);
      unsigned long long R_A = strtoull(R_A_str, NULL, 10);

      if (R_A >= start_id_val) {
        H_start = H_A;
      }

      else {
        H_start = H_A + 1;
      }
    }

    if (i < _upto_n) {
      H_end = power_of_10(half_len) - 1;
    } else {
      char H_B_str[half_len + 1];
      char R_B_str[i + 1];

      strncpy(H_B_str, end_id, half_len);
      H_B_str[half_len] = '\0';
      unsigned long long H_B = strtoull(H_B_str, NULL, 10);

      sprintf(R_B_str, "%llu%llu", H_B, H_B);
      unsigned long long R_B = strtoull(R_B_str, NULL, 10);

      if (R_B <= end_id_val) {
        H_end = H_B;
      }

      else {
        H_end = H_B - 1;
      }
    }

    if (H_end >= H_start) {
      current_count = H_end - H_start + 1;

      unsigned long long sum_of_halves = (H_start + H_end) * current_count / 2;

      // The repetitive factor  likeeee 101 for length 4, 1001 for length
      unsigned long long factor = power_of_10(half_len) + 1;

      total_sum += sum_of_halves * factor;
    }
  }

  return total_sum;
}

unsigned long long sumInvalidIds_2(char *start_id, char *end_id) {
  // now  the thing in this  we dont have the  thing like
  unsigned long long total_sum = 0;
  unsigned long long start_id_val = strtoull(
      start_id, NULL,
      10); // to unsigned long long int (64 bit for unsigned only 0 to 2^64)
  unsigned long long end_id_val = strtoull(end_id, NULL, 10);

  int _upto_n = strlen(end_id);
  int _base_n = strlen(start_id);

  for (int L_id = _base_n; L_id <= _upto_n; L_id++) {

    for (int L_p = 1; L_p <= L_id; L_p++) {
      if (L_id % L_p == 0) {

        bool is_primitive = true;
        for (int d = 1; d < L_p; d++) {
          if (L_p % d == 0) {
            if (L_id % d == 0) {
              is_primitive = false;
              break;
            }
          }
        }

        if (L_id > _base_n) {
          H_start = power_of_10(L_p - 1);
        } else {

          char H_A_str[L_id + 1];
          char R_A_str[i + 1];

          strncpy(H_A_str, start_id, L_p);
          H_A_str[L_p] = '\0';
          unsigned long long H_A = strtoull(H_A_str, NULL, 10);

          // create repetitive
          sprintf(R_A_str, "%llu%llu", H_A, H_A);
          unsigned long long R_A = strtoull(R_A_str, NULL, 10);

          if (R_A >= start_id_val) {
            H_start = H_A;
          }

          else {
            H_start = H_A + 1;
          }
        }

        if (i < _upto_n) {
          H_end = power_of_10(L_p) - 1;
        } else {
          char H_B_str[L_p + 1];
          char R_B_str[i + 1];

          strncpy(H_B_str, end_id, L_p);
          H_B_str[half_len] = '\0';
          unsigned long long H_B = strtoull(H_B_str, NULL, 10);

          sprintf(R_B_str, "%llu%llu", H_B, H_B);
          unsigned long long R_B = strtoull(R_B_str, NULL, 10);

          if (R_B <= end_id_val) {
            H_end = H_B;
          }

          else {
            H_end = H_B - 1;
          }
        }

        //
        if (is_primitive) {
          unsigned long long H_start, H_end;

          if (H_end >= H_start) {
            unsigned long long current_count = H_end - H_start + 1;

            // Sum of half-numbers (now P-numbers)
            unsigned long long sum_of_patterns =
                (H_start + H_end) * current_count / 2;

            // New Repetitive Factor: (10^L_ID - 1) / (10^L_p - 1)
            unsigned long long factor_num = power_of_10(L_id) - 1;
            unsigned long long factor_den = power_of_10(L_p) - 1;
            unsigned long long factor = factor_num / factor_den;

            total_sum += sum_of_patterns * factor;
          }
        }
      }
    }
  }
}
