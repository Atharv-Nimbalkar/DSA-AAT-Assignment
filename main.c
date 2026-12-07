
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define MAX_SYMBOL_LEN 16
#define DEFAULT_DEQUE_CAPACITY 10000
#define BUFFER_SIZE 256

/* ======================================================================================
 * SECTION 1: CORE DATA STRUCTURE - DOUBLY LINKED LIST DEQUE
 * ====================================================================================== */

/**
 * Node representation in the Doubly-Linked Deque.
 * Stores stock tick timestamp and the price at that tick.
 */
typedef struct DequeNode {
    int tick;                   /* Time index or tick count (e.g., 0, 1, 2...) */
    double price;               /* Stock price at this tick */
    struct DequeNode* prev;     /* Pointer to previous node (towards front) */
    struct DequeNode* next;     /* Pointer to next node (towards rear) */
} DequeNode;

/**
 * Deque structure maintaining front and rear pointers, current size, and capacity.
 */
typedef struct {
    DequeNode* front;           /* Head of deque (contains maximum element in monotonic mode) */
    DequeNode* rear;            /* Tail of deque (where newest elements are inserted) */
    int size;                   /* Current number of elements */
    int capacity;               /* Maximum allowed capacity (for edge case handling) */
} Deque;

/* Function Prototypes for Core Deque */
Deque* createDeque(int capacity);
int isDequeEmpty(const Deque* dq);
int isDequeFull(const Deque* dq);
int pushRear(Deque* dq, int tick, double price);
int pushFront(Deque* dq, int tick, double price);
int popFront(Deque* dq, int* outTick, double* outPrice);
int popRear(Deque* dq, int* outTick, double* outPrice);
int peekFront(const Deque* dq, int* outTick, double* outPrice);
int peekRear(const Deque* dq, int* outTick, double* outPrice);
int searchDeque(const Deque* dq, double targetPrice, double epsilon);
void displayDeque(const Deque* dq);
void clearDeque(Deque* dq);
void destroyDeque(Deque* dq);

/**
 * Creates and initializes a new Deque with a specified capacity.
 */
Deque* createDeque(int capacity) {
    if (capacity <= 0) capacity = DEFAULT_DEQUE_CAPACITY;
    Deque* dq = (Deque*)malloc(sizeof(Deque));
    if (!dq) {
        fprintf(stderr, "[ERROR] Memory allocation failed for Deque header.\n");
        exit(EXIT_FAILURE);
    }
    dq->front = NULL;
    dq->rear = NULL;
    dq->size = 0;
    dq->capacity = capacity;
    return dq;
}

/**
 * Checks if the Deque is empty.
 * Time Complexity: O(1)
 */
int isDequeEmpty(const Deque* dq) {
    return (dq == NULL || dq->size == 0);
}

/**
 * Checks if the Deque has reached its capacity limit.
 * Time Complexity: O(1)
 */
int isDequeFull(const Deque* dq) {
    return (dq != NULL && dq->size >= dq->capacity);
}

/**
 * Inserts a new node at the rear of the Deque.
 * Edge case handled: Deque full.
 * Time Complexity: O(1)
 */
int pushRear(Deque* dq, int tick, double price) {
    if (dq == NULL) return 0;
    if (isDequeFull(dq)) {
        printf("[WARNING] Deque is FULL (capacity %d reached). Cannot push rear.\n", dq->capacity);
        return 0;
    }

    DequeNode* newNode = (DequeNode*)malloc(sizeof(DequeNode));
    if (!newNode) {
        printf("[ERROR] Memory allocation failed for new node.\n");
        return 0;
    }
    newNode->tick = tick;
    newNode->price = price;
    newNode->next = NULL;
    newNode->prev = dq->rear;

    if (isDequeEmpty(dq)) {
        dq->front = newNode;
        dq->rear = newNode;
    } else {
        dq->rear->next = newNode;
        dq->rear = newNode;
    }
    dq->size++;
    return 1;
}

/**
 * Inserts a new node at the front of the Deque.
 * Edge case handled: Deque full.
 * Time Complexity: O(1)
 */
int pushFront(Deque* dq, int tick, double price) {
    if (dq == NULL) return 0;
    if (isDequeFull(dq)) {
        printf("[WARNING] Deque is FULL (capacity %d reached). Cannot push front.\n", dq->capacity);
        return 0;
    }

    DequeNode* newNode = (DequeNode*)malloc(sizeof(DequeNode));
    if (!newNode) {
        printf("[ERROR] Memory allocation failed for new node.\n");
        return 0;
    }
    newNode->tick = tick;
    newNode->price = price;
    newNode->prev = NULL;
    newNode->next = dq->front;

    if (isDequeEmpty(dq)) {
        dq->front = newNode;
        dq->rear = newNode;
    } else {
        dq->front->prev = newNode;
        dq->front = newNode;
    }
    dq->size++;
    return 1;
}

/**
 * Removes and retrieves the element at the front of the Deque.
 * Edge case handled: Deque empty.
 * Time Complexity: O(1)
 */
int popFront(Deque* dq, int* outTick, double* outPrice) {
    if (isDequeEmpty(dq)) {
        return 0;
    }

    DequeNode* temp = dq->front;
    if (outTick) *outTick = temp->tick;
    if (outPrice) *outPrice = temp->price;

    dq->front = dq->front->next;
    if (dq->front == NULL) {
        dq->rear = NULL;
    } else {
        dq->front->prev = NULL;
    }

    free(temp);
    dq->size--;
    return 1;
}

/**
 * Removes and retrieves the element at the rear of the Deque.
 * Edge case handled: Deque empty.
 * Time Complexity: O(1)
 */
int popRear(Deque* dq, int* outTick, double* outPrice) {
    if (isDequeEmpty(dq)) {
        return 0;
    }

    DequeNode* temp = dq->rear;
    if (outTick) *outTick = temp->tick;
    if (outPrice) *outPrice = temp->price;

    dq->rear = dq->rear->prev;
    if (dq->rear == NULL) {
        dq->front = NULL;
    } else {
        dq->rear->next = NULL;
    }

    free(temp);
    dq->size--;
    return 1;
}

/**
 * Peeks at the front element without removing it.
 * Edge case handled: Deque empty.
 * Time Complexity: O(1)
 */
int peekFront(const Deque* dq, int* outTick, double* outPrice) {
    if (isDequeEmpty(dq)) return 0;
    if (outTick) *outTick = dq->front->tick;
    if (outPrice) *outPrice = dq->front->price;
    return 1;
}

/**
 * Peeks at the rear element without removing it.
 * Edge case handled: Deque empty.
 * Time Complexity: O(1)
 */
int peekRear(const Deque* dq, int* outTick, double* outPrice) {
    if (isDequeEmpty(dq)) return 0;
    if (outTick) *outTick = dq->rear->tick;
    if (outPrice) *outPrice = dq->rear->price;
    return 1;
}

/**
 * Searches for a price in the Deque within floating point tolerance.
 * Edge cases handled: Empty deque, item not found.
 * Time Complexity: O(K) where K is number of elements in Deque.
 */
int searchDeque(const Deque* dq, double targetPrice, double epsilon) {
    if (isDequeEmpty(dq)) return -1;
    DequeNode* curr = dq->front;
    int pos = 0;
    while (curr != NULL) {
        if (fabs(curr->price - targetPrice) <= epsilon) {
            return pos; /* Found at index 'pos' from front */
        }
        curr = curr->next;
        pos++;
    }
    return -1; /* Not found */
}

/**
 * Displays the current state of the Deque from front to rear.
 * Time Complexity: O(K)
 */
void displayDeque(const Deque* dq) {
    if (isDequeEmpty(dq)) {
        printf("[DEQUE] <EMPTY>\n");
        return;
    }
    printf("[DEQUE] (Front) ");
    DequeNode* curr = dq->front;
    while (curr != NULL) {
        printf("[T:%d | $%.2f]", curr->tick, curr->price);
        if (curr->next != NULL) {
            printf(" <===> ");
        }
        curr = curr->next;
    }
    printf(" (Rear) | Size: %d\n", dq->size);
}

/**
 * Empties all nodes from the Deque without destroying the header.
 */
void clearDeque(Deque* dq) {
    if (dq == NULL) return;
    int dummyTick;
    double dummyPrice;
    while (!isDequeEmpty(dq)) {
        popFront(dq, &dummyTick, &dummyPrice);
    }
}

/**
 * Destroys the Deque and frees all allocated memory.
 */
void destroyDeque(Deque* dq) {
    if (dq == NULL) return;
    clearDeque(dq);
    free(dq);
}


/* ======================================================================================
 * SECTION 2: REAL-LIFE APPLICATION - STOCK SLIDING-WINDOW ENGINE
 * ====================================================================================== */

typedef struct {
    char symbol[MAX_SYMBOL_LEN];
    int windowK;                /* Window size K (in ticks or time intervals) */
    int currentTick;            /* Monotonically increasing tick counter */
    Deque* deque;               /* Monotonically decreasing Deque */
    
    /* Statistical trackers */
    double allTimeHigh;
    double allTimeLow;
    int totalTicksIngested;
    int breakoutAlerts;
} StockEngine;

/* History record for inspection and naive comparison */
typedef struct {
    int tick;
    double price;
    double windowMax;
} TickRecord;

#define MAX_HISTORY 50000
TickRecord g_history[MAX_HISTORY];
int g_historyCount = 0;

/**
 * Initializes the Stock Sliding-Window Engine.
 */
StockEngine* createStockEngine(const char* symbol, int windowK) {
    if (windowK <= 0) {
        printf("[WARNING] Window size K must be > 0. Defaulting to K=5.\n");
        windowK = 5;
    }
    StockEngine* engine = (StockEngine*)malloc(sizeof(StockEngine));
    if (!engine) {
        fprintf(stderr, "[ERROR] Memory allocation failed for Stock Engine.\n");
        exit(EXIT_FAILURE);
    }
    strncpy(engine->symbol, symbol, MAX_SYMBOL_LEN - 1);
    engine->symbol[MAX_SYMBOL_LEN - 1] = '\0';
    engine->windowK = windowK;
    engine->currentTick = 0;
    engine->deque = createDeque(DEFAULT_DEQUE_CAPACITY);
    engine->allTimeHigh = -1.0;
    engine->allTimeLow = 1e9;
    engine->totalTicksIngested = 0;
    engine->breakoutAlerts = 0;
    return engine;
}

/**
 * Core Algorithm: Process an incoming stock tick using Monotonic Deque.
 * 
 * ALGORITHM STEPS:
 * 1. Expire Old Elements:
 *    While deque is not empty and the front tick <= currentTick - K,
 *    pop from front (this price has aged out of the active sliding window).
 * 
 * 2. Maintain Monotonic Decreasing Order:
 *    While deque is not empty and rear price <= incoming price,
 *    pop from rear (the new price is both NEWER and GREATER/EQUAL,
 *    meaning the older lower price can NEVER be the maximum in this or any future window).
 * 
 * 3. Insert New Element:
 *    Push incoming (currentTick, price) to rear.
 * 
 * 4. Determine Current Window Maximum:
 *    The element at the front of the deque is guaranteed to be the maximum
 *    in the current active window [currentTick - K + 1, currentTick].
 *
 * AMORTIZED TIME COMPLEXITY:
 * Each element is pushed to the deque exactly once and popped at most once.
 * For N elements, total work is O(N) operations -> O(1) amortized per tick!
 */
double ingestStockTick(StockEngine* engine, double price, int verbose) {
    if (engine == NULL) return -1.0;
    if (price <= 0.0) {
        printf("[ERROR] Invalid price: $%.2f. Stock prices must be positive.\n", price);
        return -1.0;
    }

    int t = engine->currentTick++;
    engine->totalTicksIngested++;

    if (verbose) {
        printf("\n------------------------------------------------------------\n");
        printf(">> [TICK %03d] Ingesting %s @ $%.2f (Window K=%d)\n", t, engine->symbol, price, engine->windowK);
    }

    /* STEP 1: Expire elements outside the current sliding window */
    int frontTick;
    double frontPrice;
    while (peekFront(engine->deque, &frontTick, &frontPrice) && (frontTick <= t - engine->windowK)) {
        popFront(engine->deque, &frontTick, &frontPrice);
        if (verbose) {
            printf("   [EXPIRE FRONT] Removed aged-out Tick %d ($%.2f) [Window boundary is > %d]\n", 
                   frontTick, frontPrice, t - engine->windowK);
        }
    }

    /* STEP 2: Maintain monotonic decreasing order by popping inferior rear elements */
    int rearTick;
    double rearPrice;
    while (peekRear(engine->deque, &rearTick, &rearPrice) && (rearPrice <= price)) {
        popRear(engine->deque, &rearTick, &rearPrice);
        if (verbose) {
            printf("   [ELIMINATE REAR] Popped Tick %d ($%.2f) because New Price $%.2f is >= it\n", 
                   rearTick, rearPrice, price);
        }
    }

    /* STEP 3: Push new price to rear */
    pushRear(engine->deque, t, price);
    if (verbose) {
        printf("   [PUSH REAR] Inserted Tick %d ($%.2f)\n", t, price);
    }

    /* STEP 4: Query the window maximum at the front */
    int maxTick;
    double windowMax = price;
    if (peekFront(engine->deque, &maxTick, &windowMax)) {
        if (verbose) {
            printf("   [CURRENT MAX] Window [%d .. %d] Maximum = $%.2f (Set at Tick %d)\n",
                   (t - engine->windowK + 1 > 0 ? t - engine->windowK + 1 : 0), t, windowMax, maxTick);
            displayDeque(engine->deque);
        }
    }

    /* Update metrics */
    if (price > engine->allTimeHigh) engine->allTimeHigh = price;
    if (price < engine->allTimeLow) engine->allTimeLow = price;

    /* Breakout detection: If current price matches window max and exceeds previous window max */
    if (t >= engine->windowK && fabs(price - windowMax) < 0.0001) {
        if (g_historyCount > 0 && price > g_history[g_historyCount - 1].windowMax) {
            engine->breakoutAlerts++;
            if (verbose) {
                printf("   [SIGNAL ALERT] *** BREAKOUT DETECTED: $%.2f exceeds previous rolling max! ***\n", price);
            }
        }
    }

    /* Record in history log */
    if (g_historyCount < MAX_HISTORY) {
        g_history[g_historyCount].tick = t;
        g_history[g_historyCount].price = price;
        g_history[g_historyCount].windowMax = windowMax;
        g_historyCount++;
    }

    return windowMax;
}

/**
 * Reset Stock Engine history and state.
 */
void resetStockEngine(StockEngine* engine) {
    if (!engine) return;
    clearDeque(engine->deque);
    engine->currentTick = 0;
    engine->totalTicksIngested = 0;
    engine->allTimeHigh = -1.0;
    engine->allTimeLow = 1e9;
    engine->breakoutAlerts = 0;
    g_historyCount = 0;
    printf("[INFO] Stock Engine for %s reset successfully.\n", engine->symbol);
}

/**
 * Free memory used by Stock Engine.
 */
void destroyStockEngine(StockEngine* engine) {
    if (!engine) return;
    destroyDeque(engine->deque);
    free(engine);
}


/* ======================================================================================
 * SECTION 3: BENCHMARK & COMPARISON (O(1) AMORTIZED DEQUE VS O(K) NAIVE ARRAY)
 * ====================================================================================== */

/**
 * Naive sliding window maximum algorithm:
 * For each window ending at index i, scans all K elements in [i - K + 1 .. i] to find max.
 * Time Complexity: O(N * K)
 */
void runBenchmark(int numTicks, int windowK) {
    printf("\n============================================================\n");
    printf("   PERFORMANCE BENCHMARK: MONOTONIC DEQUE vs NAIVE ARRAY\n");
    printf("   Data Size: %d ticks | Sliding Window Size K: %d\n", numTicks, windowK);
    printf("============================================================\n");

    /* Generate synthetic price stream */
    double* testPrices = (double*)malloc(sizeof(double) * numTicks);
    if (!testPrices) {
        printf("[ERROR] Failed to allocate memory for benchmark data.\n");
        return;
    }

    double currentPrice = 150.0;
    srand(42); /* Fixed seed for reproducibility */
    for (int i = 0; i < numTicks; i++) {
        double delta = ((double)rand() / RAND_MAX - 0.49) * 2.0; /* Brownian walk */
        currentPrice += delta;
        if (currentPrice < 10.0) currentPrice = 10.0;
        testPrices[i] = currentPrice;
    }

    /* 1. Benchmark Custom Monotonic Deque */
    clock_t startDeque = clock();
    Deque* benchDq = createDeque(numTicks + 10);
    double* dequeMaxes = (double*)malloc(sizeof(double) * numTicks);

    for (int i = 0; i < numTicks; i++) {
        /* Expire */
        int fTick = 0; double fPrice = 0.0;
        while (peekFront(benchDq, &fTick, &fPrice) && (fTick <= i - windowK)) {
            popFront(benchDq, NULL, NULL);
        }
        /* Maintain monotonicity */
        int rTick = 0; double rPrice = 0.0;
        while (peekRear(benchDq, &rTick, &rPrice) && (rPrice <= testPrices[i])) {
            popRear(benchDq, NULL, NULL);
        }
        /* Push */
        pushRear(benchDq, i, testPrices[i]);
        /* Front is max */
        peekFront(benchDq, &fTick, &fPrice);
        dequeMaxes[i] = fPrice;
    }
    clock_t endDeque = clock();
    double timeDequeMs = ((double)(endDeque - startDeque) / CLOCKS_PER_SEC) * 1000.0;
    destroyDeque(benchDq);

    /* 2. Benchmark Naive Array Scan */
    clock_t startNaive = clock();
    double* naiveMaxes = (double*)malloc(sizeof(double) * numTicks);

    for (int i = 0; i < numTicks; i++) {
        int startIdx = (i - windowK + 1 > 0) ? (i - windowK + 1) : 0;
        double maxVal = testPrices[startIdx];
        for (int j = startIdx + 1; j <= i; j++) {
            if (testPrices[j] > maxVal) {
                maxVal = testPrices[j];
            }
        }
        naiveMaxes[i] = maxVal;
    }
    clock_t endNaive = clock();
    double timeNaiveMs = ((double)(endNaive - startNaive) / CLOCKS_PER_SEC) * 1000.0;

    /* 3. Verification */
    int mismatches = 0;
    for (int i = 0; i < numTicks; i++) {
        if (fabs(dequeMaxes[i] - naiveMaxes[i]) > 0.0001) {
            mismatches++;
        }
    }

    printf("\n[RESULTS]\n");
    printf("1. Custom Monotonic Deque Time: %10.2f ms  [O(1) amortized / O(N) total]\n", timeDequeMs);
    printf("2. Naive Nested Scan Time:      %10.2f ms  [O(K) per tick / O(N*K) total]\n", timeNaiveMs);
    if (timeDequeMs > 0.0) {
        printf(">> Speedup Factor:              %10.2fx FASTER\n", timeNaiveMs / timeDequeMs);
    }
    printf(">> Correctness Check:           %s (%d mismatches out of %d)\n", 
           (mismatches == 0 ? "PASSED (100% IDENTICAL)" : "FAILED"), mismatches, numTicks);
    printf("------------------------------------------------------------\n");

    free(testPrices);
    free(dequeMaxes);
    free(naiveMaxes);
}


/* ======================================================================================
 * SECTION 4: MENU SYSTEM & USER INTERACTION
 * ====================================================================================== */

/**
 * Utility function to safely read an integer from user input.
 */
int getSafeInt(const char* prompt) {
    char buffer[BUFFER_SIZE];
    int value;
    while (1) {
        printf("%s", prompt);
        if (!fgets(buffer, sizeof(buffer), stdin)) {
            if (feof(stdin)) return 0;
            clearerr(stdin);
            continue;
        }
        if (sscanf(buffer, "%d", &value) == 1) {
            return value;
        }
        printf("[INVALID INPUT] Please enter a valid integer.\n");
    }
}

/**
 * Utility function to safely read a double from user input.
 */
double getSafeDouble(const char* prompt) {
    char buffer[BUFFER_SIZE];
    double value;
    while (1) {
        printf("%s", prompt);
        if (!fgets(buffer, sizeof(buffer), stdin)) {
            if (feof(stdin)) return 0;
            clearerr(stdin);
            continue;
        }
        if (sscanf(buffer, "%lf", &value) == 1) {
            return value;
        }
        printf("[INVALID INPUT] Please enter a valid decimal number.\n");
    }
}

/**
 * Interactive sub-menu for direct primitive Deque testing.
 * Demonstrates to the examiner that all required data structure operations
 * (pushFront, pushRear, popFront, popRear, peek, search, isFull, isEmpty) are fully working.
 */
void runDirectDequeTesterMenu() {
    int cap = getSafeInt("\nEnter capacity for test Deque (e.g. 5): ");
    if (cap <= 0) cap = 5;
    Deque* testDq = createDeque(cap);

    int choice;
    do {
        printf("\n============================================================\n");
        printf("           DIRECT DEQUE PRIMITIVE OPERATIONS TESTER\n");
        printf("============================================================\n");
        printf(" 1. pushRear(tick, price)   - Insert at tail\n");
        printf(" 2. pushFront(tick, price)  - Insert at head\n");
        printf(" 3. popFront()              - Delete from head\n");
        printf(" 4. popRear()               - Delete from tail\n");
        printf(" 5. peekFront()             - View head without deleting\n");
        printf(" 6. peekRear()              - View tail without deleting\n");
        printf(" 7. searchDeque(price)      - Search node by price\n");
        printf(" 8. displayDeque()          - Traverse & print all nodes\n");
        printf(" 9. Check isEmpty / isFull  - Test boundary conditions\n");
        printf("10. clearDeque()            - Empty the deque\n");
        printf(" 0. Return to Main Menu\n");
        printf("============================================================\n");
        choice = getSafeInt("Enter choice (0-10): ");

        int t;
        double p;
        switch (choice) {
            case 1:
                t = getSafeInt("Enter tick (integer): ");
                p = getSafeDouble("Enter price (double): ");
                if (pushRear(testDq, t, p)) {
                    printf("[SUCCESS] Node (T:%d, $%.2f) pushed to rear.\n", t, p);
                }
                displayDeque(testDq);
                break;
            case 2:
                t = getSafeInt("Enter tick (integer): ");
                p = getSafeDouble("Enter price (double): ");
                if (pushFront(testDq, t, p)) {
                    printf("[SUCCESS] Node (T:%d, $%.2f) pushed to front.\n", t, p);
                }
                displayDeque(testDq);
                break;
            case 3:
                if (popFront(testDq, &t, &p)) {
                    printf("[SUCCESS] Popped front node: (T:%d, $%.2f)\n", t, p);
                } else {
                    printf("[EDGE CASE] Cannot popFront: Deque is EMPTY!\n");
                }
                displayDeque(testDq);
                break;
            case 4:
                if (popRear(testDq, &t, &p)) {
                    printf("[SUCCESS] Popped rear node: (T:%d, $%.2f)\n", t, p);
                } else {
                    printf("[EDGE CASE] Cannot popRear: Deque is EMPTY!\n");
                }
                displayDeque(testDq);
                break;
            case 5:
                if (peekFront(testDq, &t, &p)) {
                    printf("[PEEK FRONT] Front node is (T:%d, $%.2f)\n", t, p);
                } else {
                    printf("[EDGE CASE] Deque is EMPTY!\n");
                }
                break;
            case 6:
                if (peekRear(testDq, &t, &p)) {
                    printf("[PEEK REAR] Rear node is (T:%d, $%.2f)\n", t, p);
                } else {
                    printf("[EDGE CASE] Deque is EMPTY!\n");
                }
                break;
            case 7:
                p = getSafeDouble("Enter target price to search: ");
                {
                    int pos = searchDeque(testDq, p, 0.01);
                    if (pos != -1) {
                        printf("[FOUND] Price $%.2f found at position index %d from front.\n", p, pos);
                    } else {
                        printf("[NOT FOUND] Price $%.2f is not present in the Deque.\n", p);
                    }
                }
                break;
            case 8:
                displayDeque(testDq);
                break;
            case 9:
                printf("[STATUS] isEmpty: %s | isFull: %s (Size: %d / Capacity: %d)\n",
                       isDequeEmpty(testDq) ? "TRUE" : "FALSE",
                       isDequeFull(testDq) ? "TRUE" : "FALSE",
                       testDq->size, testDq->capacity);
                break;
            case 10:
                clearDeque(testDq);
                printf("[SUCCESS] Deque cleared.\n");
                displayDeque(testDq);
                break;
            case 0:
                printf("Returning to main menu...\n");
                break;
            default:
                printf("[INVALID CHOICE] Please select 0 to 10.\n");
        }
    } while (choice != 0);

    destroyDeque(testDq);
}

/**
 * Simulates a realistic live stock market feed.
 */
void simulateLiveMarketFeed(StockEngine* engine) {
    int count = getSafeInt("\nEnter number of live ticks to simulate (e.g. 15): ");
    if (count <= 0) {
        printf("[WARNING] Must simulate at least 1 tick.\n");
        return;
    }
    double basePrice = (engine->totalTicksIngested > 0 && g_historyCount > 0) ?
                        g_history[g_historyCount - 1].price : 180.00;

    printf("\n>>> SIMULATING LIVE MARKET STREAM FOR %s (Window K=%d) <<<\n", engine->symbol, engine->windowK);
    printf("%-6s | %-10s | %-14s | %-20s\n", "Tick", "Price", "Window Max", "Deque Monotonic State");
    printf("----------------------------------------------------------------------\n");

    for (int i = 0; i < count; i++) {
        /* Volatility simulation with upward / downward momentum */
        double delta = ((double)rand() / RAND_MAX - 0.48) * 4.5;
        basePrice += delta;
        if (basePrice < 5.0) basePrice = 5.0;

        double winMax = ingestStockTick(engine, basePrice, 0);

        printf("T=%03d  | $%-9.2f | $%-12.2f | ", engine->currentTick - 1, basePrice, winMax);
        displayDeque(engine->deque);
    }
    printf("----------------------------------------------------------------------\n");
    printf("[DONE] Simulated %d live ticks.\n", count);
}

/**
 * Loads and processes historical stock prices from a file (e.g., CSV or text).
 */
void loadStockPricesFromFile(StockEngine* engine) {
    char filename[BUFFER_SIZE];
    printf("Enter path to stock price file (e.g., sample_prices.txt): ");
    if (!fgets(filename, sizeof(filename), stdin)) return;
    filename[strcspn(filename, "\r\n")] = 0;

    FILE* fp = fopen(filename, "r");
    if (!fp) {
        printf("[ERROR] Unable to open file '%s'. Please verify file path.\n", filename);
        return;
    }

    char line[BUFFER_SIZE];
    int loaded = 0;
    printf("\nIngesting prices from '%s'...\n", filename);
    while (fgets(line, sizeof(line), fp)) {
        double price;
        if (sscanf(line, "%lf", &price) == 1) {
            if (price > 0.0) {
                ingestStockTick(engine, price, 0);
                loaded++;
            }
        }
    }
    fclose(fp);
    printf("[SUCCESS] Ingested %d prices from '%s'. Current Tick: %d\n", loaded, filename, engine->currentTick);
}

/**
 * Prints the historical log of processed prices and sliding window maximums.
 */
void displayHistoryTable(const StockEngine* engine) {
    if (g_historyCount == 0) {
        printf("[INFO] No stock ticks ingested yet. History is empty.\n");
        return;
    }
    printf("\n========================================================================\n");
    printf("     HISTORICAL SLIDING WINDOW LOG FOR %s (Window K=%d)\n", engine->symbol, engine->windowK);
    printf("========================================================================\n");
    printf("%-8s | %-12s | %-14s | %-12s\n", "Tick (T)", "Price", "Window Max", "Signal");
    printf("------------------------------------------------------------------------\n");

    int start = (g_historyCount > 30) ? (g_historyCount - 30) : 0;
    if (start > 0) {
        printf("... (skipping first %d records; displaying recent 30) ...\n", start);
    }

    for (int i = start; i < g_historyCount; i++) {
        char signal[24] = "-";
        if (fabs(g_history[i].price - g_history[i].windowMax) < 0.0001) {
            strcpy(signal, "[WINDOW PEAK]");
        }
        printf("T=%04d   | $%-10.2f | $%-12.2f | %s\n",
               g_history[i].tick, g_history[i].price, g_history[i].windowMax, signal);
    }
    printf("========================================================================\n");
    printf("Total Ticks: %d | All-Time High: $%.2f | All-Time Low: $%.2f | Breakouts: %d\n",
           engine->totalTicksIngested, engine->allTimeHigh, engine->allTimeLow, engine->breakoutAlerts);
}

/**
 * Main application entry point with interactive menu.
 */
int main() {
    printf("========================================================================\n");
    printf("       1BAI303 DATA STRUCTURES CAPSTONE AAT - PROF. AMAN KUMAR\n");
    printf("  REAL-TIME STOCK SLIDING-WINDOW MAXIMUM USING CUSTOM MONOTONIC DEQUE\n");
    printf("========================================================================\n");

    char initialSymbol[MAX_SYMBOL_LEN] = "NVDA";
    int initialK = 4;

    printf("\n[SETUP] Default Symbol: %s | Default Window Size K: %d\n", initialSymbol, initialK);
    StockEngine* engine = createStockEngine(initialSymbol, initialK);

    int choice;
    do {
        printf("\n============================================================\n");
        printf("           STOCK MARKET SLIDING-WINDOW ENGINE\n");
        printf("   Active Asset: %-6s | Window Size (K): %d ticks\n", engine->symbol, engine->windowK);
        printf("   Current Tick: %-6d | Deque Elements:  %d\n", engine->currentTick, engine->deque->size);
        printf("============================================================\n");
        printf(" 1. Ingest Single Stock Price (Manual Step-by-Step with Trace)\n");
        printf(" 2. Ingest Multiple Prices in Sequence (e.g. 100 102 98 105)\n");
        printf(" 3. Simulate Real-Time Live Market Feed (Random Walk Stream)\n");
        printf(" 4. Load Stock Data from File (CSV / TXT)\n");
        printf(" 5. View Recent Window History & Analytics Summary\n");
        printf(" 6. Inspect Current Deque Monotonic State & Internal Pointers\n");
        printf(" 7. Benchmark: O(1) Amortized Deque vs O(K) Naive Array\n");
        printf(" 8. Test Direct Primitive Deque Operations (Viva Demonstration)\n");
        printf(" 9. Change Stock Symbol or Window Size (K)\n");
        printf("10. Reset Engine & Clear All State\n");
        printf(" 0. Exit Program\n");
        printf("============================================================\n");
        choice = getSafeInt("Select option (0-10): ");

        switch (choice) {
            case 1: {
                double price = getSafeDouble("Enter stock price to ingest (e.g. 154.50): ");
                if (price <= 0.0) {
                    printf("[EDGE CASE] Stock price must be strictly positive (> 0).\n");
                } else {
                    ingestStockTick(engine, price, 1);
                }
                break;
            }
            case 2: {
                char line[BUFFER_SIZE];
                printf("Enter multiple prices separated by spaces (e.g., 100.5 103.2 99.8 105.0): ");
                if (fgets(line, sizeof(line), stdin)) {
                    char* token = strtok(line, " \t\r\n");
                    int count = 0;
                    while (token != NULL) {
                        double p;
                        if (sscanf(token, "%lf", &p) == 1 && p > 0.0) {
                            ingestStockTick(engine, p, 1);
                            count++;
                        } else {
                            printf("[WARNING] Skipped invalid token: '%s'\n", token);
                        }
                        token = strtok(NULL, " \t\r\n");
                    }
                    printf("[SUCCESS] Ingested %d prices.\n", count);
                }
                break;
            }
            case 3:
                simulateLiveMarketFeed(engine);
                break;
            case 4:
                loadStockPricesFromFile(engine);
                break;
            case 5:
                displayHistoryTable(engine);
                break;
            case 6:
                printf("\n--- CURRENT DEQUE INTERNAL STATE ---\n");
                printf("Active Window: [%d .. %d]\n", 
                       (engine->currentTick - engine->windowK > 0 ? engine->currentTick - engine->windowK : 0),
                       (engine->currentTick > 0 ? engine->currentTick - 1 : 0));
                displayDeque(engine->deque);
                if (!isDequeEmpty(engine->deque)) {
                    int fTick, rTick;
                    double fPrice, rPrice;
                    peekFront(engine->deque, &fTick, &fPrice);
                    peekRear(engine->deque, &rTick, &rPrice);
                    printf("Front Node (Window Max): Tick %d | Price $%.2f\n", fTick, fPrice);
                    printf("Rear Node  (Latest Cand): Tick %d | Price $%.2f\n", rTick, rPrice);
                }
                break;
            case 7: {
                int n = getSafeInt("Enter number of price ticks to benchmark (e.g. 50000): ");
                int k = getSafeInt("Enter sliding window size K (e.g. 500): ");
                if (n <= 0) n = 50000;
                if (k <= 0) k = 500;
                runBenchmark(n, k);
                break;
            }
            case 8:
                runDirectDequeTesterMenu();
                break;
            case 9: {
                char newSymbol[MAX_SYMBOL_LEN];
                printf("Enter new stock symbol (e.g. AAPL, TSLA): ");
                if (fgets(newSymbol, sizeof(newSymbol), stdin)) {
                    newSymbol[strcspn(newSymbol, "\r\n")] = 0;
                    if (strlen(newSymbol) > 0) {
                        snprintf(engine->symbol, MAX_SYMBOL_LEN, "%s", newSymbol);
                    }
                }
                int newK = getSafeInt("Enter new sliding window size K (ticks): ");
                if (newK > 0) {
                    engine->windowK = newK;
                } else {
                    printf("[EDGE CASE] Window size must be > 0. Retaining K=%d.\n", engine->windowK);
                }
                printf("[UPDATED] Symbol: %s | Window Size K: %d\n", engine->symbol, engine->windowK);
                break;
            }
            case 10: {
                char confirm[BUFFER_SIZE];
                printf("Are you sure you want to reset engine state? (y/n): ");
                if (fgets(confirm, sizeof(confirm), stdin) && (confirm[0] == 'y' || confirm[0] == 'Y')) {
                    resetStockEngine(engine);
                }
                break;
            }
            case 0:
                printf("\nExiting program. Thank you!\n");
                break;
            default:
                printf("[INVALID CHOICE] Please select a number between 0 and 10.\n");
        }
    } while (choice != 0);

    destroyStockEngine(engine);
    return 0;
}
