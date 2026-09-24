#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>


int read_sodoku(const char* path, int grid[]){
    
    int fd = open(path,O_RDONLY);

    if (fd == -1) {
        perror("open");
        return -1;
    }

    read(fd, grid, 81 * sizeof(int));
    close(fd);
    return 0;
};

void print_sudoku(int grid[]) {
    

    for (int j = 0; j < 9; j++) {
        if (j%3 == 0) {
            printf("------------\n");
        };

        for (int i = 0; i < 9; i++) {
            if (i%3 == 0 ) {
                printf("|");
            };
            printf("%d",grid[9*j + i]);
            
        };
        printf("|");
        printf("\n");
    };
    printf("------------\n");
};

int is_solution(int grid[]) {
    for (int j = 0; j < 9; j++) {
        for (int i = 0; i < 9; i++) {

            if (grid[9*j + i] == 0) {
                return 0;
            }
        }
    }

    return 1;
}

int next_pos(int grid[]) {
    
    for (int j = 0; j < 9; j++) {

        for (int i = 0; i < 9; i++) {
            
            if (grid[9*j + i] == 0) {
                return 9*j +i;
            };
        };
        
    };
    return -1;
};

int is_valid(int grid[], int pos) {
    int row = pos / 9;
    int col = pos % 9;

    int number = grid[pos];

    // verifier la ligne 
    for (int k = 0; k < 9; k++) {
        if ((grid[row*9 + k] == number) && row*9 + k != pos ){
            return 0;
        };
    };
    // verifier la colonne
    for (int k = 0; k < 9; k++) {
        if ((grid[k*9 + col] == number) && k*9 + col != pos ){
            return 0;
        };
    };

    // verifier le carré 
    int start_row = (row / 3) * 3;
    int start_col = (col / 3) * 3;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            int index = (start_row + i) * 9 + (start_col + j);
            printf("%d ", index);
            if (grid[index] == number && index != pos) {
                return 0;
            };
        };
    };

    return 1;
};


int backtrack(int grid[]) {

    if (is_solution(grid)) {
        printf("Found !\n");
        print_sudoku(grid);
        return 1;
    };

    int pos = next_pos(grid);



    for (int choix = 1; choix <= 9; choix++) {
        
        grid[pos] = choix;
        if (!(is_valid(grid,pos))) {
            grid[pos] = 0;
            continue;
        };

        int result = backtrack(grid) ;
        if (result) {
            return 1;  
        };

        grid[pos] = 0;
    };

    return 0;
};



int main(int argc, char* argv[]) {
    if (!(argc == 2)) {
        printf("One argument required\n");
        return 0;
    };
    
    printf("The argument is %s\n",argv[1]);
    
    int grid[81];
    read_sodoku(argv[1], grid);

    print_sudoku(grid);

    printf("SOLUTION\n");


    backtrack(grid);
    return 0;
}; 