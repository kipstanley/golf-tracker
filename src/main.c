#include <stdio.h>
#define MAX_ROUNDS 100

 struct golf_round {
	char date[11];
	char course_name[50];
	char green_miss[20];
	char putt_miss[20];
	int score;
	int fairways_hit;
	int fairways_missed;
	int greens_reg;
	int putts;
    };

void save_rounds(struct golf_round round_stored[], count) {
    FILE *fp = fopen("golf-tracker.txt", "w");

    if (fp == NULL) {
	printf("Error: could not open file.\n");
	return;
    }

    for (int i = 0; i < count; i++) {
	fprintf(fp, "%s,%s,%d,%d,%d,%d,%d,%s,%d,%s\n",
	    round_stored[i].date,
	    round_stored[i].course_name,
	    round_stored[i].score,
	    round_stored[i].fairways_hit,
	    round_stored[i].fairways_missed,
	    round_stored[i].greens_reg,
	    round_stored[i].green_miss,
	    round_stored[i].putts,
	    round_stored[i].putt_miss);
    }

    fclose(fp);
    printf("Saved %d rounds.\n", count);
}



int main() {
    printf("Golf Stats Tracker\n");
    printf("==================\n\n");
    
    int menu_choice;
    //array to hold indivual round that are entered
    struct golf_round round_stored[MAX_ROUNDS];
    //counter makes sure round is entered to the correct element
    int round_count = 0;
   //menu loop
    while(1) {
	printf("\n=== Golf Tracker ===\n");
        printf("1. Add Round\n");
        printf("2. List Rounds\n");
        printf("3. Quit\n");
        printf("Choice: ");
        scanf("%d", &menu_choice);
        //adding round
	if (menu_choice == 1) {
    
    	    printf("====Enter Your Round====\n\n");
    
    	    printf("Date: ");
    	    scanf("%s", round_stored[round_count].date);

    	    printf("Course Name: ");
    	    scanf("%s", round_stored[round_count].course_name);

    	    printf("Score: ");
    	    scanf("%d", &round_stored[round_count].score);

	    printf("Fairways Hit: ");
    	    scanf("%d", &round_stored[round_count].fairways_hit);

	    printf("Fairways Missed: ");
    	    scanf("%d", &round_stored[round_count].fairways_missed);

	    printf("GIR: ");
    	    scanf("%d", &round_stored[round_count].greens_reg);

	    printf("Green Miss Direction: ");
    	    scanf("%s", &round_stored[round_count].green_miss);

	    printf("Putts: ");
    	    scanf("%d", &round_stored[round_count].putts);

	    printf("Putt Miss Direction: ");
    	    scanf("%s", &round_stored[round_count].putt_miss);

	    round_count++;
	}
	//list of all rounds
	else if (menu_choice == 2) {
	    int i;
	    printf("====Your Saved Rounds====\n");

	    for (i = 0; i < round_count; i++) {
		printf("%d. %s at %s - Score: %d\n", 
			i + 1,
			round_stored[i].date,
			round_stored[i].course_name,
			round_stored[i].score);

		printf("=====================\n\n");
	    }
	    if (round_count == 0) {
	    	printf("No Rounds.\n");
	    }
	}
	else if (menu_choice == 3) {
	    printf("Goodbye\n");
	    break;
	}
    }

    return 0;
}
