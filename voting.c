#include <stdio.h>
#include <string.h>

#define TOTAL_STUDENTS 6
#define TOTAL_CAND 3
#define MAX_VOTED TOTAL_STUDENTS

/* Student data */
char student_ids[TOTAL_STUDENTS][20] = {
    "0325704788", "0325704802", "0325704805",
    "0325704801", "0325704809", "0325704787"
};

char student_names[TOTAL_STUDENTS][50] = {
    "Sheikh Farhana Yasmin",
    "Imam Uddin",
    "Ekram Hassan",
    "Tanvir Fokir",
    "Any",
    "Arif Ahmed Akash"
};

/* Candidate data */
char cand_ids[TOTAL_CAND][10] = {"1", "2", "3"};
char cand_names[TOTAL_CAND][50] = {
    "Nusaiba Islam",
    "Arif Akash",
    "Imam Sajid"
};

int cand_votes[TOTAL_CAND] = {0, 0, 0};

/* Voting record */
char voted_ids[MAX_VOTED][20];
int total_voted = 0;

/* Function declarations */
int valid_voter(char id[], char name[]);
int already_voted(char id[]);
void record_vote(char id[]);
void show_candidates();
void voting_session();
void admin_menu();
void show_winner();

/* Check voter validity */
int valid_voter(char id[], char name[]) {
    for (int i = 0; i < TOTAL_STUDENTS; i++) {
        if (strcmp(student_ids[i], id) == 0 &&
            strcmp(student_names[i], name) == 0) {
            return 1;
        }
    }
    return 0;
}

/* Check if already voted */
int already_voted(char id[]) {
    for (int i = 0; i < total_voted; i++) {
        if (strcmp(voted_ids[i], id) == 0) {
            return 1;
        }
    }
    return 0;
}

/* Record voter ID */
void record_vote(char id[]) {
    strcpy(voted_ids[total_voted], id);
    total_voted++;
}

/* Show candidate list */
void show_candidates() {
    printf("\n--- Candidate List ---\n");
    for (int i = 0; i < TOTAL_CAND; i++) {
        printf("ID: %s | Name: %s\n", cand_ids[i], cand_names[i]);
    }
}

/* Voting process */
void voting_session() {
    char id[20], name[50], choice[10];

    printf("\nEnter Student ID: ");
    scanf("%s", id);
    getchar();

    printf("Enter Full Name: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = 0;

    if (!valid_voter(id, name)) {
        printf("Invalid voter credentials.\n");
        return;
    }

    if (already_voted(id)) {
        printf("You have already voted.\n");
        return;
    }

    show_candidates();

    printf("Enter Candidate ID to vote: ");
    scanf("%s", choice);

    for (int i = 0; i < TOTAL_CAND; i++) {
        if (strcmp(choice, cand_ids[i]) == 0) {
            cand_votes[i]++;
            record_vote(id);
            printf("Vote cast successfully!\n");
            return;
        }
    }

    printf("Invalid candidate ID.\n");
}

/* Admin menu */
void admin_menu() {
    int pass;
    printf("\nEnter Admin Password: ");
    scanf("%d", &pass);

    if (pass != 1234) {
        printf("Wrong password!\n");
        return;
    }

    printf("\n--- Admin Panel ---\n");
    printf("Total Votes Cast: %d\n", total_voted);

    for (int i = 0; i < TOTAL_CAND; i++) {
        printf("%s : %d votes\n", cand_names[i], cand_votes[i]);
    }

    show_winner();
}

/* Show winner */
void show_winner() {
    int max_votes = -1, winner = -1;

    for (int i = 0; i < TOTAL_CAND; i++) {
        if (cand_votes[i] > max_votes) {
            max_votes = cand_votes[i];
            winner = i;
        }
    }

    if (max_votes <= 0) {
        printf("\nNo votes cast yet.\n");
        return;
    }

    printf("\n🏆 Winner 🏆\n");
    printf("Name: %s\n", cand_names[winner]);
    printf("Votes: %d\n", max_votes);
}

/* Main menu */
int main() {
    int choice;

    while (1) {
        printf("\n===== VoteSecure =====\n");
        printf("1. Vote\n");
        printf("2. View Candidates\n");
        printf("3. Admin Menu\n");
        printf("4. Exit\n");
        printf("Choose: ");
        scanf("%d", &choice);

        if (choice == 1)
            voting_session();
        else if (choice == 2)
            show_candidates();
        else if (choice == 3)
            admin_menu();
        else if (choice == 4) {
            printf("Exiting VoteSecure...\n");
            break;
        } else
            printf("Invalid choice.\n");
    }

    return 0;
}
