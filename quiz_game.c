/*
 * QUIZ COMPETITION GAME
 * Menu-driven console application written in standard C99.
 *
 * Compile : gcc -std=c99 -Wall -Wextra -pedantic quiz_game.c -o quiz_game
 * Run     : ./quiz_game          (Windows: quiz_game.exe)
 *
 * Results are stored in quiz_results.txt in the current working folder.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

/* ---------------------------- Constants ---------------------------- */
#define MIN_PLAYERS      2
#define MAX_PLAYERS      4
#define ROUNDS           3     /* questions asked to each player       */
#define PER_CATEGORY    12     /* 12 >= MAX_PLAYERS * ROUNDS           */
#define NAME_LEN        21     /* 20 characters + '\0'                 */
#define LINE_LEN       128
#define CORRECT_POINTS  10
#define STREAK_BONUS     5
#define TOP_COUNT       10
#define RECENT_GAMES     5
#define RESULT_FILE    "quiz_results.txt"

/* ------------------------------ Types ------------------------------ */
typedef enum {
    CAT_GENERAL, CAT_SCIENCE, CAT_TECHNOLOGY, CAT_SPORTS, CAT_CPROG,
    CAT_COUNT
} Category;

typedef struct {
    const char *text;
    const char *options[4];
    char answer;                 /* 'A', 'B', 'C' or 'D' */
} Question;

typedef struct {
    char name[NAME_LEN];
    int score;
    int streak;                  /* consecutive correct answers */
    int correct;                 /* total correct answers       */
} Player;

typedef struct {                 /* one line of the result file */
    int game;
    char date[11];               /* YYYY-MM-DD */
    int category;
    char name[NAME_LEN];
    int score;
} Record;

static const char *CATEGORY_NAMES[CAT_COUNT] = {
    "General Knowledge", "Science", "Technology", "Sports", "C Programming"
};

/* -------------------------- Question bank -------------------------- */
static const Question BANK[CAT_COUNT][PER_CATEGORY] = {
  { /* General Knowledge */
    {"What is the capital of Australia?",
     {"Sydney", "Canberra", "Melbourne", "Perth"}, 'B'},
    {"Which is the largest ocean on Earth?",
     {"Atlantic", "Indian", "Arctic", "Pacific"}, 'D'},
    {"Who wrote the Indian national anthem?",
     {"Rabindranath Tagore", "Bankim Chandra Chatterjee",
      "Sarojini Naidu", "Subramania Bharati"}, 'A'},
    {"How many continents are there in the common seven-continent model?",
     {"Five", "Six", "Seven", "Eight"}, 'C'},
    {"Which country gifted the Statue of Liberty to the USA?",
     {"Britain", "France", "Spain", "Italy"}, 'B'},
    {"What is the currency of Japan?",
     {"Won", "Yuan", "Ringgit", "Yen"}, 'D'},
    {"Which is the smallest country in the world by area?",
     {"Vatican City", "Monaco", "Nauru", "Maldives"}, 'A'},
    {"In which year did India become independent?",
     {"1942", "1945", "1947", "1950"}, 'C'},
    {"Which is the longest river of peninsular India?",
     {"Krishna", "Godavari", "Kaveri", "Narmada"}, 'B'},
    {"How many colours are traditionally listed in a rainbow?",
     {"Five", "Six", "Eight", "Seven"}, 'D'},
    {"Which is the national bird of India?",
     {"Indian Peacock", "House Sparrow", "Parrot", "Kingfisher"}, 'A'},
    {"The Great Pyramid of Giza is located in which country?",
     {"Mexico", "Iraq", "Egypt", "Sudan"}, 'C'}
  },
  { /* Science */
    {"What is the chemical symbol for gold?",
     {"Ag", "Au", "Gd", "Go"}, 'B'},
    {"Which planet is known as the Red Planet?",
     {"Venus", "Jupiter", "Saturn", "Mars"}, 'D'},
    {"Which gas do plants mainly absorb during photosynthesis?",
     {"Carbon dioxide", "Oxygen", "Nitrogen", "Hydrogen"}, 'A'},
    {"What is the SI unit of force?",
     {"Joule", "Watt", "Newton", "Pascal"}, 'C'},
    {"Which part of the cell is called its powerhouse?",
     {"Nucleus", "Mitochondrion", "Ribosome", "Golgi body"}, 'B'},
    {"At standard pressure, water boils at what temperature?",
     {"90 C", "110 C", "120 C", "100 C"}, 'D'},
    {"Which is the hardest naturally occurring substance listed here?",
     {"Diamond", "Iron", "Quartz", "Granite"}, 'A'},
    {"Which blood cells mainly help the body fight infection?",
     {"Red blood cells", "Platelets", "White blood cells", "Plasma cells only"}, 'C'},
    {"What is the pH of pure water at 25 C?",
     {"0", "7", "10", "14"}, 'B'},
    {"Who proposed the three laws of motion?",
     {"Albert Einstein", "Galileo Galilei", "Michael Faraday", "Isaac Newton"}, 'D'},
    {"Which is the most abundant gas in Earth's atmosphere?",
     {"Nitrogen", "Oxygen", "Argon", "Carbon dioxide"}, 'A'},
    {"How many bones are there in a typical adult human body?",
     {"186", "196", "206", "216"}, 'C'}
  },
  { /* Technology */
    {"What does CPU stand for?",
     {"Central Program Unit", "Central Processing Unit",
      "Computer Personal Unit", "Control Processing Utility"}, 'B'},
    {"Which of these is volatile memory?",
     {"ROM", "SSD", "Hard disk", "RAM"}, 'D'},
    {"What does HTML stand for?",
     {"HyperText Markup Language", "HighText Machine Language",
      "Hyperlink and Text Management Language", "Home Tool Markup Language"}, 'A'},
    {"Who is credited with inventing the World Wide Web?",
     {"Bill Gates", "Charles Babbage", "Tim Berners-Lee", "Steve Jobs"}, 'C'},
    {"How many bits are there in one byte?",
     {"4", "8", "16", "32"}, 'B'},
    {"Which of these is an operating system?",
     {"Oracle", "Python", "Chrome", "Linux"}, 'D'},
    {"Which protocol is used for secure web browsing?",
     {"HTTPS", "FTP", "SMTP", "Telnet"}, 'A'},
    {"What is the binary form of decimal 10?",
     {"1001", "1100", "1010", "0110"}, 'C'},
    {"Which device forwards data packets between different networks?",
     {"Monitor", "Router", "Scanner", "Printer"}, 'B'},
    {"What does USB stand for?",
     {"Unified System Bus", "Universal Storage Block",
      "User Serial Bridge", "Universal Serial Bus"}, 'D'},
    {"Which of these is an input device?",
     {"Keyboard", "Speaker", "Projector", "Plotter"}, 'A'},
    {"Charles Babbage is best known for designing which machine?",
     {"Telephone", "Transistor", "Analytical Engine", "Microprocessor"}, 'C'}
  },
  { /* Sports */
    {"How many players of one team are on the field in cricket?",
     {"9", "11", "12", "15"}, 'B'},
    {"How often are the Summer Olympic Games normally held?",
     {"Every 2 years", "Every 3 years", "Every 5 years", "Every 4 years"}, 'D'},
    {"In which sport is the term 'checkmate' used?",
     {"Chess", "Carrom", "Billiards", "Fencing"}, 'A'},
    {"How long is a standard football (soccer) match, excluding added time?",
     {"60 minutes", "80 minutes", "90 minutes", "100 minutes"}, 'C'},
    {"The Wimbledon championship is associated with which sport?",
     {"Golf", "Tennis", "Badminton", "Hockey"}, 'B'},
    {"How many players of one team are on a volleyball court?",
     {"5", "7", "9", "6"}, 'D'},
    {"The Thomas Cup is awarded in which sport?",
     {"Badminton", "Table Tennis", "Football", "Cricket"}, 'A'},
    {"What is the maximum number of runs off one legal ball hit for a boundary?",
     {"4", "5", "6", "8"}, 'C'},
    {"How many rings are there on the Olympic flag?",
     {"Four", "Five", "Six", "Seven"}, 'B'},
    {"Dhyan Chand is a legend of which sport?",
     {"Cricket", "Wrestling", "Athletics", "Hockey"}, 'D'},
    {"Viswanathan Anand is a world champion in which game?",
     {"Chess", "Snooker", "Squash", "Archery"}, 'A'},
    {"What is the official distance of a marathon?",
     {"21.1 km", "40 km", "42.195 km", "45 km"}, 'C'}
  },
  { /* C Programming */
    {"Who developed the C programming language?",
     {"James Gosling", "Dennis Ritchie", "Bjarne Stroustrup", "Guido van Rossum"}, 'B'},
    {"Which symbol ends a statement in C?",
     {":", ".", ",", ";"}, 'D'},
    {"Which function is used to print formatted output?",
     {"printf()", "scanf()", "gets()", "puts_f()"}, 'A'},
    {"What is the index of the first element of a C array?",
     {"1", "-1", "0", "It depends on the array"}, 'C'},
    {"Which operator gives the address of a variable?",
     {"*", "&", "->", "%"}, 'B'},
    {"Which keyword is used to define a structure?",
     {"class", "record", "union", "struct"}, 'D'},
    {"Which loop always executes its body at least once?",
     {"do-while", "for", "while", "None of these"}, 'A'},
    {"Which function opens a file in C?",
     {"open_file()", "fread()", "fopen()", "fstart()"}, 'C'},
    {"What is the value of 7 / 2 when both are integers?",
     {"3.5", "3", "4", "1"}, 'B'},
    {"Which character marks the end of a C string?",
     {"'\\n'", "'$'", "'.'", "'\\0'"}, 'D'},
    {"Which function seeds the random number generator?",
     {"srand()", "rand()", "seed()", "random_start()"}, 'A'},
    {"Which keyword exits a loop immediately?",
     {"continue", "exit_loop", "break", "stop"}, 'C'}
  }
};

/* ----------------------------- Input ------------------------------- */

/* Reads one line safely. Extra characters are discarded.
   Returns 0 if the input was longer than the buffer. */
static int readLine(char *buffer, int size)
{
    size_t len;
    int ch, fitted = 1;

    fflush(stdout);
    if (fgets(buffer, size, stdin) == NULL) {      /* end of input */
        printf("\nInput closed. Exiting the game.\n");
        exit(EXIT_SUCCESS);
    }
    len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    } else {
        while ((ch = getchar()) != '\n' && ch != EOF)
            fitted = 0;
    }
    return fitted;
}

/* Removes leading and trailing spaces in place. */
static void trim(char *s)
{
    char *start = s;
    size_t len;

    while (isspace((unsigned char)*start))
        start++;
    memmove(s, start, strlen(start) + 1);
    len = strlen(s);
    while (len > 0 && isspace((unsigned char)s[len - 1]))
        s[--len] = '\0';
}

/* Keeps asking until a whole number between min and max is typed. */
static int readInt(const char *prompt, int min, int max)
{
    char line[LINE_LEN];
    char *end;
    long value;

    for (;;) {
        printf("%s", prompt);
        if (readLine(line, sizeof line)) {
            trim(line);
            value = strtol(line, &end, 10);
            if (end != line && *end == '\0' && value >= min && value <= max)
                return (int)value;
        }
        printf("  Invalid input. Enter a number from %d to %d.\n", min, max);
    }
}

/* Keeps asking until A, B, C or D (either case) is typed. */
static char readOption(void)
{
    char line[LINE_LEN];
    char choice;

    for (;;) {
        printf("Your answer (A/B/C/D): ");
        if (readLine(line, sizeof line)) {
            trim(line);
            if (strlen(line) == 1) {
                choice = (char)toupper((unsigned char)line[0]);
                if (choice >= 'A' && choice <= 'D')
                    return choice;
            }
        }
        printf("  Invalid option. Please type only A, B, C or D.\n");
    }
}

static void pauseScreen(void)
{
    char line[LINE_LEN];

    printf("\nPress Enter to continue...");
    readLine(line, sizeof line);
}

/* Case-insensitive string comparison (1 = same). */
static int sameName(const char *a, const char *b)
{
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b))
            return 0;
        a++;
        b++;
    }
    return *a == *b;
}

/* A name has 2-20 letters/spaces and begins with a letter. */
static int isValidName(const char *name)
{
    size_t i, len = strlen(name);

    if (len < 2 || len >= NAME_LEN || !isalpha((unsigned char)name[0]))
        return 0;
    for (i = 1; i < len; i++)
        if (!isalpha((unsigned char)name[i]) && name[i] != ' ')
            return 0;
    return 1;
}

/* ----------------------------- Screens ----------------------------- */

static void displayWelcome(void)
{
    printf("\n**************************************************\n");
    printf("*                                                *\n");
    printf("*          QUIZ COMPETITION GAME                 *\n");
    printf("*          Inter-Department College Quiz         *\n");
    printf("*                                                *\n");
    printf("**************************************************\n");
}

static void displayMainMenu(void)
{
    printf("\n=================== MAIN MENU ====================\n");
    printf("  1. Start New Quiz\n");
    printf("  2. View Instructions\n");
    printf("  3. View Leaderboard\n");
    printf("  4. View Previous Results\n");
    printf("  5. Exit Game\n");
    printf("==================================================\n");
}

static void displayInstructions(void)
{
    printf("\n----------------- INSTRUCTIONS -------------------\n");
    printf("* %d to %d players take part.\n", MIN_PLAYERS, MAX_PLAYERS);
    printf("* One category is chosen for the whole game.\n");
    printf("* Players take turns; each gets %d questions.\n", ROUNDS);
    printf("* Type A, B, C or D and press Enter.\n");
    printf("* Correct answer: +%d points. Wrong answer: 0.\n", CORRECT_POINTS);
    printf("* From the 2nd correct answer in a row, you also\n");
    printf("  get a +%d streak bonus on each one.\n", STREAK_BONUS);
    printf("* The highest total wins. Equal totals are a tie.\n");
}

/* --------------------------- Game setup ---------------------------- */

static int registerPlayers(Player players[])
{
    char line[LINE_LEN];
    int count, i, j, accepted;

    printf("\n-------------- PLAYER REGISTRATION ---------------\n");
    count = readInt("Number of players (2-4): ", MIN_PLAYERS, MAX_PLAYERS);

    for (i = 0; i < count; i++) {
        do {
            accepted = 0;
            printf("Enter name of Player %d: ", i + 1);
            if (!readLine(line, sizeof line)) {
                printf("  Name is too long.\n");
                continue;
            }
            trim(line);
            if (!isValidName(line)) {
                printf("  Use 2-20 letters or spaces, starting with a letter.\n");
                continue;
            }
            accepted = 1;
            for (j = 0; j < i; j++) {
                if (sameName(players[j].name, line)) {
                    printf("  That name is already registered.\n");
                    accepted = 0;
                    break;
                }
            }
        } while (!accepted);

        strcpy(players[i].name, line);   /* length checked by isValidName */
        players[i].score = 0;
        players[i].streak = 0;
        players[i].correct = 0;
    }
    return count;
}

static Category selectCategory(void)
{
    int i;

    printf("\n---------------- SELECT CATEGORY -----------------\n");
    for (i = 0; i < CAT_COUNT; i++)
        printf("  %d. %s\n", i + 1, CATEGORY_NAMES[i]);
    return (Category)(readInt("Choose category (1-5): ", 1, CAT_COUNT) - 1);
}

/* Fills 'list' with pointers to the questions of one category. */
static int loadQuestions(Category category, const Question *list[])
{
    int i;

    for (i = 0; i < PER_CATEGORY; i++)
        list[i] = &BANK[category][i];
    return PER_CATEGORY;
}

/* Fisher-Yates shuffle: every order is possible, nothing is repeated. */
static void shuffleQuestions(const Question *list[], int count)
{
    int i, j;
    const Question *temp;

    for (i = count - 1; i > 0; i--) {
        j = rand() % (i + 1);
        temp = list[i];
        list[i] = list[j];
        list[j] = temp;
    }
}

/* --------------------------- Game play ----------------------------- */

static void displayQuestion(const Question *q, const char *playerName)
{
    int i;

    printf("\n--------------------------------------------------\n");
    printf("Turn: %s\n", playerName);
    printf("--------------------------------------------------\n");
    printf("%s\n", q->text);
    for (i = 0; i < 4; i++)
        printf("  %c. %s\n", 'A' + i, q->options[i]);
}

static int checkAnswer(const Question *q, char choice)
{
    return choice == q->answer;
}

/* Updates the player and returns the points won on this question. */
static int calculateScore(Player *p, int isCorrect)
{
    int points = 0;

    if (isCorrect) {
        p->streak++;
        p->correct++;
        points = CORRECT_POINTS;
        if (p->streak >= 2)
            points += STREAK_BONUS;
    } else {
        p->streak = 0;
    }
    p->score += points;
    return points;
}

static void displayLiveScore(const Player players[], int count, int round)
{
    int i;

    printf("\n========= LIVE SCOREBOARD (after round %d) =========\n", round);
    printf("  %-20s %7s %7s %6s\n", "Player", "Correct", "Streak", "Score");
    for (i = 0; i < count; i++)
        printf("  %-20s %7d %7d %6d\n", players[i].name,
               players[i].correct, players[i].streak, players[i].score);
    printf("====================================================\n");
}

static void displayWinner(const Player players[], int count)
{
    int i, best = players[0].score, tied = 0;

    for (i = 1; i < count; i++)
        if (players[i].score > best)
            best = players[i].score;
    for (i = 0; i < count; i++)
        if (players[i].score == best)
            tied++;

    printf("\n**************************************************\n");
    if (tied == 1) {
        for (i = 0; i < count; i++)
            if (players[i].score == best)
                printf("   WINNER: %s with %d points!\n", players[i].name, best);
    } else {
        printf("   IT'S A TIE at %d points! Joint winners:\n", best);
        for (i = 0; i < count; i++)
            if (players[i].score == best)
                printf("     - %s\n", players[i].name);
    }
    printf("**************************************************\n");
}

/* -------------------------- File handling -------------------------- */

/* Reads the next valid record. Damaged lines are skipped. */
static int readRecord(FILE *fp, Record *r)
{
    char line[LINE_LEN];

    while (fscanf(fp, " %127[^\n]", line) == 1) {
        if (sscanf(line, "%d|%10[^|]|%d|%20[^|]|%d", &r->game, r->date,
                   &r->category, r->name, &r->score) == 5
            && r->game > 0 && r->score >= 0
            && r->category >= 0 && r->category < CAT_COUNT)
            return 1;
    }
    return 0;
}

static int lastGameNumber(void)
{
    FILE *fp = fopen(RESULT_FILE, "r");
    Record r;
    int last = 0;

    if (fp == NULL)
        return 0;
    while (readRecord(fp, &r))
        if (r.game > last)
            last = r.game;
    fclose(fp);
    return last;
}

/* Appends one line per player. Returns 1 on success. */
static int saveResults(const Player players[], int count, Category category)
{
    FILE *fp;
    char date[11] = "unknown";
    time_t now = time(NULL);
    struct tm *local = localtime(&now);
    int i, game, ok = 1;

    if (local != NULL)
        strftime(date, sizeof date, "%Y-%m-%d", local);
    game = lastGameNumber() + 1;

    fp = fopen(RESULT_FILE, "a");
    if (fp == NULL)
        return 0;
    for (i = 0; i < count; i++)
        if (fprintf(fp, "%d|%s|%d|%s|%d\n", game, date, (int)category,
                    players[i].name, players[i].score) < 0)
            ok = 0;
    if (fclose(fp) != 0)
        ok = 0;
    return ok;
}

/* Shows the best score of each player, highest first (top 10). */
static void displayLeaderboard(void)
{
    FILE *fp = fopen(RESULT_FILE, "r");
    Record top[TOP_COUNT], r;
    int n = 0, i, j;

    printf("\n------------------ LEADERBOARD -------------------\n");
    if (fp != NULL) {
        while (readRecord(fp, &r)) {
            for (i = 0; i < n; i++)          /* is the player listed? */
                if (sameName(top[i].name, r.name))
                    break;
            if (i < n) {
                if (r.score <= top[i].score)
                    continue;
            } else if (n < TOP_COUNT) {
                i = n++;
            } else {
                i = TOP_COUNT - 1;           /* lowest entry */
                if (r.score <= top[i].score)
                    continue;
            }
            /* move the record up to its sorted position */
            for (j = i; j > 0 && top[j - 1].score < r.score; j--)
                top[j] = top[j - 1];
            top[j] = r;
        }
        fclose(fp);
    }

    if (n == 0) {
        printf("No results yet. Play a quiz first.\n");
        return;
    }
    printf("  %-4s %-20s %5s  %s\n", "Rank", "Player", "Score", "Category");
    for (i = 0; i < n; i++)
        printf("  %-4d %-20s %5d  %s\n", i + 1, top[i].name,
               top[i].score, CATEGORY_NAMES[top[i].category]);
}

/* Shows the players and scores of the most recent games. */
static void displayPreviousResults(void)
{
    int last = lastGameNumber(), shown = 0;
    FILE *fp;
    Record r;

    printf("\n---------------- PREVIOUS RESULTS ----------------\n");
    fp = fopen(RESULT_FILE, "r");
    if (fp == NULL || last == 0) {
        printf("No previous games found.\n");
        if (fp != NULL)
            fclose(fp);
        return;
    }
    while (readRecord(fp, &r)) {
        if (r.game <= last - RECENT_GAMES)
            continue;
        if (r.game != shown) {
            shown = r.game;
            printf("\nGame %d  |  %s  |  %s\n", r.game, r.date,
                   CATEGORY_NAMES[r.category]);
        }
        printf("  %-20s %5d\n", r.name, r.score);
    }
    fclose(fp);
}

/* ------------------------------ Quiz ------------------------------- */

static void playQuiz(void)
{
    Player players[MAX_PLAYERS];
    const Question *questions[PER_CATEGORY];
    const Question *q;
    Category category;
    int count, total, round, i, points, correct, next = 0;
    char choice;

    count = registerPlayers(players);
    category = selectCategory();
    total = loadQuestions(category, questions);
    shuffleQuestions(questions, total);

    printf("\nCategory: %s. Let the competition begin!\n",
           CATEGORY_NAMES[category]);

    for (round = 1; round <= ROUNDS; round++) {
        printf("\n################### ROUND %d of %d #################\n",
               round, ROUNDS);
        for (i = 0; i < count; i++) {
            q = questions[next++];           /* never used twice */
            displayQuestion(q, players[i].name);
            choice = readOption();
            correct = checkAnswer(q, choice);
            points = calculateScore(&players[i], correct);

            if (correct) {
                printf("\n  CORRECT! +%d points", points);
                if (points > CORRECT_POINTS)
                    printf(" (includes +%d streak bonus)", STREAK_BONUS);
                printf("\n");
            } else {
                printf("\n  WRONG! +0 points\n");
            }
            printf("  Correct answer: %c. %s\n", q->answer,
                   q->options[q->answer - 'A']);
        }
        displayLiveScore(players, count, round);
        pauseScreen();
    }

    displayWinner(players, count);
    if (saveResults(players, count, category))
        printf("\nResults saved to %s.\n", RESULT_FILE);
    else
        printf("\nWarning: results could not be saved.\n");
    displayLeaderboard();
}

int main(void)
{
    int choice;

    srand((unsigned int)time(NULL));
    displayWelcome();

    do {
        displayMainMenu();
        choice = readInt("Enter your choice (1-5): ", 1, 5);

        switch (choice) {
        case 1:
            playQuiz();
            pauseScreen();
            break;
        case 2:
            displayInstructions();
            pauseScreen();
            break;
        case 3:
            displayLeaderboard();
            pauseScreen();
            break;
        case 4:
            displayPreviousResults();
            pauseScreen();
            break;
        case 5:
            printf("\nThank you for playing. Goodbye!\n");
            break;
        }
    } while (choice != 5);

    return 0;
}
