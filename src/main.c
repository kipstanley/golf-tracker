#include <stdio.h>
#define MAX_ROUNDS 100

struct golf_round {
    char date[11];
    char course_name[50];
    int score;
    int fairways_hit;
    int fairways_missed;
    int greens_reg;
    char green_miss[20];
    int putts;
    char putt_miss[20];
};

//function to read rounds of golf from a file
void save_rounds(struct golf_round round_stored[], int count) {
    
    FILE *fp = fopen("golf_data.txt", "w");

    if (fp == NULL) {
	printf("Error: could not open file.\n");
	return;
    }

    
    for (int i = 0; i < count; i++) {
	fprintf(fp, "%s,%s,%d,%d,%d,%d,%s,%d,%s\n",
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

//function to load in rounds from a file
int load_rounds(struct golf_round round_stored[]) {
    FILE *fp = fopen("golf_data.txt", "r");
    int count = 0;

    if (fp == NULL) {
	return 0;
    }

    while (fscanf(fp, "%[^,],%[^,],%d,%d,%d,%d,%[^,],%d,%[^\n]\n",
            round_stored[count].date,
	    round_stored[count].course_name,
	    &round_stored[count].score,
	    &round_stored[count].fairways_hit,
	    &round_stored[count].fairways_missed,
	    &round_stored[count].greens_reg,
	    round_stored[count].green_miss,
	    &round_stored[count].putts,
	    round_stored[count].putt_miss) == 9) {

	    count++;
    }

    fclose(fp);
    printf("loaded %d rounds.\n", count);
    return count;
}

void stats_calc(struct golf_round round_stored[], int count) {
    int i;
    int lowest_score = 200;
    int total_score = 0;
    int total_fairways_hit = 0;
    int total_fairways = 0;
    int total_greens_reg = 0;
    int total_putts = 0;
    int holes_played = 0;
    float avg_score = 0;
    float green_reg_percent = 0;
    float fairways_hit_percent = 0;
    float avg_putts_round = 0;

    for (i = 0; i < count; i++) {
        total_score += round_stored[i].score;
	if (round_stored[i].score < lowest_score) {
	    lowest_score = round_stored[i].score;
	}
	total_fairways_hit += round_stored[i].fairways_hit;
        total_fairways += round_stored[i].fairways_hit + round_stored[i].fairways_missed;
	total_greens_reg += round_stored[i].greens_reg;
	total_putts += round_stored[i].putts;
    }

    holes_played = count == 0 ? count : count * 18;
    avg_score = count == 0 ? count : (float)total_score / count;
    green_reg_percent = (float)total_greens_reg / holes_played * 100;
    fairways_hit_percent = (float)total_fairways_hit / total_fairways * 100;
    avg_putts_round = (float)total_putts / count;

    printf("=======================================\n");
    printf("=============Your Stats================\n");
    printf("Low Score: %d\n", lowest_score);
    printf("Average Score: %f\n", avg_score);
    printf("Fairway %%: %f\n", fairways_hit_percent);
    printf("GIR %%: %f\n", green_reg_percent);
    printf("Average Putts: %f\n", avg_putts_round);

}



int main() {
    printf("Golf Stats Tracker\n");
    printf("==================\n\n");
    
    int menu_choice;
    //array to hold indivual round that are entered
    struct golf_round round_stored[MAX_ROUNDS];
    //counter makes sure round is entered to the correct element
    int round_count = 0;

    round_count = load_rounds(round_stored);

   //menu loop
    while(1) {
        stats_calc(round_stored, round_count);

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
    	    scanf("%s", round_stored[round_count].green_miss);

	    printf("Putts: ");
    	    scanf("%d", &round_stored[round_count].putts);

	    printf("Putt Miss Direction: ");
    	    scanf("%s", round_stored[round_count].putt_miss);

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
	    save_rounds(round_stored, round_count);
	    printf("Goodbye\n");
	    break;
	}
    }

    return 0;
}
