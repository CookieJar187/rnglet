#include <stdio.h>
#include <stdint.h>

#include <rnglet.h>

int main() {

    // Set custom seed
    random_seed(512);

    for (int i = 0; i < 30; i++) {

        // Get a pseudo-random int
        int result = random_int(1, 10);

        printf("%i ", result);
    }

    printf("\n\n");

    for (int i = 0; i < 10; i++) {

        // Get a pseudo-random bool
        bool result = random_bool();

        printf("%s ", result ? "true" : "false");
    }
    
    return 0;
}