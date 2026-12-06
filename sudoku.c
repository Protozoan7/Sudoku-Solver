#include <stdio.h>
#include <stdbool.h>

int loadpuzzle(int (*gridp)[9][9])
{
    int i, j;

    FILE *fp = fopen("grids.txt", "r");
    if (fp == NULL)
    {
        printf("Could not open file\n");
        return 0;
    }

    for (i = 0; i < 9; i++)
    {
        for (j = 0; j < 9; j++)
        {
            fscanf(fp, "%1d", &(*gridp)[i][j]);
        }
    }

    fclose(fp);
    return 1;
}

void displaygrid(int (*gridp)[9][9])
{
    int i, j;

    for (i = 0; i < 9; i++)
    {
        if (i == 3 || i == 6)
        {
            printf("------+-------+------\n");
        }

        for (j = 0; j < 9; j++)
        {
            if (j == 3 || j == 6)
            {
                printf("| ");
            }
            printf("%d ", (*gridp)[i][j]);
        }

        printf("\n");
    }
}

int isvalid(int (*gridp)[9][9], int row, int col, int n)
{
    int i, j;

    for (i = 0; i < 9; i++)
    {
        if ((*gridp)[i][col] == n)
            return 0;
        if ((*gridp)[row][i] == n)
            return 0;
    }

    int startrow = row - row % 3;
    int startcol = col - col % 3;

    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 3; j++)
        {
            if ((*gridp)[startrow + i][startcol + j] == n)
            {
                return 0;
            }
        }
    }

    return 1;
}

int solve(int (*gridp)[9][9])
{
    int row, col, n;

    for (row = 0; row < 9; row++)
    {
        for (col = 0; col < 9; col++)
        {
            if ((*gridp)[row][col] == 0)
            {
                for (n = 1; n <= 9; n++)
                {
                    if (isvalid(gridp, row, col, n))
                    {
                        (*gridp)[row][col] = n;

                        if (solve(gridp))
                        {
                            return 1;
                        }

                        (*gridp)[row][col] = 0;
                    }
                }
                return 0;
            }
        }
    }
    return 1;
}

int savepuzzle(int (*gridp)[9][9])
{
    int i, j;

    FILE *fp = fopen("grids.txt", "w");
    if (fp == NULL)
    {
        printf("Could not open file for saving\n");
        return 0;
    }

    for (i = 0; i < 9; i++)
    {
        for (j = 0; j < 9; j++)
        {
            fprintf(fp, "%d ", (*gridp)[i][j]);
        }
        fprintf(fp, "\n");
    }

    fclose(fp);
    return 1;
}

int iscomplete(int (*gridp)[9][9])
{
    int i, j;

    for (i = 0; i < 9; i++)
    {
        for (j = 0; j < 9; j++)
        {
            if ((*gridp)[i][j] == 0)
            {
                return 0;
            }
        }
    }
    return 1;
}

void playmanually(int (*gridp)[9][9])
{
    int fixed[9][9];
    int i, j;
    int row, col, n, old;
    char choice;

    for (i = 0; i < 9; i++)
    {
        for (j = 0; j < 9; j++)
        {
            fixed[i][j] = (*gridp)[i][j];
        }
    }

    printf("\n--- PLAY MODE ---\n");
    printf("Enter your move as: row column number   (e.g. 1 3 4)\n");
    printf("Rows and columns go from 1 to 9.\n");
    printf("Use number 0 to clear a cell.\n");
    printf("Enter 0 0 0 to exit.\n");

    while (1)
    {
        printf("\n");
        displaygrid(gridp);
        printf("Your move: ");

        if (scanf("%d %d %d", &row, &col, &n) != 3)
        {
            scanf("%*s");
            printf("Please enter three numbers.\n");
            continue;
        }

        if (row == 0 && col == 0 && n == 0)
        {
            break;
        }

        if (row < 1 || row > 9 || col < 1 || col > 9)
        {
            printf("Row and column must be between 1 and 9.\n");
            continue;
        }
        if (n < 0 || n > 9)
        {
            printf("Number must be between 0 and 9.\n");
            continue;
        }

        row--;
        col--;

        if (fixed[row][col] != 0)
        {
            printf("That cell is part of the puzzle and can't be changed.\n");
            continue;
        }

        if (n == 0)
        {
            (*gridp)[row][col] = 0;
            printf("Cell cleared.\n");
            continue;
        }

        old = (*gridp)[row][col];
        (*gridp)[row][col] = 0;

        if (isvalid(gridp, row, col, n))
        {
            (*gridp)[row][col] = n;
        }
        else
        {
            (*gridp)[row][col] = old;
            printf("Invalid move: %d is already in that row, column or box.\n", n);
        }

        if (iscomplete(gridp))
        {
            printf("\n");
            displaygrid(gridp);
            printf("Congratulations! You solved the puzzle!\n");
            break;
        }
    }

    printf("Do you want to save and overwrite grids.txt? (y/n): ");
    scanf(" %c", &choice);

    if (choice == 'y' || choice == 'Y')
    {
        if (savepuzzle(gridp))
        {
            printf("Grid saved to grids.txt\n");
        }
    }
    else
    {
        printf("Not saved.\n");
    }
}

int main()
{
    int grid[9][9];
    int (*gridp)[9][9] = &grid;

    bool flag = true;
    bool loaded = false;
    int option;

    while (flag)
    {
        printf("---------------------------------------------\n");
        printf("                  SUDOKU                     \n");
        printf("---------------------------------------------\n");
        printf("Enter option number to play\n");
        printf("1.Load puzzle\n");
        printf("2.Display puzzle\n");
        printf("3.Play\n");
        printf("4.Solve puzzle\n");
        printf("5.Exit\n");
        printf("---------------------------------------------\n");
        printf("Enter option number:");

        if (scanf("%d", &option) != 1)
        {
            scanf("%*s");
            printf("Please enter a number.\n");
            continue;
        }
        printf("---------------------------------------------\n");

        if (option >= 2 && option <= 4 && !loaded)
        {
            printf("Please load a puzzle first (option 1).\n");
            continue;
        }

        switch (option)
        {
            case 1:
                {
                    if (loadpuzzle(gridp))
                    {
                        loaded = true;
                        displaygrid(gridp);
                    }
                    break;
                }
            case 2:
                {
                    displaygrid(gridp);
                    break;
                }
            case 3:
                {
                    playmanually(gridp);
                    break;
                }
            case 4:
                {
                    if (solve(gridp))
                    {
                        printf("Solved:\n");
                        displaygrid(gridp);
                    }
                    else
                    {
                        printf("This puzzle has no solution.\n");
                    }
                    break;
                }
            case 5:
                {
                    printf("Goodbye!\n");
                    flag = false;
                    break;
                }
            default:
                {
                    printf("Invalid option. Choose 1 to 5.\n");
                }
        }
    }

    return 0;
}   