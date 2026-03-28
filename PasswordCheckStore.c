#include <stdio.h>
#include <string.h>
#include <math.h>

#define MAX_PASS_SIZE 16
#define HASH_SIZE 255

int MAGIC_NUM = 12345;
int MAGIC_NUM_2 = 67890;

/*
 * Returns password hash of size HASH_SIZE
 * Parameters:
 *  char* pass -- original password
 *  char hashed_pass -- variable where hash will be saved
 */
void create_hash(char* pass, char hashed_pass[HASH_SIZE]) {
  char temp_pass[HASH_SIZE];

  // Making multiplier dependent on original password's content.
  // Without this the first values of the hash will be the same for different passwords
  int mult;
  for (size_t i = 0; i < strlen(pass); i++) {
    mult =((int)pass[i] * MAGIC_NUM * i) % MAGIC_NUM_2;
  }

  for (size_t i = 0; i < HASH_SIZE; i++) {
    double rand_num =  (MAGIC_NUM_2 * (i+1)*mult) % MAGIC_NUM & 0x9fffffff;
    double rand_num_2 =  (MAGIC_NUM * (i+1)*mult) % MAGIC_NUM_2 & 0x7fffffff;

    hashed_pass[i] = rand_num;
    temp_pass[i] = pass[(i+1) * MAGIC_NUM % strlen(pass)];

    int curr_val = (hashed_pass[i] | (temp_pass[i])) * rand_num_2;
    hashed_pass[i] = (char)curr_val;
  }
}

/*
 * Saves the password's hash in hex format to the hashes.txt file.
 * Creates file if it doesnt exists.
 * Returns:
 *  0 -- saves successfuly
 *  1 -- error
 */
int save_hash(char* hash) {
  FILE *fptr = fopen("hashes.txt", "a");
  
  if (fptr == NULL) {
    printf("Error opening file\n");
    return 1;
  }

  for (int i = 0; i < HASH_SIZE; i++) {
      fprintf(fptr, "%02x", (unsigned char)hash[i]);
  }
  fprintf(fptr, "\n");

  fclose(fptr);
  return 0;
}

/*
 * Compares entered password's hash to every saved hash in file hashes.txt.
 * Takes char* hash
 * Returns:
 *  0 -- no match found (password is unique)
 *  1 -- match found (password was saved previously)
 *  2 -- file hashes.txt doesn't exist or opening error
 */
int check_hash(char* hash) {
  FILE *fptr = fopen("hashes.txt", "r");
  int isMatch = 0;

  if (fptr == NULL) {
    //printf("Error opening file or file doesnt exist\n");
    return 2;
  }

  unsigned char file_byte;
  int count = 0;
  while (fscanf(fptr, "%02hhx", &file_byte) == 1) {
    //printf("HASH: %02x , CHAR: %02x ", (unsigned char)hash[count], (unsigned char)file_byte);
    //printf("isMatch: %d , shouldCheckLine: %d\n", isMatch, shouldCheckLine);

    if (count == HASH_SIZE - 1) {
      if (isMatch == 1) {
        break;
      }
      count = 0;
    }
    else {
      if ( (unsigned char)hash[count] == (unsigned char)file_byte) {
        isMatch = 1;
        count++;
      }
      else{
        // moving the cursor to the end of line and skipping current loop interation
        int c;
        while ((c = fgetc(fptr)) != '\n' && c != EOF);
        count = 0;
        isMatch = 0;
        continue;
      }
    }
  }

  fclose(fptr);
  return isMatch;
}


int main() {
  char pass[MAX_PASS_SIZE];
  char c;

  printf("Enter password: ");

  // capturing user input and checking it's length to be equal to MAX_PASS_SIZE
  for (int i = 0; i < MAX_PASS_SIZE; i++) {
        char c = getchar();
        if (c == '\n' || c == EOF) {
            pass[i] = '\0';
            break;
        }
        pass[i] = c;
        if (i == MAX_PASS_SIZE - 1) pass[i] = '\0';
  }

  char hashed_password[HASH_SIZE];
  create_hash(pass, hashed_password);

  printf("_____________________________\n");
  printf("Your password's hash: ");
  for (int i = 0; i < HASH_SIZE; i++) {
      printf("%02x", (unsigned char)hashed_password[i]);
  }
  printf("\n____________________________\n");
  printf("\n");

  printf("Checking password...\n");
  if (check_hash(hashed_password) != 1) {
    printf("Password accepted and saved!\n");
    save_hash(hashed_password);
  } else {
    printf("!!!Password already exists!!!\n");
  }

  return 0;
}

