#include <stdio.h>
#include <stdlib.h>
int countNeighbors(int **grid, int n, int r, int c)
{
 int count = 0, i, j;
 for (i = -1; i <= 1; i++)
 {
 for (j = -1; j <= 1; j++)
 {
 if (i == 0 && j == 0) continue;
 int nr = r + i, nc = c + j;
 if (nr >= 0 && nr < n && nc >= 0 && nc < n)
 count += grid[nr][nc];
 }
 }
 return count;
}
void printGrid(int **grid, int n)
{
 int i, j;
 for (i = 0; i < n; i++)
 {
 for (j = 0; j < n; j++)
 printf("%c ", grid[i][j] ? '#' : '.');
 printf("\n");
 }
 printf("\n");
}
int **createGrid(int n)
{
 int **g = malloc(n * sizeof(int *));
 int i;
 if (g == NULL) return NULL;
 for (i = 0; i < n; i++)
 {
 g[i] = calloc(n, sizeof(int));
 if (g[i] == NULL)
 {
 while (--i >= 0) free(g[i]);
 free(g);
 return NULL;
 }
 }
 return g;
}
void freeGrid(int **g, int n)
{
 int i;
 for (i = 0; i < n; i++) free(g[i]);
 free(g);
}
int main(int argc, char *argv[])
{
 int n, gens, i, j, g;
 int **curr_grid, **next_grid, **temp;
 FILE *fp;
 if (argc != 2)
 {
 printf("Error: please provide the input filename.\nUsage: %s input.txt\n", argv[0]);
 return 1;
 }
 fp = fopen(argv[1], "r");
 if (fp == NULL)
 {
 printf("Error: could not open file '%s'.\n", argv[1]);
 return 1;
 }
if (fscanf(fp, "%d %d", &n, &gens) != 2 || n <= 0 || gens < 0)
 {
 printf("Error: invalid grid size or generation count.\n");
 fclose(fp);
 return 1;
 }
 curr_grid = createGrid(n);
 next_grid = createGrid(n);
 if (curr_grid == NULL || next_grid == NULL)
 {
 printf("Memory allocation failed.\n");
 if (curr_grid) freeGrid(curr_grid, n);
 if (next_grid) freeGrid(next_grid, n);
 fclose(fp);
 return 1;
 }
 for (i = 0; i < n; i++)
 for (j = 0; j < n; j++)
 if (fscanf(fp, "%d", &curr_grid[i][j]) != 1)
 {
 printf("Error: input file has missing grid values.\n");
 freeGrid(curr_grid, n);
 freeGrid(next_grid, n);
 fclose(fp);
 return 1;
 }
 fclose(fp);
 printf("Generation 0:\n");
 printGrid(curr_grid, n);
 for (g = 1; g <= gens; g++)
 {
 for (i = 0; i < n; i++)
 {
 for (j = 0; j < n; j++)
 {
 int nb = countNeighbors(curr_grid, n, i, j);
 if (curr_grid[i][j] == 1)
 next_grid[i][j] = (nb == 2 || nb == 3) ? 1 : 0;
 else
 next_grid[i][j] = (nb == 3) ? 1 : 0;
 }
 }
 temp = curr_grid; curr_grid = next_grid; next_grid = temp;
 printf("Generation %d:\n", g);
 printGrid(curr_grid, n);
 }
 freeGrid(curr_grid, n);
 freeGrid(next_grid, n);
 return 0;
}
