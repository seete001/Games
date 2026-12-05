
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <signal.h>

static int running = 1;

void handle()
{
    running = 0;
}

// Draw the world
void draw(void *u, int h, int w)
{
    printf("\033[H");
    char (*world)[w] = u;
    
    for(int y = 0; y < h; y++)
    {
        for(int x = 0; x < w; x++)
        {
            printf(world[y][x] ? "+" : " ");
        }
        printf("\n");
    }
}

// Evolution function
void evolution(void *u, int h, int w)
{
    char (*world)[w] = u;

    char new[h][w];

    for(int i = 0; i < h; i++)
    {
        for(int j = 0; j < w; j++)
        {
            int lives = 0;

            for(int x = i - 1; x <= i + 1; x++)
            {
                for(int y = j - 1; y <= j + 1; y++)
                {
                    if(world[(x + h) % h][(y + w) % w])
                        lives++;
                }
            }

            // Don't count the cell itself
            if(world[i][j])
                lives--;

            new[i][j] = (lives == 3 ||
                        (lives == 2 && world[i][j]));
        }
    }

    // Copy the new generation into the original world
    for(int i = 0; i < h; i++)
    {
        for(int j = 0; j < w; j++)
        {
            world[i][j] = new[i][j];
        }
    }
}

int main()
{
    signal(SIGTERM, handle);
    signal(SIGINT, handle);

    printf("Welcome to the Game of Life!\n");
    printf("Would you like to start (y,n)? ");

    char ans[8];

    fgets(ans, sizeof(ans), stdin);

    if(ans[0] == 'n')
    {
        printf("Okay, bye :)\n");
        return 0;
    }

    int w = 200;
    int h = 50;

    char world[h][w];

    srand(time(NULL));

    // Initialize the entire world
    for(int i = 0; i < h; i++)
    {
        for(int j = 0; j < w; j++)
        {
            world[i][j] = rand() < RAND_MAX / 10 ? 1 : 0;
        }
    }

    // Start simulation
    printf("\033[2J");

    while(running)
    {
        draw(world, h, w);
        evolution(world, h, w);
        usleep(100000);
    }
    printf("\033[2J\033[H");
    printf("Hope u had fun!\n");
    return 0;
}
