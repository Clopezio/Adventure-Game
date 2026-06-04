#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#ifdef _WIN32
    #include <windows.h>
    #include <conio.h>
#else
    #include <unistd.h>
    #include <termios.h>  
#endif

// ADVENTURE GAME by Umut Hastan

enum Piattaforme {
    WINDOWS,
    LINUX,
    MACOS
};

// GAME STATE
typedef struct {
    bool vittoria;
    char labirinto[10][10];
    int posizione;
} Game;

// PROTOTYPES
int menu(void);
void startGame(void);
int readKey(void);

// PLATFORM
enum Piattaforme piattaforma;

void clearScreen(void)
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// GAME PLACEHOLDER 
void startGame(void)
{
    clearScreen();
    FILE *gameFile = fopen("game.c", "r");
    if (gameFile) {
        int ch;
        while ((ch = fgetc(gameFile)) != EOF)
            putchar(ch);
        fclose(gameFile);
    } else {
        printf("Error: Cannot load game.c\n");
    }
    
    while (readKey() != 'E'); 
}

// INPUT 
int readKey(void)
{
#ifdef _WIN32
    int c = _getch();

    if (c == 224) {
        c = _getch();
        if (c == 72) return 'U'; // up
        if (c == 80) return 'D'; // down
    }

    if (c == 13) return 'E'; // enter

    return c;
#else
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    int c = getchar();

    // arrow keys 
    if (c == 27) {
        if (getchar() == '[') {
            c = getchar();
            if (c == 'A') c = 'U'; // up
            if (c == 'B') c = 'D'; // down
        }
    } 
    else if (c == '\n' || c == '\r') {
        c = 'E'; // enter
    }

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);

    return c;
#endif
}

// MENU
int menu(void)
{
#ifdef _WIN32
    piattaforma = WINDOWS;
#elif defined(__linux__)
    piattaforma = LINUX;
#elif defined(__APPLE__)
    piattaforma = MACOS;
#else
    fprintf(stderr, "Unsupported platform.\n");
    return 1;
#endif

    int selected = 0;

    while (1)
    {
        clearScreen();

        FILE *file = fopen("banner.txt", "r");
        if (file)
        {
            int ch;
            while ((ch = fgetc(file)) != EOF)
                putchar(ch);
            fclose(file);
        }

        printf("\n\n");

        printf("   %s NEW GAME\n", selected == 0 ? ">" : " ");
        printf("   %s QUIT\n", selected == 1 ? ">" : " ");

        int key = readKey();

        if (key == 'U') selected--;
        if (key == 'D') selected++;
        if (key == 'E')
        {
            if (selected == 0)
            {
                startGame();
            }
            else if (selected == 1)
            {
                clearScreen();
                printf("Goodbye, player!\n");
                return 0;
            }
        }

        if (selected < 0) selected = 1;
        if (selected > 1) selected = 0;
    }

    return 0;
}

int main(void)
{
    return menu();
}