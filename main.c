/**
 * @file main.c
 * @brief Multi-threaded bank accounts transfer program
 * @details Implements a concurrent program where two threads transfer funds
 *          between two bank accounts with proper synchronization.
 *
 */

#include <limits.h>
#include <pthread.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <time.h>
#include <unistd.h>

#include "input_processing.h"

/* ==========================================================================
    Data type definition
   ========================================================================== */

/**
 * @brief Bank account structure
 */
typedef struct {
    double balance;      ///< Current account balance
    int transfer_count;  ///< Number of successful transfers from this account
} ACCOUNT;

/**
 * @brief Termination reason enumeration
 */
typedef enum {
    TERM_RUNNING = 0,             ///< Program still running
    TERM_INSUFFICIENT_ACCOUNT_1,  ///< Insufficient funds in Account 1
    TERM_INSUFFICIENT_ACCOUNT_2,  ///< Insufficient funds in Account 2
    TERM_DEADLINE_REACHED         ///< Deadline expired
} TERMINATION_REASON;

/**
 * @brief Thread parameters structure
 */
typedef struct {
    int thread_id;            ///< Thread identifier (1 or 2)
    ACCOUNT* source;          ///< Source account pointer
    ACCOUNT* dest;            ///< Destination account pointer
    double amount;            ///< Amount to transfer
    int period_ms;            ///< Transfer period in milliseconds
    int* source_account_num;  ///< Source account number for logging
    int* dest_account_num;    ///< Destination account number for logging
} THREAD_PARAMS;

/* ==========================================================================
    Global variables
   ========================================================================== */

/**
 * @brief Global synchronization and control variables
 */
pthread_mutex_t g_account_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t g_output_mutex = PTHREAD_MUTEX_INITIALIZER;
bool g_program_running = true;
time_t g_start_time;
int g_deadline_seconds;
TERMINATION_REASON g_termination_reason = TERM_RUNNING;

/* ==========================================================================
    Local functions
   ========================================================================== */

/**
 * @brief Get current time in milliseconds
 * @return Current time in milliseconds
 */
static long long get_current_time_ms() {
    struct timeval tv;
    if (gettimeofday(&tv, NULL) != 0) {
        // Log error but continue with system time as fallback
        fprintf(stderr, "Warning: gettimeofday failed, using time() fallback\n");
        return (long long)time(NULL) * 1000; // Less precise but functional
    }
    return (long long)(tv.tv_sec) * 1000 + (long long)(tv.tv_usec) / 1000;
}

/**
 * @brief Check if deadline has been reached
 * @return true if deadline reached, false otherwise
 */
static bool is_deadline_reached() {
    time_t current_time;
    time(&current_time);
    return (current_time - g_start_time) >= g_deadline_seconds;
}

/**
 * @brief Transfer function executed by each thread
 * @param arg Thread parameters cast as void pointer
 * @return NULL
 */
static void* transfer_thread(void* arg) {
    THREAD_PARAMS* params = (THREAD_PARAMS*)arg;
    long long last_transfer_time = get_current_time_ms();

    while (true) {
        pthread_mutex_lock(&g_account_mutex);

        // Check termination first, inside the mutex
        if (!g_program_running) {
            pthread_mutex_unlock(&g_account_mutex);
            break;
        }

        // Check if it's time for transfer
        long long current_time = get_current_time_ms();
        if (current_time - last_transfer_time >= params->period_ms) {
            // Check conditions atomically
            bool deadline_reached = is_deadline_reached();
            bool insufficient_funds = (params->source->balance < params->amount);

            if (insufficient_funds && g_termination_reason == TERM_RUNNING) {
                // Set termination reason atomically
                g_termination_reason = (*params->source_account_num == 1)
                                           ? TERM_INSUFFICIENT_ACCOUNT_1
                                           : TERM_INSUFFICIENT_ACCOUNT_2;
                g_program_running = false;
                pthread_mutex_unlock(&g_account_mutex);
                break;
            } else if (deadline_reached && g_termination_reason == TERM_RUNNING) {
                g_termination_reason = TERM_DEADLINE_REACHED;
                g_program_running = false;
                pthread_mutex_unlock(&g_account_mutex);
                break;
            } else if (!insufficient_funds && !deadline_reached) {
                // Perform transfer
                params->source->balance -= params->amount;
                params->dest->balance += params->amount;
                params->source->transfer_count++;

                pthread_mutex_lock(&g_output_mutex);
                printf(
                    "Transfer: Account %d -> Account %d, Amount: %.2f, New Account %d balance: "
                    "%.2f\n",
                    *params->source_account_num,
                    *params->dest_account_num,
                    params->amount,
                    *params->source_account_num,
                    params->source->balance);
                pthread_mutex_unlock(&g_output_mutex);

                last_transfer_time = current_time;
            }
        }

        pthread_mutex_unlock(&g_account_mutex);
        usleep(1000);  // 1ms
    }
    return NULL;
}

/* ==========================================================================
    Public functions
   ========================================================================== */

/**
 * @brief Main function
 * @return Exit status
 */
int main() {
    // Initialize accounts
    ACCOUNT account1 = {0.0, 0};
    ACCOUNT account2 = {0.0, 0};

    // Account numbers for logging
    int acc1_num = 1, acc2_num = 2;  // Get user input
    printf("=== Bank Accounts Transfer Program ===\n\n");
    if (!input_processing_read_double(
            "Enter initial balance for Account 1: $", &account1.balance, true)) {
        return 1;
    }
    if (!input_processing_read_double(
            "Enter initial balance for Account 2: $", &account2.balance, true)) {
        return 1;
    }

    // Thread parameters
    THREAD_PARAMS thread1_params = {1, &account1, &account2, 0.0, 0, &acc1_num, &acc2_num};
    THREAD_PARAMS thread2_params = {2, &account2, &account1, 0.0, 0, &acc2_num, &acc1_num};
    if (!input_processing_read_double(
            "Enter transfer amount for Thread 1 (Account 1 -> Account 2): $",
            &thread1_params.amount,
            false)) {
        return 1;
    }
    if (!input_processing_read_int("Enter transfer period for Thread 1 (milliseconds): ",
                                   &thread1_params.period_ms)) {
        return 1;
    }
    if (!input_processing_read_double(
            "Enter transfer amount for Thread 2 (Account 2 -> Account 1): $",
            &thread2_params.amount,
            false)) {
        return 1;
    }
    if (!input_processing_read_int("Enter transfer period for Thread 2 (milliseconds): ",
                                   &thread2_params.period_ms)) {
        return 1;
    }
    if (!input_processing_read_int("Enter deadline in seconds: ", &g_deadline_seconds)) {
        return 1;
    }

    // Record start time
    time(&g_start_time);
    printf("\n=== Starting transfers ===\n");
    printf("Initial Account 1 balance: $%.2f\n", account1.balance);
    printf("Initial Account 2 balance: $%.2f\n", account2.balance);
    printf("Deadline: %d seconds\n\n", g_deadline_seconds);
    
    // Create threads
    pthread_t thread1, thread2;
    if (pthread_create(&thread1, NULL, transfer_thread, &thread1_params) != 0) {
        fprintf(stderr, "Error: Failed to create thread 1. Program terminating.\n");
        return 1;
    }

    if (pthread_create(&thread2, NULL, transfer_thread, &thread2_params) != 0) {
        fprintf(stderr, "Error: Failed to create thread 2. Program terminating.\n");
        // Signal first thread to stop and wait for it
        pthread_mutex_lock(&g_account_mutex);
        g_program_running = false;
        pthread_mutex_unlock(&g_account_mutex);
        pthread_join(thread1, NULL);
        return 1;
    }

    // Wait for threads to complete
    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);

    // Print final results
    printf("\n=== Final Results ===\n");
    printf("Final Account 1 balance: $%.2f\n", account1.balance);
    printf("Final Account 2 balance: $%.2f\n", account2.balance);
    printf("Successful transfers from Account 1: %d\n", account1.transfer_count);
    printf("Successful transfers from Account 2: %d\n",
           account2.transfer_count);  // Print termination reason
    printf("Termination reason: ");
    switch (g_termination_reason) {
        case TERM_INSUFFICIENT_ACCOUNT_1:
            printf("Insufficient funds in Account 1\n");
            break;
        case TERM_INSUFFICIENT_ACCOUNT_2:
            printf("Insufficient funds in Account 2\n");
            break;
        case TERM_DEADLINE_REACHED:
            printf("Deadline reached\n");
            break;
        default:
            printf("Unknown\n");
            break;
    }

    // Cleanup
    pthread_mutex_destroy(&g_account_mutex);
    pthread_mutex_destroy(&g_output_mutex);

    return 0;
}
