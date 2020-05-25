#include <stdio.h>
#include <stdlib.h>
#include <time.h>
int search(int* room, int size) {
	int i, j;
	for (i = 0; i < size; i++)
		for (j = i + 1; j < size; j++)
			if (room[i] == room[j])
				return 1;
	return 0;
}
int main() {
	srand(time(NULL));
	int size, count, * room, day, flag = 0, state, e, d;
	char again, c[255];
	for (;;) { //application loop
		do {
			printf("enter day count: ");
			state = scanf("%d", &day);
			if (state != 1)
				scanf("%[^\n]", &c);
		} while (state != 1 || day <= 0);
		do {
			printf("enter room size: ");
			state = scanf("%d", &size);
			if (state != 1)
				scanf("%[^\n]", &c);
		} while (state != 1 || size <= 0);
		room = (int*)malloc(sizeof(int) * size);
		if (!room) {
			printf("Out of memory, quitting...\n");
			exit(1);
		}
		do {
			printf("enter simulation count: ");
			state = scanf("%d", &count);
			if (state != 1)
				scanf("%[^\n]", &c);
		} while (state != 1 || count <= 0);
		for (e = 0; e < count; e++) { //simulation loop
			for (d = 0; d < size; d++)
				room[d] = rand() % 365;
			flag += search(room, size);
		}
		printf("%d out of %d simulations (%0.2f%%)\n", flag, count, (flag * 1.0 / count * 100));
		free(room);
		flag = 0;
		do {
			printf("Again? (y/n): ");
			scanf(" %c", &again);
			if (again == 'n' || again == 'N')
				return 0;
			else if (again == 'y' || again == 'Y')
				system("cls"); //clear screen
		} while (again != 'n' && again != 'N' && again != 'y' && again != 'Y');
	}
}