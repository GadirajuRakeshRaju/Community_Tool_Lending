/* Community Tool Lending Desk - PPS Hackathon
   Functions: 1) add tool  2) lend tool to a neighbour with return date
              3) return a tool  4) list overdue tools
   Level up : show which tool is borrowed the most                      */
#include <stdio.h>
#include <string.h>

#define MAX_TOOLS 30

struct Tool {
    char name[40];
    int  isLent;                          /* 1 = lent out, 0 = at the desk */
    char borrower[40];                    /* neighbour who has it          */
    int  dueDay, dueMonth, dueYear;       /* return date                   */
    int  timesBorrowed;                   /* for the level-up              */
};

struct Tool tools[MAX_TOOLS];
int toolCount = 0;

/* ---------- small helpers ---------- */
void readLine(char *text, int size) {
    fgets(text, size, stdin);
    text[strcspn(text, "\n")] = '\0';
}

int readInt(const char *msg, int low, int high) {
    int value;
    while (1) {
        printf("%s", msg);
        if (scanf("%d", &value) == 1 && value >= low && value <= high) {
            getchar();               /* remove leftover newline */
            return value;
        }
        printf("  Invalid! Enter a number from %d to %d.\n", low, high);
        while (getchar() != '\n');   /* clear bad input */
    }
}

/* ask for a date and return it as one number: yyyymmdd */
int readDate(const char *label, int *d, int *m, int *y) {
    printf("  %s\n", label);
    *d = readInt("    Day (1-31): ", 1, 31);
    *m = readInt("    Month (1-12): ", 1, 12);
    *y = readInt("    Year (e.g. 2026): ", 2000, 2100);
    return *y * 10000 + *m * 100 + *d;
}

int dueKey(struct Tool t) { return t.dueYear * 10000 + t.dueMonth * 100 + t.dueDay; }

/* rough day count (30-day months) - good enough to show "days late" */
int dayNumber(int d, int m, int y) { return y * 360 + m * 30 + d; }

/* show tools; mode 0 = all, 1 = only available, 2 = only lent */
int listTools(int mode) {
    int i, shown = 0;
    printf("\n  Tools:\n");
    for (i = 0; i < toolCount; i++) {
        if (mode == 1 && tools[i].isLent)  continue;
        if (mode == 2 && !tools[i].isLent) continue;
        printf("   %d. %-20s %s\n", i + 1, tools[i].name,
               tools[i].isLent ? "(lent)" : "(available)");
        shown++;
    }
    if (shown == 0) printf("   (none)\n");
    return shown;
}

/* ---------- 1) add a tool ---------- */
void addTool(void) {
    if (toolCount == MAX_TOOLS) {
        printf("  Tool limit reached!\n");
        return;
    }
    struct Tool *t = &tools[toolCount];
    printf("  Enter tool name (e.g. Ladder, Drill): ");
    readLine(t->name, 40);
    if (strlen(t->name) == 0) {
        printf("  Name cannot be empty.\n");
        return;
    }
    t->isLent = 0;
    t->borrower[0] = '\0';
    t->timesBorrowed = 0;
    toolCount++;
    printf("  Tool added successfully.\n");
}

/* ---------- 2) lend a tool ---------- */
void lendTool(void) {
    if (listTools(1) == 0) {
        printf("  No tool is available to lend.\n");
        return;
    }
    int n = readInt("  Choose tool number: ", 1, toolCount) - 1;
    if (tools[n].isLent) {
        printf("  '%s' is already lent to %s.\n", tools[n].name, tools[n].borrower);
        return;
    }
    struct Tool *t = &tools[n];
    printf("  Neighbour's name: ");
    readLine(t->borrower, 40);
    readDate("Return date:", &t->dueDay, &t->dueMonth, &t->dueYear);
    t->isLent = 1;
    t->timesBorrowed++;
    printf("  '%s' lent to %s, due back on %02d-%02d-%04d.\n",
           t->name, t->borrower, t->dueDay, t->dueMonth, t->dueYear);
}

/* ---------- 3) return a tool ---------- */
void returnTool(void) {
    if (listTools(2) == 0) {
        printf("  No tool is out right now.\n");
        return;
    }
    int n = readInt("  Choose tool number: ", 1, toolCount) - 1;
    if (!tools[n].isLent) {
        printf("  '%s' is already at the desk.\n", tools[n].name);
        return;
    }
    printf("  '%s' returned by %s. Thank you!\n", tools[n].name, tools[n].borrower);
    tools[n].isLent = 0;
    tools[n].borrower[0] = '\0';
}

/* ---------- 4) list overdue tools ---------- */
void showOverdue(void) {
    int d, m, y, i, found = 0;
    int today = readDate("Today's date:", &d, &m, &y);

    printf("\n  ===== Overdue tools =====\n");
    for (i = 0; i < toolCount; i++) {
        if (tools[i].isLent && dueKey(tools[i]) < today) {
            int late = dayNumber(d, m, y) -
                       dayNumber(tools[i].dueDay, tools[i].dueMonth, tools[i].dueYear);
            printf("   %-20s %-15s due %02d-%02d-%04d (about %d day%s late)\n",
                   tools[i].name, tools[i].borrower,
                   tools[i].dueDay, tools[i].dueMonth, tools[i].dueYear,
                   late, late == 1 ? "" : "s");
            found++;
        }
    }
    if (!found) printf("   No overdue tools. Great!\n");
}

/* ---------- level up: most borrowed tool ---------- */
void showMostBorrowed(void) {
    int i, max = 0;
    for (i = 0; i < toolCount; i++)
        if (tools[i].timesBorrowed > max) max = tools[i].timesBorrowed;

    if (max == 0) {
        printf("  No tool has been borrowed yet.\n");
        return;
    }
    printf("\n  Most borrowed (%d time%s):\n", max, max == 1 ? "" : "s");
    for (i = 0; i < toolCount; i++)           /* prints all tools on a tie */
        if (tools[i].timesBorrowed == max)
            printf("   * %s\n", tools[i].name);
}

/* ---------- main menu ---------- */
int main(void) {
    int choice;
    do {
        printf("\n===== COMMUNITY TOOL LENDING DESK =====\n");
        printf(" 1. Add a tool\n 2. Lend a tool\n 3. Return a tool\n");
        printf(" 4. List overdue tools\n 5. Show most borrowed tool\n 6. Exit\n");
        choice = readInt("Enter choice: ", 1, 6);
        switch (choice) {
            case 1: addTool();           break;
            case 2: lendTool();          break;
            case 3: returnTool();        break;
            case 4: showOverdue();       break;
            case 5: showMostBorrowed();  break;
            case 6: printf("Thank you! Happy fixing.\n"); break;
        }
    } while (choice != 6);
    return 0;
}
