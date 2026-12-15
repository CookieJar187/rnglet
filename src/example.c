#include <stdio.h>
#include <stdint.h>

#include <rnglet.h>

int main() {

    // Set custom seed
    random_seed(512);

    // RANDOM INT
    for (int i = 0; i < 10; i++) {

        int result = random_int(1, 10);

        printf("%i ", result);
    }

    printf("\n\n");

    // RANDOM BOOL
    for (int i = 0; i < 6; i++) {

        bool result = random_bool();

        printf("%s ", result ? "true" : "false");
    }

    printf("\n\n");

    // RANDOM DATE
    for (int i = 0; i < 4; i++) {

        rnglet_date min_date;
        min_date.year = 2020;
        min_date.month = 1;
        min_date.day = 1;

        rnglet_date max_date;
        max_date.year = 2026;
        max_date.month = 12;
        max_date.day = 31;

        rnglet_date result = random_date(min_date, max_date);

        printf("%02hi/%02hi/%i\n", result.day, result.month, result.year);
    }
    
    return 0;
}