/*
 * Snippet: Sliding Window "Move" Function (Mo's Algorithm)
 *
 * This function safely moves the window from [current_l, current_r]
 * to [target_l, target_r].
 *
 * Expand first so every call to remove has a matching earlier add.
 */

// --- Global variables for the window state ---
int current_l = 0;
int current_r = -1; // Start with an empty window [0, -1]
long long current_answer = 0;
// int arr[N]; // Your data array
// long long freq[MAX_VAL]; // Example data structure

/**
 * Adds the element at 'index' to the window.
 * [Problem Specific]
 */
void add(int index) {
    // Example: add arr[index] to the current answer
    // freq[arr[index]]++;
    // current_answer += ...;
}

/**
 * Removes the element at 'index' from the window.
 * [Problem Specific]
 */
void remove(int index) {
    // Example: remove arr[index] from the current answer
    // freq[arr[index]]--;
    // current_answer -= ...;
}

/**
 * Moves the window to [target_l, target_r].
 * Uses the safe "Expand-then-Shrink" order.
 */
// Closed ranges or an empty range [l,l-1]. Indices passed to callbacks
// can span the gap between disjoint intervals during the transition.
// O(|l-target_l| + |r-target_r|) callback calls and O(1) extra space.
void move_window(int &l, int &r, int target_l, int target_r,
                 const function<void(int)> &on_add, const function<void(int)> &on_remove) {
    // 1. Expand
    while (l > target_l) on_add(--l); // Expand left
    while (r < target_r) on_add(++r); // Expand right

    // 2. Shrink
    while (l < target_l) on_remove(l++); // Shrink left
    while (r > target_r) on_remove(r--); // Shrink right
}

// Legacy plug-in wrapper. Customize add/remove and reset globals per dataset.
void move_window(int target_l, int target_r) {
    move_window(current_l, current_r, target_l, target_r, add,
                [](int i) { remove(i); });
}
