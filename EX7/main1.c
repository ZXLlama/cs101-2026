#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

enum {
    MAX_GROUPS = 5,
    NUMBER_LIMIT = 69,
    NUMBER_COUNT = 7,
    SORTED_COUNT = NUMBER_COUNT - 1
};

static void draw_numbers(int numbers[NUMBER_COUNT])
{
    bool drawn[NUMBER_LIMIT + 1] = { false };

    for (int i = 0; i < NUMBER_COUNT; ++i) {
        int number;
        do {
            number = rand() % NUMBER_LIMIT + 1;
        } while (drawn[number]);

        numbers[i] = number;
        drawn[number] = true;
    }

    /* The sample sorts the first six numbers and leaves the last one in place. */
    for (int i = 1; i < SORTED_COUNT; ++i) {
        int number = numbers[i];
        int position = i;

        while (position > 0 && numbers[position - 1] > number) {
            numbers[position] = numbers[position - 1];
            --position;
        }
        numbers[position] = number;
    }
}

int main(void)
{
    char input[64];
    char *end;

    puts("歡迎光臨長庚樂透彩購買機台");
    printf("請問您要買幾組樂透彩：");
    fflush(stdout);

    if (fgets(input, sizeof input, stdin) == NULL) {
        return EXIT_FAILURE;
    }

    long group_count = strtol(input, &end, 10);
    if (group_count < 1 || group_count > MAX_GROUPS ||
        end[strspn(end, " \t\r\n\v\f")] != '\0') {
        fputs("請輸入 1 到 5 之間的整數。\n", stderr);
        return EXIT_FAILURE;
    }

    time_t now = time(NULL);
    const char *date = ctime(&now);
    if (date == NULL) {
        fputs("無法取得目前日期與時間。\n", stderr);
        return EXIT_FAILURE;
    }
    srand((unsigned int)now);

    FILE *ticket = fopen("lotto.txt", "w");
    if (ticket == NULL) {
        perror("lotto.txt");
        return EXIT_FAILURE;
    }

    fputs("======== lotto649 =========\n", ticket);
    fprintf(ticket, "= %.24s =\n", date);

    for (int group = 1; group <= MAX_GROUPS; ++group) {
        fprintf(ticket, "[%d]:", group);

        if (group <= group_count) {
            int numbers[NUMBER_COUNT];
            draw_numbers(numbers);

            for (int i = 0; i < NUMBER_COUNT; ++i) {
                fprintf(ticket, " %02d", numbers[i]);
            }
        } else {
            fputs(" -- -- -- -- -- -- --", ticket);
        }
        fputc('\n', ticket);
    }

    fputs("======== csie@CGU =========\n", ticket);

    int write_failed = ferror(ticket);
    if (fclose(ticket) == EOF || write_failed) {
        fputs("無法完整寫入 lotto.txt。\n", stderr);
        return EXIT_FAILURE;
    }

    printf("已為您購買的 %ld 組樂透組合輸出至 lotto.txt\n", group_count);
    return EXIT_SUCCESS;
}
