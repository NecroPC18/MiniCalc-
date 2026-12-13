#include <stdio.h>
#include <string.h>

#define MAX_SUBSCRIPTIONS 20

typedef struct {
    char name[40];
    char plan[24];
    double monthly_fee;
    int is_active; /* 1 = Active, 0 = Paused/Inactive */
} Subscription;

/*
 * Calculates the total monthly fee of all active subscriptions.
 */
double calculate_total_monthly_fee(const Subscription subs[], int count) {
    double total = 0.0;
    for (int i = 0; i < count; i++) {
        if (subs[i].is_active) {
            total += subs[i].monthly_fee;
        }
    }
    return total;
}

/*
 * Renders the Streaming Subscriptions page to the console.
 * Call this function from your main menu or router in the C project.
 */
void show_subscriptions_page(const Subscription subs[], int count) {
    int active_count = 0;
    double total_monthly = calculate_total_monthly_fee(subs, count);
    double total_yearly = total_monthly * 12.0;

    printf("\n");
    printf("====================================================================\n");
    printf("                  STREAMING SUBSCRIPTIONS & FEES                    \n");
    printf("====================================================================\n");
    printf("%-4s %-20s %-16s %-10s %12s\n",
           "No.", "Service", "Plan", "Status", "Monthly Fee");
    printf("--------------------------------------------------------------------\n");

    for (int i = 0; i < count; i++) {
        const char *status = subs[i].is_active ? "Active" : "Inactive";
        if (subs[i].is_active) {
            active_count++;
        }

        printf("%-4d %-20s %-16s %-10s $%10.2f\n",
               i + 1,
               subs[i].name,
               subs[i].plan,
               status,
               subs[i].monthly_fee);
    }

    printf("--------------------------------------------------------------------\n");
    printf("Active Subscriptions : %d / %d\n", active_count, count);
    printf("Total Monthly Fees   : $%.2f\n", total_monthly);
    printf("Estimated Annual Fees: $%.2f\n", total_yearly);
    printf("====================================================================\n\n");
}

/*
 * Interactive helper to let the user add a new streaming subscription.
 */
int add_subscription(Subscription subs[], int *count) {
    if (*count >= MAX_SUBSCRIPTIONS) {
        printf("Subscription list is full (max %d).\n", MAX_SUBSCRIPTIONS);
        return 0;
    }

    Subscription *s = &subs[*count];

    printf("Enter service name (e.g., HBO Max): ");
    if (fgets(s->name, sizeof(s->name), stdin) == NULL) return 0;
    s->name[strcspn(s->name, "\n")] = '\0';

    printf("Enter plan name (e.g., Standard): ");
    if (fgets(s->plan, sizeof(s->plan), stdin) == NULL) return 0;
    s->plan[strcspn(s->plan, "\n")] = '\0';

    printf("Enter monthly fee ($): ");
    if (scanf("%lf", &s->monthly_fee) != 1) {
        while (getchar() != '\n');
        return 0;
    }

    printf("Is it active? (1 = Yes, 0 = No): ");
    if (scanf("%d", &s->is_active) != 1) {
        while (getchar() != '\n');
        return 0;
    }
    while (getchar() != '\n'); /* Clear trailing newline */

    (*count)++;
    return 1;
}

int main(void) {
    Subscription subscriptions[MAX_SUBSCRIPTIONS] = {
        {"Netflix",     "Standard",   15.49, 1},
        {"Prime Video", "Included",    8.99, 1},
        {"Disney+",     "Basic",       7.99, 1},
        {"Spotify",     "Individual", 11.99, 1},
        {"Apple TV+",   "Monthly",     9.99, 0}
    };
    int count = 5;
    int choice = 0;

    do {
        show_subscriptions_page(subscriptions, count);
        printf("Options:\n");
        printf("  1. Add a streaming subscription\n");
        printf("  2. Toggle subscription active/inactive\n");
        printf("  0. Exit\n");
        printf("Select an option: ");

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            choice = -1;
            continue;
        }
        while (getchar() != '\n');

        if (choice == 1) {
            add_subscription(subscriptions, &count);
        } else if (choice == 2) {
            int idx = 0;
            printf("Enter subscription number (1-%d) to toggle: ", count);
            if (scanf("%d", &idx) == 1 && idx >= 1 && idx <= count) {
                subscriptions[idx - 1].is_active = !subscriptions[idx - 1].is_active;
            } else {
                printf("Invalid subscription number.\n");
            }
            while (getchar() != '\n');
        }
    } while (choice != 0);

    return 0;
}
