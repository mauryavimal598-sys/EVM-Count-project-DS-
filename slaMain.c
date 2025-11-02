#include <stdio.h>
#include <string.h>
#include "slaCodeHeader.h"

// main
int main() {
    int ch;
    while (1) {
        printf("\n--- Main Menu ---\n");
        printf("1. Voter List\n");
        printf("2. Recent Logins\n");
        printf("3. Voter Queue\n");
        printf("4. Constituency Tree\n");
        printf("5. Vote Count\n");
        printf("6. Exit\n");
        printf("Choice: ");

        scanf("%d", &ch);
        getchar();

        switch (ch) {
            case 1:
                voterListMenu();
                break;

            case 2:
                showLogins();
                break;

            case 3:
                voterQueueMenu();
                break;

            case 4:
                constituencyMenu();
                break;

            case 5:
                voteMenu();
                break;

            case 6:
                printf("Exiting...\n");
                return 0;

            default:
                printf("Invalid.\n");
                break;
        }
    }
}
