#ifndef DATABASE_H
#define DATABASE_H

#define MIN_COMPUTERS 5
#define MAX_COMPUTERS 10
#define TEST_COMPUTERS_COUNT 6
#define NAME_LEN 64
#define RAM_LIMIT_GB 10

#define MODE_MANUAL 1
#define MODE_TEST 2
#define MODE_FILE 3

#define DATA_FILENAME "computers.txt"

typedef struct {
    char name[NAME_LEN];
    double frequency;
    int ram;
    int has_dvd;
    double price;
} Computer;

void clear_input_buffer(void);
void input_computer(Computer* c, int index);
int fill_test_computers(Computer* arr);
void print_computer(const Computer* c);
void print_all_computers(const Computer* arr, int count);
void print_ram_gt_limit(const Computer* arr, int count, int limit_gb);
int save_computers_to_file(const char* filename, const Computer* arr, int count);
int load_computers_from_file(const char* filename, Computer* arr, int max_count);

#endif