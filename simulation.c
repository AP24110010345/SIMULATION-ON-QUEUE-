#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>   

#define MAX 10

void clear() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void slowPrint(const char *text, int delay) {
    for (int i = 0; text[i] != '\0'; i++) {
        printf("%c", text[i]);
        fflush(stdout);
        usleep(delay);
    }
}

void loading(const char *msg) {
    printf("%s", msg);
    fflush(stdout);
    for (int i = 0; i < 5; i++) {
        printf(".");
        fflush(stdout);
        usleep(500000);
    }
    printf("\n");
}

int main() {
    char queue[MAX][20];
    int front = -1, rear = -1;
    int choice;

    while (1) {
        clear();
        slowPrint("\n=====CAR WASH QUEUE SIMULATION =====\n", 20000);

        printf("1. Add Car to Queue\n");
        printf("2. Wash Next Car\n");
        printf("3. Display Queue\n");
        printf("4. Exit\n");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        clear(); 

        if (choice == 1) {
            if (rear == MAX - 1) {
                slowPrint("Queue is full! Cannot add more cars.\n", 15000);
                sleep(2);
            } else {
                char car[20];
                slowPrint("Enter Car Number/Name: ", 15000);
                scanf("%s", car);

                if (front == -1) front = 0;
                rear++;

                int i = 0;
                while (car[i] != '\0') {
                    queue[rear][i] = car[i];
                    i++;
                }
                queue[rear][i] = '\0';

                slowPrint("\nAdding car to queue", 20000);
                loading("");

                slowPrint("Car added successfully!\n", 20000);
                sleep(1);
            }
        }

        else if (choice == 2) {
            if (front == -1 || front > rear) {
                slowPrint("No cars to wash!\n", 20000);
                sleep(2);
            } else {
                slowPrint("Car moved to washing station: ", 20000);
                printf("%s\n", queue[front]);

                loading("Washing car");

                slowPrint("Car washed successfully!\n", 20000);

                front++;
                if (front > rear)
                    front = rear = -1;

                sleep(2);
            }
        }

        else if (choice == 3) {
            if (front == -1) {
                slowPrint("No cars waiting in queue.\n", 20000);
            } else {
                slowPrint("Cars currently in queue:\n", 20000);
                printf("---------------------------\n");
                int i = front;
                while (i <= rear) {
                    slowPrint(queue[i], 15000);
                    printf("\n");
                    i++;
                }
            }
            printf("\n");
            slowPrint("Press Enter to continue...", 15000);
            getchar(); getchar();
        }

        else if (choice == 4) {
            slowPrint("Exiting the program...\n", 20000);
            sleep(1);
            return 0;
        }

        else {
            slowPrint("Invalid choice! Try again.\n", 20000);
            sleep(1);
        }
    }
}