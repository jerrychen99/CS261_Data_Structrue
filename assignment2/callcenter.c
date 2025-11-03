#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "queue.h"
#include "stack.h"

// Function prototypes
void receive_new_call(struct queue* q, int* count, int** first_call_id, char** first_caller, char** first_reason);
void display_queue_state(struct queue* q, int* first_call_id, char* first_caller, char* first_reason, int count);
void answer_call(struct queue* q, struct stack* s, int* count, int* count_stack, int** last_call_id, char** last_caller, char** last_reason);
void display_stack_state(struct stack* s, int count_stack, int* last_call_id, char* last_caller, char* last_reason);
void free_memory(struct stack* s, struct queue* q, int* last_call_id, char* last_caller, char* last_reason, int* first_call_id, char* first_caller, char* first_reason);

int main(int argc, char const *argv[]) {
    int stop_index = 1;
    int index = 0;
    int count = 0;
    int count_stack = 0;

    struct stack* s = stack_create();
    struct queue* q = queue_create();

    int* last_call_id = NULL;
    char* last_caller = NULL;
    char* last_reason = NULL;

    int* first_call_id = NULL;
    char* first_caller = NULL;
    char* first_reason = NULL;

    while (stop_index != 0) {
        printf("1. Receive a new call\n2. Answer a call\n3. Current state of the stack - answered calls\n4. Current state of the queue - calls to be answered\n5. Quit\nChoose an option: ");
        scanf("%d", &index);

        switch (index) {
            case 1:
                receive_new_call(q, &count, &first_call_id, &first_caller, &first_reason);
                break;
            case 2:
                answer_call(q, s, &count, &count_stack, &last_call_id, &last_caller, &last_reason);
                break;
            case 3:
                display_stack_state(s, count_stack, last_call_id, last_caller, last_reason);
                break;
            case 4:
                display_queue_state(q, first_call_id, first_caller, first_reason, count);
                break;
            case 5:
                stop_index = 0;
                break;
        }
    }

    // Free all allocated memory
    free_memory(s, q, last_call_id, last_caller, last_reason, first_call_id, first_caller, first_reason);

    return 0;
}

/*
 * Receives a new call and enqueues it.
 */
void receive_new_call(struct queue* q, int* count, int** first_call_id, char** first_caller, char** first_reason) {
    char* caller_name = malloc(50 * sizeof(char));
    char* call_reason = malloc(100 * sizeof(char));
    int* caller_id = malloc(sizeof(int));

    printf("Enter caller's name: ");
    scanf("%s", caller_name);
    printf("Enter call reason: ");
    scanf("%s", call_reason);
    printf("\n");

    *caller_id = ++(*count);

    // Enqueue the new call details
    queue_enqueue(q, caller_id);
    queue_enqueue(q, caller_name);
    queue_enqueue(q, call_reason);

    printf("The call has been successfully added to the queue!\n\n");

    // Set the call details if this is the first call in the queue
	if (*caller_id == 1) {
		*first_call_id = caller_id;
    	*first_caller = caller_name;
    	*first_reason = call_reason;
	}
}

/*
 * Answers a call by dequeuing from the queue and pushing onto the stack.
 * Also updates the details of the last call answered.
 */
void answer_call(struct queue* q, struct stack* s, int* count, int* count_stack, int** last_call_id, char** last_caller, char** last_reason) {
    if (queue_isempty(q)) {
        printf("\nNo more calls need to be answered at the moment!\n\n");
        return;
    }

    int* call_id = (int*) queue_dequeue(q);
    char* caller = (char*) queue_dequeue(q);
    char* reason = (char*) queue_dequeue(q);

    // Push call details onto stack
    stack_push(s, reason);
    stack_push(s, caller);
    stack_push(s, call_id);

    printf("\nThe following call has been answered and added to the stack!\n");
    printf("Call ID: %d\n", *call_id);
    printf("Caller's name: %s\n", caller);
    printf("Call reason: %s\n\n", reason);

    // Update last call details
    *last_call_id = call_id;
    *last_caller = caller;
    *last_reason = reason;

    (*count)--;
    (*count_stack)++;
}

/*
 * Displays the current state of the stack, including the number of calls answered 
 * and the details of the last call answered.
 */
void display_stack_state(struct stack* s, int count_stack, int* last_call_id, char* last_caller, char* last_reason) {
    if (stack_isempty(s)) {
        printf("\nNo calls have been answered yet\n\n");
        return;
    }

    printf("\nNumber of calls answer: %d\n", count_stack);
    printf("Details of the last call answered:\n");
    printf("Caller ID: %d\n", *last_call_id);
    printf("Caller's name: %s\n", last_caller);
    printf("Call reason: %s\n\n", last_reason);
}

/*
 * Displays the current state of the queue, including the number of calls
 * waiting to be answered and the details of the first call to be answered.
 */
void display_queue_state(struct queue* q, int* first_call_id, char* first_caller, char* first_reason, int count) {
    printf("\nNumber of calls to be answered: %d\n", count);
    if (queue_isempty(q)) {
        printf("No calls have to answer yet\n\n");
        return;
    }

    printf("Details of the first call to be answered:\n");
    printf("Caller ID: %d\n", *first_call_id);
    printf("Caller's name: %s\n", first_caller);
    printf("Call reason: %s\n\n", first_reason);
}

/*
 * Frees all dynamically allocated memory to prevent memory leaks.
 */
void free_memory(struct stack* s, struct queue* q, int* last_call_id, char* last_caller, char* last_reason, int* first_call_id, char* first_caller, char* first_reason) {
    
	if (!stack_isempty(s)) {
		stack_free(s);
	}
	if (!queue_isempty(q)) {
    	queue_free(q);
	}

    if (last_call_id != NULL) { 
        free(last_call_id); 
    }
    if (last_caller != NULL) { 
        free(last_caller); 
    }
    if (last_reason != NULL) { 
        free(last_reason); 
    }
    if (first_call_id != NULL) {
        free(first_call_id); 
    }
    if (first_caller != NULL) {
        free(first_caller);
    }
    if (first_reason != NULL) {
        free(first_reason);
    }
}
