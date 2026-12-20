#include <stdio.h>
#include <string.h>

#define QUEUE_SIZE 5
#define MOVIE_COUNT 4
#define NAME_LEN 30
#define MAX_TICKETS 5

struct Movie {
    char name[NAME_LEN];
    int price;
    int seats;
};

struct Booking {
    int id;
    char name[NAME_LEN];
    int movie;
    int tickets;
};

struct Movie movies[MOVIE_COUNT] = {
    {"Kalki 2898 AD", 250, 10},
    {"Pushpa 2", 200, 8},
    {"Salaar", 180, 6},
    {"Hanuman", 150, 10}
};

struct Booking queue[QUEUE_SIZE];
int front = -1, rear = -1;

int nextId = 1, confirmed = 0, rejected = 0;
int totalTickets = 0, revenue = 0;

int isEmpty() {
    return front == -1;
}

int isFull() {
    return (rear + 1) % QUEUE_SIZE == front;
}

int count() {
    return isEmpty() ? 0 :
    (rear - front + QUEUE_SIZE) % QUEUE_SIZE + 1;
}

int enqueue(struct Booking b) {
    if (isFull()) {
        printf("Queue is full! Please wait and try again later.\n");
        return 0;
    }

    if (isEmpty())
        front = rear = 0;
    else
        rear = (rear + 1) % QUEUE_SIZE;

    queue[rear] = b;
    return 1;
}

int dequeue(struct Booking *b) {
    if (isEmpty()) {
        printf("Queue is empty! No customer is waiting.\n");
        return 0;
    }

    *b = queue[front];

    if (front == rear)
        front = rear = -1;
    else
        front = (front + 1) % QUEUE_SIZE;

    return 1;
}

int peek(struct Booking *b) {
    if (isEmpty())
        return 0;

    *b = queue[front];
    return 1;
}

int readInt() {
    char line[50];
    int n;

    if (fgets(line, sizeof(line), stdin) == NULL)
        return -1;

    if (sscanf(line, "%d", &n) != 1)
        return -1;

    return n;
}

void showMovies() {
    int i;

    printf("\nNo Movie                   Price Seats left\n");
    printf("-- --------------------- ----- ----------\n");

    for (i = 0; i < MOVIE_COUNT; i++)
        printf("%-3d %-22s %-6d %d\n",
        i + 1, movies[i].name, movies[i].price,
        movies[i].seats);
}

void joinQueue() {
    struct Booking b;
    int m, t;

    showMovies();

    printf("\nEnter customer name: ");

    if (fgets(b.name, NAME_LEN, stdin) == NULL)
        return;

    b.name[strcspn(b.name, "\n")] = '\0';

    if (strlen(b.name) == 0) {
        printf("Name cannot be empty.\n");
        return;
    }

    printf("Enter movie number (1-%d): ", MOVIE_COUNT);
    m = readInt();

    if (m < 1 || m > MOVIE_COUNT) {
        printf("Invalid movie number.\n");
        return;
    }

    printf("Enter number of tickets (1-%d): ", MAX_TICKETS);
    t = readInt();

    if (t < 1 || t > MAX_TICKETS) {
        printf("Invalid number of tickets.\n");
        return;
    }

    b.id = nextId;
    b.movie = m - 1;
    b.tickets = t;

    if (enqueue(b)) {
        nextId++;
        printf("Request #%d added to the queue. Position in queue: %d\n",
        b.id, count());
    }
}

void processNext() {
    struct Booking b;
    int cost;

    if (!dequeue(&b))
        return;

    printf("\nProcessing request #%d : %s, %s, %d ticket(s)\n",
    b.id, b.name, movies[b.movie].name, b.tickets);

    if (movies[b.movie].seats >= b.tickets) {
        cost = b.tickets * movies[b.movie].price;
        movies[b.movie].seats -= b.tickets;
        confirmed++;
        totalTickets += b.tickets;
        revenue += cost;

        printf("Booking CONFIRMED. Amount paid: Rs. %d\n", cost);
        printf("Seats left for %s: %d\n",
        movies[b.movie].name, movies[b.movie].seats);
    }
    else {
        rejected++;

        printf("Booking REJECTED. Only %d seat(s) left for %s.\n",
        movies[b.movie].seats, movies[b.movie].name);
    }
}

void displayQueue() {
    int i, k;

    if (isEmpty()) {
        printf("\nThe queue is empty.\n");
        return;
    }

    printf("\nCustomers waiting in the queue (%d):\n", count());
    printf("Pos ID Name                     Movie                 Tickets\n");

    for (i = front, k = 1; ; i = (i + 1) % QUEUE_SIZE, k++) {
        printf("%-4d #%-3d %-21s %-22s %d\n",
        k, queue[i].id, queue[i].name,
        movies[queue[i].movie].name, queue[i].tickets);

        if (i == rear)
            break;
    }
}

void showFront() {
    struct Booking b;

    if (!peek(&b)) {
        printf("\nThe queue is empty.\n");
        return;
    }

    printf("\nNext customer: #%d %s, %s, %d ticket(s)\n",
    b.id, b.name, movies[b.movie].name, b.tickets);
}

void summary() {
    printf("\n--- BOOKING SUMMARY ---\n");
    printf("Confirmed bookings : %d\n", confirmed);
    printf("Rejected bookings  : %d\n", rejected);
    printf("Tickets sold       : %d\n", totalTickets);
    printf("Total revenue      : Rs. %d\n", revenue);
    printf("Waiting in queue   : %d\n", count());
}

int main() {
    int choice;

    printf("==========================================\n");
    printf("    MOVIE TICKET BOOKING SYSTEM (QUEUE)\n");
    printf("==========================================\n");

    while (1) {
        printf("\n1. Show movies and seats\n");
        printf("2. Join booking queue (Enqueue)\n");
        printf("3. Process next booking (Dequeue)\n");
        printf("4. Display waiting queue\n");
        printf("5. Show next customer (Peek)\n");
        printf("6. Booking summary\n");
        printf("7. Exit\n");

        printf("Enter your choice: ");
        choice = readInt();

        if (choice == 7 || (choice == -1 && feof(stdin)))
            break;

        switch (choice) {
            case 1:
                showMovies();
                break;

            case 2:
                joinQueue();
                break;

            case 3:
                processNext();
                break;

            case 4:
                displayQueue();
                break;

            case 5:
                showFront();
                break;

            case 6:
                summary();
                break;

            default:
                printf("Invalid choice. Try again.\n");
        }
    }

    printf("\nThank you for using the Movie Ticket Booking System!\n");

    return 0;
}