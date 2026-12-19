#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_CLASSES 50
#define DAY_START   (8 * 60)            /* 08:00 = 480 minutes  */
#define DAY_END     (20 * 60)           /* 20:00 = 1200 minutes */
#define U_SIZE      (DAY_END - DAY_START) /* 720 elements in U  */
#define NAME_LEN    50
#define CODE_LEN    15
#define LINE_LEN    128
#define DATA_FILE   "data/sample_routine.txt"
#define SAVE_FILE   "data/my_routine.txt"

/* One class of the routine */
struct ClassInfo {
    char code[CODE_LEN];   /* e.g. CSE173              */
    char name[NAME_LEN];   /* e.g. Discrete Mathematics */
    int  day;              /* 0 = Saturday ... 6 = Friday */
    int  start;            /* minutes after midnight    */
    int  end;              /* minutes after midnight    */
};

const char *DAY_NAMES[7] = {
    "Saturday", "Sunday", "Monday", "Tuesday",
    "Wednesday", "Thursday", "Friday"
};

struct ClassInfo routine[MAX_CLASSES];
int classCount = 0;

/* ---------- helper: read one line from the keyboard ---------- */
void readLine(char *buffer, int size)
{
    if (fgets(buffer, size, stdin) == NULL) {   /* input ended (Ctrl+D / Ctrl+Z) */
        printf("\nInput ended. Goodbye!\n");
        exit(0);
    }
    if (strchr(buffer, '\n') == NULL) {       /* line was too long:   */
        int ch;                                /* throw away the rest  */
        while ((ch = getchar()) != '\n' && ch != EOF) { }
    }
    buffer[strcspn(buffer, "\r\n")] = '\0';   /* remove newline */
}

/* ---------- helper: read an integer in [min, max] ---------- */
int readInt(const char *prompt, int min, int max)
{
    char line[LINE_LEN];
    int value;
    char extra;

    while (1) {
        printf("%s", prompt);
        readLine(line, LINE_LEN);
        /* sscanf must read exactly one number and nothing else */
        if (sscanf(line, "%d %c", &value, &extra) == 1 &&
            value >= min && value <= max) {
            return value;
        }
        printf("  [Error] Please enter a number from %d to %d.\n", min, max);
    }
}

/* ---------- helper: convert "HH:MM" to minutes ----------
 * returns -1 when the text is not a valid time            */
int parseTime(const char *text)
{
    int h, m;
    char extra;
    if (sscanf(text, "%d:%d %c", &h, &m, &extra) != 2) return -1;
    if (h < 0 || h > 23 || m < 0 || m > 59) return -1;
    return h * 60 + m;
}

/* ---------- helper: print minutes as "HH:MM" ---------- */
void printTime(int minutes)
{
    printf("%02d:%02d", minutes / 60, minutes % 60);
}

/* ============================================================
 *  SET OPERATIONS
 * ============================================================ */

/* Build the set of minutes occupied by one class.
 * set[i] = 1 when minute (DAY_START + i) is inside [start, end) */
void buildSet(struct ClassInfo c, int set[])
{
    int i;
    for (i = 0; i < U_SIZE; i++) {
        int minute = DAY_START + i;
        set[i] = (minute >= c.start && minute < c.end) ? 1 : 0;
    }
}

/* Intersection: result = A AND B.
 * Returns the number of elements in the intersection |A n B| */
int intersection(int a[], int b[], int result[])
{
    int i, count = 0;
    for (i = 0; i < U_SIZE; i++) {
        result[i] = (a[i] == 1 && b[i] == 1) ? 1 : 0;
        count += result[i];
    }
    return count;
}

/* Union: a = a OR b  (adds the elements of b into a) */
void unionInto(int a[], int b[])
{
    int i;
    for (i = 0; i < U_SIZE; i++) {
        if (b[i] == 1) a[i] = 1;
    }
}

/* Print a 0/1 set as time ranges, e.g. "10:00-10:30, 14:00-15:00" */
void printSetAsRanges(int set[])
{
    int i = 0, first = 1;
    while (i < U_SIZE) {
        if (set[i] == 1) {
            int startIdx = i;
            while (i < U_SIZE && set[i] == 1) i++;   /* find end of block */
            if (!first) printf(", ");
            printTime(DAY_START + startIdx);
            printf("-");
            printTime(DAY_START + i);
            first = 0;
        } else {
            i++;
        }
    }
    if (first) printf("(empty set)");
}

/* ============================================================
 *  ROUTINE FEATURES
 * ============================================================ */

/* Check one new class against the existing routine.
 * Returns 1 if it is valid (no wrong values), 0 otherwise.   */
int isValidClass(struct ClassInfo c)
{
    if (c.day < 0 || c.day > 6) return 0;
    if (c.start < DAY_START || c.end > DAY_END) return 0;
    if (c.start >= c.end) return 0;
    if (strlen(c.code) == 0 || strlen(c.name) == 0) return 0;
    return 1;
}

/* Count clashes of class c with every stored class (same day). */
int countClashesWith(struct ClassInfo c, int printThem)
{
    int setA[U_SIZE], setB[U_SIZE], common[U_SIZE];
    int i, clashes = 0;

    buildSet(c, setA);
    for (i = 0; i < classCount; i++) {
        if (routine[i].day != c.day) continue;   /* different day */
        buildSet(routine[i], setB);
        if (intersection(setA, setB, common) > 0) {
            clashes++;
            if (printThem) {
                printf("  [Warning] Clashes with %s (", routine[i].code);
                printTime(routine[i].start); printf("-");
                printTime(routine[i].end);
                printf("). Common time: ");
                printSetAsRanges(common);
                printf("\n");
            }
        }
    }
    return clashes;
}

/* Menu 1: add a class from the keyboard */
void addClass(void)
{
    struct ClassInfo c;
    char line[LINE_LEN];
    int i;

    if (classCount >= MAX_CLASSES) {
        printf("  [Error] Routine is full (%d classes).\n", MAX_CLASSES);
        return;
    }

    do {
        printf("Course code  : ");
        readLine(c.code, CODE_LEN);
    } while (strlen(c.code) == 0);

    do {
        printf("Course name  : ");
        readLine(c.name, NAME_LEN);
    } while (strlen(c.name) == 0);

    printf("Days: ");
    for (i = 0; i < 7; i++) printf("%d=%s  ", i + 1, DAY_NAMES[i]);
    printf("\n");
    c.day = readInt("Day (1-7)    : ", 1, 7) - 1;

    while (1) {
        printf("Start (HH:MM): ");
        readLine(line, LINE_LEN);
        c.start = parseTime(line);
        printf("End   (HH:MM): ");
        readLine(line, LINE_LEN);
        c.end = parseTime(line);

        if (c.start == -1 || c.end == -1)
            printf("  [Error] Use the format HH:MM, e.g. 09:30\n");
        else if (c.start < DAY_START || c.end > DAY_END)
            printf("  [Error] Time must be between 08:00 and 20:00.\n");
        else if (c.start >= c.end)
            printf("  [Error] End time must be after start time.\n");
        else
            break;
    }

    /* warn the user before saving if the class clashes */
    if (countClashesWith(c, 1) > 0) {
        printf("  The class is still added so you can see it in the report.\n");
    }
    routine[classCount++] = c;
    printf("  Class added. Total classes: %d\n", classCount);
}

/* Menu 2: show all classes sorted by day and start time */
void viewRoutine(void)
{
    int order[MAX_CLASSES];
    int i, j;

    if (classCount == 0) {
        printf("  Routine is empty.\n");
        return;
    }
    for (i = 0; i < classCount; i++) order[i] = i;

    /* simple bubble sort on (day, start) */
    for (i = 0; i < classCount - 1; i++) {
        for (j = 0; j < classCount - 1 - i; j++) {
            struct ClassInfo a = routine[order[j]];
            struct ClassInfo b = routine[order[j + 1]];
            if (a.day > b.day || (a.day == b.day && a.start > b.start)) {
                int t = order[j]; order[j] = order[j + 1]; order[j + 1] = t;
            }
        }
    }

    printf("\n  %-3s %-10s %-28s %-10s %s\n", "No", "Code", "Course Name", "Day", "Time");
    printf("  ------------------------------------------------------------------\n");
    for (i = 0; i < classCount; i++) {
        struct ClassInfo c = routine[order[i]];
        printf("  %-3d %-10s %-28s %-10s ", order[i] + 1, c.code, c.name, DAY_NAMES[c.day]);
        printTime(c.start); printf("-"); printTime(c.end);
        printf("\n");
    }
}

/* Menu 3: check every pair of classes for a conflict */
void checkConflicts(void)
{
    int setA[U_SIZE], setB[U_SIZE], common[U_SIZE];
    int i, j, size, total = 0;

    if (classCount < 2) {
        printf("  Add at least two classes first.\n");
        return;
    }
    printf("\n  Checking every pair: is A n B empty?\n");
    printf("  ------------------------------------------------------------------\n");

    for (i = 0; i < classCount; i++) {
        for (j = i + 1; j < classCount; j++) {
            if (routine[i].day != routine[j].day) continue;
            buildSet(routine[i], setA);
            buildSet(routine[j], setB);
            size = intersection(setA, setB, common);
            if (size > 0) {
                total++;
                printf("  CONFLICT %d on %s\n", total, DAY_NAMES[routine[i].day]);
                printf("    A = %s ", routine[i].code);
                printTime(routine[i].start); printf("-"); printTime(routine[i].end);
                printf("\n    B = %s ", routine[j].code);
                printTime(routine[j].start); printf("-"); printTime(routine[j].end);
                printf("\n    A n B = ");
                printSetAsRanges(common);
                printf("  (%d minutes)\n", size);
            }
        }
    }
    if (total == 0)
        printf("  No conflict found. Every intersection is the empty set.\n");
    else
        printf("  Total conflicts: %d\n", total);
}

/* Menu 4: free time of one day = U - (union of the day's classes) */
void availableSlots(void)
{
    int busy[U_SIZE], classSet[U_SIZE], freeSet[U_SIZE];
    int i, day, minLen, found = 0;

    day = readInt("Day (1=Sat 2=Sun 3=Mon 4=Tue 5=Wed 6=Thu 7=Fri): ", 1, 7) - 1;
    minLen = readInt("Minimum free length in minutes (e.g. 30): ", 1, U_SIZE);

    for (i = 0; i < U_SIZE; i++) busy[i] = 0;          /* empty set */
    for (i = 0; i < classCount; i++) {
        if (routine[i].day == day) {
            buildSet(routine[i], classSet);
            unionInto(busy, classSet);                 /* busy = busy U class */
        }
    }
    for (i = 0; i < U_SIZE; i++) freeSet[i] = 1 - busy[i];  /* complement */

    printf("\n  %s  (U = 08:00-20:00)\n", DAY_NAMES[day]);
    printf("  Busy  = "); printSetAsRanges(busy); printf("\n");
    printf("  Free slots of at least %d minutes:\n", minLen);

    /* print only free blocks that are long enough */
    i = 0;
    while (i < U_SIZE) {
        if (freeSet[i] == 1) {
            int s = i;
            while (i < U_SIZE && freeSet[i] == 1) i++;
            if (i - s >= minLen) {
                printf("    ");
                printTime(DAY_START + s); printf(" - "); printTime(DAY_START + i);
                printf("  (%d min)\n", i - s);
                found = 1;
            }
        } else {
            i++;
        }
    }
    if (!found) printf("    No free slot of that length.\n");
}

/* Menu 5: load classes from a text file
 * line format:  CODE|Course Name|Day(1-7)|HH:MM|HH:MM          */
void loadFromFile(const char *fileName)
{
    FILE *fp = fopen(fileName, "r");
    char line[LINE_LEN];
    int loaded = 0, skipped = 0;

    if (fp == NULL) {
        printf("  [Error] Cannot open %s\n", fileName);
        return;
    }
    while (fgets(line, LINE_LEN, fp) != NULL) {
        struct ClassInfo c;
        char startText[10], endText[10];
        int day;

        if (line[0] == '#' || line[0] == '\n' || line[0] == '\r') continue;
        if (sscanf(line, "%14[^|]|%49[^|]|%d|%9[^|]|%9s",
                   c.code, c.name, &day, startText, endText) != 5) {
            skipped++;
            continue;
        }
        c.day = day - 1;
        c.start = parseTime(startText);
        c.end = parseTime(endText);
        if (!isValidClass(c) || classCount >= MAX_CLASSES) {
            skipped++;
            continue;
        }
        routine[classCount++] = c;
        loaded++;
    }
    fclose(fp);
    printf("  Loaded %d classes from %s", loaded, fileName);
    if (skipped > 0) printf(" (%d invalid lines skipped)", skipped);
    printf("\n");
}

/* Menu 6: save the routine to a text file */
void saveToFile(const char *fileName)
{
    FILE *fp = fopen(fileName, "w");
    int i;
    if (fp == NULL) {
        printf("  [Error] Cannot write %s\n", fileName);
        return;
    }
    fprintf(fp, "# CODE|Course Name|Day(1=Sat..7=Fri)|Start|End\n");
    for (i = 0; i < classCount; i++) {
        fprintf(fp, "%s|%s|%d|%02d:%02d|%02d:%02d\n",
                routine[i].code, routine[i].name, routine[i].day + 1,
                routine[i].start / 60, routine[i].start % 60,
                routine[i].end / 60, routine[i].end % 60);
    }
    fclose(fp);
    printf("  Saved %d classes to %s\n", classCount, fileName);
}

/* Menu 7: delete a class by its number in the list */
void deleteClass(void)
{
    int i, n;
    if (classCount == 0) {
        printf("  Routine is empty.\n");
        return;
    }
    viewRoutine();
    n = readInt("Class number to delete: ", 1, classCount) - 1;
    printf("  Deleted %s\n", routine[n].code);
    for (i = n; i < classCount - 1; i++) routine[i] = routine[i + 1];
    classCount--;
}

/* ============================================================
 *  MAIN MENU
 * ============================================================ */
int main(void)
{
    int choice;

    printf("==============================================\n");
    printf("   CLASS ROUTINE CONFLICT CHECKER (Set Theory)\n");
    printf("==============================================\n");

    do {
        printf("\n---------------- MENU ----------------\n");
        printf(" 1. Add a class\n");
        printf(" 2. View routine\n");
        printf(" 3. Check conflicts (A n B)\n");
        printf(" 4. Show available time slots\n");
        printf(" 5. Load sample routine from file\n");
        printf(" 6. Save routine to file\n");
        printf(" 7. Delete a class\n");
        printf(" 0. Exit\n");
        choice = readInt("Enter choice: ", 0, 7);

        switch (choice) {
            case 1: addClass();               break;
            case 2: viewRoutine();            break;
            case 3: checkConflicts();         break;
            case 4: availableSlots();         break;
            case 5: loadFromFile(DATA_FILE);  break;
            case 6: saveToFile(SAVE_FILE);    break;
            case 7: deleteClass();            break;
            case 0: printf("Goodbye!\n");     break;
        }
    } while (choice != 0);

    return 0;
}
