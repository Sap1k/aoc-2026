#include <stdio.h>
#include <stdlib.h>

const int MAP_LEN = 1000;
const int LINE_LEN = 10;

typedef struct {
    int id;
    int count;
} Gizmo;

int main(void) {
    FILE *input_ptr = fopen("day1/task1-input.txt", "r");
    int *gizmoMap = (int*)calloc(MAP_LEN, sizeof(int));
    char *line = (char*)calloc(LINE_LEN, sizeof(char));

    if (input_ptr == NULL) {
        perror("no file :(\n");
        free(gizmoMap);
        free(line);
        return 1;
    }

    while(fgets(line, LINE_LEN, input_ptr) != NULL) {
        int id = atoi(line);
        if (id == 0) {
            continue;
        }
        gizmoMap[id] = gizmoMap[id] + 1;
    }

    int frequent[3][2] = {0};
    // most frequent
    for (int i = 0; i < MAP_LEN; i++) {
        if (gizmoMap[i] > frequent[0][1]) {
            frequent[0][0] = i;
            frequent[0][1] = gizmoMap[i];
        }
    }

    // second most frequent
    for (int i = 0; i < MAP_LEN; i++) {
        if (gizmoMap[i] > frequent[1][1] && gizmoMap[i] <= frequent[0][1] && i != frequent[0][0]) {
            frequent[1][0] = i;
            frequent[1][1] = gizmoMap[i];
        }
    }

    // third most frequent
    for (int i = 0; i < MAP_LEN; i++) {
        if (gizmoMap[i] > frequent[2][1] && gizmoMap[i] <= frequent[1][1] && i != frequent[1][0] && i != frequent[0][0]) {
            frequent[2][0] = i;
            frequent[2][1] = gizmoMap[i];
        }
    }

    int infrequent[3][2] = {0};
    infrequent[0][1] = 1000;
    infrequent[1][1] = 1000;
    infrequent[2][1] = 1000;

    printf("cislo: %d\n", infrequent[0][1]);
    for (int i = 1; i < MAP_LEN; i++) {
        if (gizmoMap[i] < infrequent[0][1] && gizmoMap[i] != 0) {
            infrequent[0][0] = i;
            infrequent[0][1] = gizmoMap[i];
        }
    }

    // second most infrequent
    for (int i = 1; i < MAP_LEN; i++) {
        if (gizmoMap[i] < infrequent[1][1] && gizmoMap[i] >= infrequent[0][1] && i != infrequent[0][0] && gizmoMap[i] != 0) {
            infrequent[1][0] = i;
            infrequent[1][1] = gizmoMap[i];
        }
    }

    // third most infrequent
    for (int i = 1; i < MAP_LEN; i++) {
        if (gizmoMap[i] < infrequent[2][1] && gizmoMap[i] >= infrequent[1][1] && i != infrequent[1][0] && i != infrequent[0][0] && gizmoMap[i] != 0) {
            infrequent[2][0] = i;
            infrequent[2][1] = gizmoMap[i];
        }
    }


    fclose(input_ptr);
    free(gizmoMap);
    free(line);

    printf("1: '%d', 2: '%d', 3: '%d', code = %d\n", frequent[0][0], frequent[1][0], frequent[2][0], frequent[0][0] * frequent[1][0] * frequent[2][0]);
    printf("1: '%d', 2: '%d', 3: '%d', code = %d", infrequent[0][0], infrequent[1][0], infrequent[2][0], infrequent[0][0] * infrequent[1][0] * infrequent[2][0]);

    return 0;
}
