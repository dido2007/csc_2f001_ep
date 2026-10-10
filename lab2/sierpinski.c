
#include <stdio.h>
#include <stdlib.h>



int sort_get_index(float tab[],int top,float val) {
    
    if (top < 0) {
        return -1;
    };

    for (int i = 0; i < top ; i ++) {
        if (tab[i] > val) {
            return i;
        };
    }; 

    return top;
}

// attenetion ici la finction doit etre void, psq elle return rien 
void sort_insert_at(float tab[],int i , int top, float val) {

    for (; i < top ; top-- ){
        tab[top] = tab[top-1];
    };
    tab[i] = val;
}

void sort_insert(float tab[],int top,float val) {

    int insertion_index = sort_get_index(tab,top,val);

    sort_insert_at(tab,insertion_index,top,val);

}

int nb_columns() {
    return 32;
}

int nb_lines(){
    return 16; 
}

void grid_init(char grid[], char pixel) {

    for (int i = 0; i < (nb_columns() * nb_lines()); i++) {
        grid[i] = pixel;
    };  
    
};

void grid_display(char grid[]) {    
    
    for (int i = 0; i < (nb_columns() * nb_lines()); i ++) {
        if (i > 0 && (i%nb_columns()==0)) {
            printf("\n");
        };
        printf("%c",grid[i]);
    }
    printf("\n");
}

// the (0,0) is in the bottom left
void plot_point(char grid[], int x, int y, char pixel) {

    if (x < 0 || y < 0 || x >= nb_columns() || y >= nb_lines()) {
        printf("Error: invalid coordinates (%d, %d)\n", x, y);
        exit(EXIT_FAILURE);
    }

    int pos = (nb_lines() - y - 1) * nb_columns() + x;

    grid[pos] = pixel;
}

void plot_vline(char grid[], int x , float fy0, float fy1, char pixel) {

    int y0 = (int)(fy0+0.5);
    int y1 = (int)(fy1+0.5); 

    if (fy0 == (y0 - 0.5)) {
        y0-- ;
    }

    if (x < 0 || y1 < 0 || y0 < 0  || x >= nb_columns() || y1 >= nb_lines() || y0 >= nb_lines()) {
        printf("Error: invalid coordinates (%d, %d,%d)\n", x, y0,y1);
        exit(EXIT_FAILURE);
    }

    int init_pos = (nb_lines() - y1 - 1) * nb_columns() + x;

    int final_pos = (nb_lines() - y0 - 1) * nb_columns() + x;

    while (init_pos <= final_pos) {
        grid[init_pos] = pixel; 
        init_pos += nb_columns();
    }
}

struct point{ 
    float y;
    float x;
};

//


void plot_poly_sweep(char grid[], struct point points[], int n, int x, char pixel) {

    printf("Column: %d\n",x);

    float vlines[n*4];
    int top = 0;

    for (int i = 0; i < n; i ++) {

        int j = (i+1)%n;

        printf("Edge: (%d, %d)\n",i,j);

        struct point p1 = points[i];
        struct point p2 = points[j];

        float xmin = p1.x;
        float xmax = p2.x;

        if (xmin > xmax) {
            xmin = p2.x;
            xmax = p1.x;
        };

        if (p1.x != p2.x && x >= xmin && x < xmax) {

            float y = p1.y + (x-p1.x)*(p2.y-p1.y)/(p2.x-p1.x);

            printf("Intersection: %f\n",y);

            sort_insert(vlines,top,y);
            top++;
        };
    };

    for (int i = 0; i < top; i ++) {
        printf("%f ",vlines[i]);
    };

    printf("\n");

    for (int i = 0; i+1 < top; i += 2) {
        plot_vline(grid,x,vlines[i],vlines[i+1],pixel);
    };
}

void plot_poly(char grid[], struct point points[], int n, char pixel) {

    for (int x = 0; x < nb_columns(); x ++) {
        plot_poly_sweep(grid,points,n,x,pixel);
    };
}


int main(int argc, char* argv[]) {
    
    char grid[nb_columns() * nb_lines()];

    grid_init(grid,' ');

    struct point points[] = {
        {13,2},
        {13,10},
        {7,30},
        {1,10},
        {1,2},
        {7,18}
    };

    plot_poly(grid,points,6,'*');

    grid_display(grid);

    printf("\n \n");

    return 0;
};
